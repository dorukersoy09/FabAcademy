#!/usr/bin/env python3
"""Make an Obsidian vault (the content/ folder) build cleanly with Hugo.

Runs in the GitHub Action right before `hugo`, on the CI checkout only, so your
notes in the repo stay in normal Obsidian format. It:

  * turns  ![[photo.png]]  /  ![[photo.png|400]]  into normal Markdown images
  * turns  [[Some note]]  /  [[Some note|label]]  /  [[Some note#Heading]]  into links
  * fixes  ![](Pasted image 2026.png)  style links (spaces, attachment folders)
  * copies every attachment a note uses into static/_vault/ so it gets published
  * adds a title (and a week number for "week-05"-style names) to notes that
    have no front matter
  * turns Obsidian callouts (> [!note] Title) into styled boxes
  * removes %% private comments %%

Usage: python3 scripts/obsidian_to_hugo.py [content_dir] [static_dir]
"""
import os
import re
import shutil
import sys
from urllib.parse import quote, unquote

CONTENT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else "content")
STATIC = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else "static")
PUBLISH_DIR = "_vault"  # attachments end up at /_vault/<path in vault>

SKIP_DIRS = {".obsidian", ".trash", ".git"}

notes = []            # absolute paths of .md files
files_by_name = {}    # lowercased basename -> [absolute paths] (all files)
notes_by_name = {}    # lowercased note name (no .md) -> absolute path

for root, dirs, names in os.walk(CONTENT):
    dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
    for n in names:
        p = os.path.join(root, n)
        files_by_name.setdefault(n.lower(), []).append(p)
        if n.lower().endswith(".md"):
            notes.append(p)
            notes_by_name.setdefault(n[:-3].lower(), p)
            rel_noext = os.path.relpath(p, CONTENT)[:-3].replace(os.sep, "/").lower()
            notes_by_name.setdefault(rel_noext, p)
            if n.lower() in ("index.md", "_index.md"):
                # a folder note: [[week-01]] should find week-01/index.md
                folder = os.path.dirname(rel_noext)
                if folder:
                    notes_by_name.setdefault(folder, p)
                    notes_by_name.setdefault(os.path.basename(folder), p)


def urlize(segment):
    s = segment.strip().lower()
    s = re.sub(r"[^\w\s\-./]", "", s)
    return re.sub(r"\s+", "-", s)


def note_url(path):
    """The URL Hugo gives a content file."""
    rel = os.path.relpath(path, CONTENT).replace(os.sep, "/")
    base = os.path.basename(rel).lower()
    if base in ("index.md", "_index.md"):
        rel = os.path.dirname(rel)
    else:
        rel = rel[:-3]
    rel = "/".join(urlize(s) for s in rel.split("/") if s)
    return "/" + rel + "/" if rel else "/"


def anchor(heading):
    a = re.sub(r"[^\w\s-]", "", heading.strip().lower())
    return re.sub(r"\s+", "-", a)


copied = set()


def publish(path):
    """Copy an attachment into static/ and return its site URL."""
    rel = os.path.relpath(path, CONTENT).replace(os.sep, "/")
    if rel not in copied:
        dest = os.path.join(STATIC, PUBLISH_DIR, rel)
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        shutil.copy2(path, dest)
        copied.add(rel)
    return "/" + PUBLISH_DIR + "/" + quote(rel)


def find_file(target, note_path):
    target = unquote(target).strip()
    # relative to the note
    cand = os.path.normpath(os.path.join(os.path.dirname(note_path), target))
    if os.path.isfile(cand):
        return cand
    # relative to the vault root
    cand = os.path.normpath(os.path.join(CONTENT, target.lstrip("/")))
    if os.path.isfile(cand):
        return cand
    # anywhere in the vault, by file name (Obsidian's "shortest path")
    hits = files_by_name.get(os.path.basename(target).lower())
    if hits:
        # prefer one in the same folder tree as the note
        hits = sorted(hits, key=lambda h: (not h.startswith(os.path.dirname(note_path)), len(h)))
        return hits[0]
    return None


def find_note(name):
    key = name.strip().lower().strip("/")
    if key.endswith(".md"):
        key = key[:-3]
    if key in notes_by_name:
        return notes_by_name[key]
    # a partial path like "week-01/index": match the end of a note's path
    for k, v in notes_by_name.items():
        if k.endswith("/" + key):
            return v
    return notes_by_name.get(os.path.basename(key))


warnings = []

CODE_EXT = {".ino": "cpp", ".c": "c", ".cpp": "cpp", ".h": "cpp", ".py": "python",
            ".js": "js", ".txt": "text", ".json": "json", ".sh": "bash"}
MEDIA_EXT = {".png", ".jpg", ".jpeg", ".gif", ".webp", ".svg", ".avif", ".bmp",
             ".mp4", ".mov", ".webm"}

EMBED = re.compile(r"!\[\[([^\]|#]+)(#[^\]|]*)?(?:\|([^\]]*))?\]\]")
WIKILINK = re.compile(r"(?<!!)\[\[([^\]|#]*)(#[^\]|]*)?(?:\|([^\]]*))?\]\]")
MD_IMAGE = re.compile(r"!\[([^\]]*)\]\(<?([^)>\n]+?)>?(\s+\"[^\"]*\")?\)")
FENCE = re.compile(r"^(\s*)(```|~~~)")


