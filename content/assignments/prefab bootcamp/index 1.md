---
title: "Principles and Practices"
week: 1
date: 2026-09-29
status: "done"
---
i first opened a new onshape document
after creating it i started measuring the dimensions of the object i was cloning
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.00.28.png>)

i started to create the base shape with a sketch, and extruded it 
basic object structure was made 
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 14.57.38.png>)
then i created a hole in it to make the empty space in the box
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 14.57.51.png>)
then i made the arrow shaped holes 
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 14.58.02.png>)
then i created the indents to the box wich are small thin layers of other squares
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 15.02.17.png>)
in the thin layer part i added the magnet holes
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 15.14.45.png>)


i then i started with the second object wich is the cap
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.16.47.png>)
after i made the same square shaped recessed from the surface to the lid as well 
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.18.50.png>)
then we had a screen that was supposed to be between the lid and the clip cap that will be attached to it magnatically so i made another recess from the surface to make it fit.
![Sports club logo design in Inkscape](<images/Screenshot 2026-10-26 at 19.09.53.png>)

the third object was the thin plates
![Sports club logo design in Inkscape](<images/Screenshot 2026-10-26 at 19.09.53.png>)

i now am creating the lock mechanism 
i created a L shape and a little notch in the middle to keep the two half circled cap side of the mechanism stay in place
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 15.20.27.png>)

i created off centered holes in the edge side where the arrow shaped holes are by creating a off seted plane and extruded from it
![Screenshot from November 30, 2026](<images/Screenshot 2026-11-30 at 15.29.09.png>)

then i sliced the design in the bamboolab slicer
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.02.14.png>)
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.01.55.png>)

then i sent the sliced files into the bamboolab manager and directed them to the printers
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.01.34.png>)

![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.02.45.png>)
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.03.31.png>)

after print i tried wheter everything fit as i expected but i encountered several issues such as the lock machanizim being too loose, the magnet holes not fitting the magnets and the led screen not fitting the place it should have
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.03.57.png>)
i destroyed it to take the exact mesurement to make a snap fit for the design
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.04.31.png>)
after redesign i printed again but i forgut to enable supports wich resulted in such way
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 22.04.56.png>)
so i reprinted again and everything fit in place, only the led screen wasnt fiting properly but i decided to proceed that way.


Then we learned soldering with the PCBs that are specifically made to reach people how to solder and used 3 types of resistors, leds, battery socket, a switch and soldered them onto the board. on the PCB there were metal coatings so i found the tactic to melt some lead on that part and slowly slide the resistos closer to the placed lead while heating it and placed them in the correct place that way. the second trick i used was to use solder paste to make sure the lead isnt sticking on the tip of the solder pen.
![Sports club logo design in Inkscape](<images/Screenshot 2026-10-26 at 19.09.53.png>)




i downloaded Kicad from the web 
downloaded a libary of Fab Academy kicad extentions from the link
https://gitlab.fabcloud.org/pub/libraries/electronics/kicad
I then opened the app pressed 
preferances 
			->manage symbol libaries -> + icon ->added the libary path after naming it "PCM_fab" exactly or else it gives error while using the tools ->the file i added here is the symbols folders from the kicad master libary.
			->manage footprint libaries ->  + icon ->added the libary path after naming it "PCM_fab" exactly or else it gives error while using the tools ->the file i added here is the footprints folder from the kicad master libary.
i pressed the key "A" to add symbols(the objects like resistors etc.)
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 21.09.48.png>)
after adding all the object i labeled each pin points by pressing the "L" key to label the pins that are supposed to be connected, when this is done after we turn to the PCB editor the pins that are supposed to connect will have a thin blue line tracing each other 
after i was sure the pins that should connect to each other arent overlaping i pressed the key "X" to have a wire like line that the PCB machine will carve to trace.
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 21.02.16.png>)

after i am sure the wireings are correct i choose the square like shaped tool i made the cutout with this tool by puting  the entire system in it.
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 21.02.38.png>)

after it was done i used the text tool to write my name on the PCB


after it is complete i did file -> plot ->
![Screenshot from December 1, 2026](<images/Screenshot 2026-12-01 at 21.40.49.png>)
and sellected only the sellections in this picture then pressed plot 
it is now downloaded in the file the project is saved in

after they are downloaded i opened the mods project to create the G code for the PCB machine this link 
https://modsproject.org/?program=programs%2Fmachines%2FRoland%2FSRM-20%2520mill%2Fmill%25202D%2520PCB