def convert_line(line, path):
    def embed(m):
        target, _heading, opt = m.group(1).strip(), m.group(2), m.group(3)
        if target.lower().endswith(".md") or "." not in os.path.basename(target):
            note = find_note(target)
            if note:
                return "[%s](%s)" % (os.path.basename(target), note_url(note))
        f = find_file(target, path)
        if not f:
            warnings.append("%s: can't find %s" % (os.path.relpath(path, CONTENT), target))
            return m.group(0)
        ext = os.path.splitext(f)[1].lower()
        if ext in CODE_EXT and os.path.getsize(f) < 200_000:
            # embedded code file: show its contents, plus a download link
            with open(f, encoding="utf-8", errors="replace") as fh:
                code = fh.read().rstrip("\n")
            fence = "````" if "```" in code else "```"
            return "\n\n%s%s\n%s\n%s\n\n[Download %s](%s)\n" % (
                fence, CODE_EXT[ext], code, fence, os.path.basename(f), publish(f))
        if ext not in MEDIA_EXT:
            # any other file (.rml, .kicad_pcb, .stl ...): a download link
            return "[Download %s](%s)" % (os.path.basename(f), publish(f))
        url = publish(f)
        size = ""
        if opt and re.fullmatch(r"\d+(x\d+)?", opt.strip()):
            size = ' "%s"' % opt.strip().split("x")[0]
        alt = "" if (not opt or size) else opt
        return "![%s](%s%s)" % (alt, url, size)

    def wikilink(m):
        target, heading, label = m.group(1), m.group(2) or "", m.group(3)
        if label:
            text = label
        elif target:
            text = target + (" › " + heading[1:] if heading else "")
        else:
            text = heading[1:]
        if not target:  # [[#Heading]] link inside the same note
            return "[%s](#%s)" % (text, anchor(heading[1:]))
        note = find_note(target)
        if note:
            return "[%s](%s%s)" % (text, note_url(note), "#" + anchor(heading[1:]) if heading else "")
        f = find_file(target, path)
        if f:
            return "[%s](%s)" % (text, publish(f))
        return text  # link to a note that doesn't exist: keep just the text

    def md_image(m):
        alt, target, title = m.group(1), m.group(2).strip(), m.group(3) or ""
        if re.match(r"^(https?:|data:|/_vault/)", target):
            return m.group(0)
        f = find_file(target, path)
        if not f:
            warnings.append("%s: can't find %s" % (os.path.relpath(path, CONTENT), target))
            return m.group(0)
        if "|" in alt and re.fullmatch(r"\d+", alt.split("|")[-1].strip()):
            alt, w = alt.rsplit("|", 1)
            title = ' "%s"' % w.strip()
        return "![%s](%s%s)" % (alt, publish(f), title)

    line = EMBED.sub(embed, line)
    line = WIKILINK.sub(wikilink, line)
    line = MD_IMAGE.sub(md_image, line)
    return line


CALLOUT = re.compile(r"^>\s*\[!(\w+)\][+-]?\s*(.*)$")


def convert(text, path):
    # front matter
    fm, body = "", text
    if text.startswith("---\n"):
        end = text.find("\n---", 4)
        if end != -1:
            fm, body = text[: end + 4], text[end + 4 :]
    name = os.path.basename(path)[:-3]
    if name.lower() in ("index", "_index"):
        name = os.path.basename(os.path.dirname(path))
    in_assignments = os.path.relpath(path, CONTENT).split(os.sep)[0] == "assignments"
    wk = re.search(r"week\s*[-_ ]?\s*(\d{1,2})", name, re.I) if in_assignments else None
    if not fm:
        title = re.sub(r"\s+", " ", re.sub(r"\s+-\s+", " · ", name).replace("_", " ")).strip()
        if re.fullmatch(r"week[- ]?\d+", title, re.I):
            # "week-02" -> use the note's first heading as the title if it has one
            h = re.search(r"^#\s+(.+)$", body, re.M)
            title = h.group(1).strip() if h else title.replace("-", " ").title()
        fm_lines = ['title: "%s"' % title.replace('"', "'")]
        if wk:
            fm_lines.append("week: %d" % int(wk.group(1)))
            fm_lines.append('status: "done"')
        fm = "---\n" + "\n".join(fm_lines) + "\n---"
    elif wk and not re.search(r"^week:", fm, re.M):
        # has properties but no week number: add it so it shows in the weekly log
        fm = fm[:-3] + "week: %d\n---" % int(wk.group(1))

    body = re.sub(r"%%.*?%%", "", body, flags=re.S)

    out, in_code, fence = [], False, None
    callout_open = False
    for line in body.split("\n"):
        f = FENCE.match(line)
        if f:
            if not in_code:
                in_code, fence = True, f.group(2)
            elif f.group(2) == fence:
                in_code = False
            out.append(line)
            continue
        if in_code:
            out.append(line)
            continue
        c = CALLOUT.match(line)
        if c:
            kind, title = c.group(1).lower(), c.group(2) or c.group(1).capitalize()
            out.append('> <div class="callout-title callout-%s">%s</div>' % (kind, title))
            out.append(">")
            continue
        out.append(convert_line(line, path))
    joined = "\n".join(out)
    return fm + ("" if joined.startswith("\n") else "\n") + joined


for p in notes:
    with open(p, encoding="utf-8") as fh:
        src = fh.read()
    new = convert(src, p)
    if new != src:
        with open(p, "w", encoding="utf-8") as fh:
            fh.write(new)

print("Obsidian -> Hugo: %d notes, %d attachments published" % (len(notes), len(copied)))
for w in warnings:
    print("warning:", w)
