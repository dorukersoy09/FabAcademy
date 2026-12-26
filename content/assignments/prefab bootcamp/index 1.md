---
title: "Fab Bootcamp"
week: 0
date: 2026-12-17
status: "done"
---
i first opened a new onshape document
after creating it i started measuring the dimensions of the object i was cloning
![Screenshot from December 1, 2026|258](<images/Screenshot 2026-12-01 at 22.00.28.png>)

i started to create the base shape with a sketch, and extruded it 
basic object structure was made 
![Screenshot from November 30, 2026|295](<images/Screenshot 2026-11-30 at 14.57.38.png>)
then i created a hole in it to make the empty space in the box
![Screenshot from November 30, 2026|303](<images/Screenshot 2026-11-30 at 14.57.51.png>)
then i made the arrow shaped holes 
![Screenshot from November 30, 2026|303](<images/Screenshot 2026-11-30 at 14.58.02.png>)
then i created the indents to the box wich are small thin layers of other squares
![Screenshot from November 30, 2026|307](<images/Screenshot 2026-11-30 at 15.02.17.png>)
in the thin layer part i added the magnet holes
![Screenshot from November 30, 2026|309](<images/Screenshot 2026-11-30 at 15.14.45.png>)


i then i started with the second object wich is the cap
![Screenshot from December 1, 2026|314](<images/Screenshot 2026-12-01 at 22.16.47.png>)
after i made the same square shaped recessed from the surface to the lid as well 
![Screenshot from December 1, 2026|314](<images/Screenshot 2026-12-01 at 22.18.50.png>)
then we had a screen that was supposed to be between the lid and the clip cap that will be attached to it magnatically so i made another recess from the surface to make it fit.

the third object was the thin plates
![Screenshot from November 30, 2026|319](<images/Screenshot 2026-11-30 at 15.18.30.png>)

i now am creating the lock mechanism 
i created a L shape and a little notch in the middle to keep the two half circled cap side of the mechanism stay in place
![Screenshot from November 30, 2026|319](<images/Screenshot 2026-11-30 at 15.20.27.png>)

i created off centered holes in the edge side where the arrow shaped holes are by creating a off seted plane and extruded from it
![Screenshot from November 30, 2026|326](<images/Screenshot 2026-11-30 at 15.29.09.png>)

then i sliced the design in the bambulab slicer
![Screenshot from December 1, 2026|322](<images/Screenshot 2026-12-01 at 22.02.14.png>)
![Screenshot from December 1, 2026|326](<images/Screenshot 2026-12-01 at 22.01.55.png>)

then i sent the sliced files into the bamboolab manager and directed them to the printers
![Screenshot from December 1, 2026|329](<images/Screenshot 2026-12-01 at 22.01.34.png>)

![Screenshot from December 1, 2026|334](<images/Screenshot 2026-12-01 at 22.02.45.png>)
![Screenshot from December 1, 2026|330](<images/Screenshot 2026-12-01 at 22.03.31.png>)

after print i tried wheter everything fit as i expected but i encountered several issues such as the lock machanizim being too loose, the magnet holes not fitting the magnets and the led screen not fitting the place it should have
![Screenshot from December 1, 2026|318](<images/Screenshot 2026-12-01 at 22.03.57.png>)
i destroyed it to take the exact mesurement to make a snap fit for the design
![Screenshot from December 1, 2026|320](<images/Screenshot 2026-12-01 at 22.04.31.png>)
after redesign i printed again but i forgut to enable supports wich resulted in such way
![Screenshot from December 1, 2026|322](<images/Screenshot 2026-12-01 at 22.04.56.png>)
so i reprinted again and everything fit in place, only the led screen wasnt fiting properly but i decided to proceed that way.

![Screenshot from December 3, 2026|323](<images/Screenshot 2026-12-03 at 23.46.13.png>)
after the win was guaranteeded i inserted magnets and now have a magnetically binding box.
![Screenshot from December 3, 2026|321](<images/Screenshot 2026-12-03 at 23.45.52.png>)

![Screenshot from December 3, 2026|319](<images/Screenshot 2026-12-03 at 23.45.38.png>)

Then we learned soldering with the PCBs that are specifically made to teach people how to solder and used 3 types of resistors, leds, battery socket, a switch and soldered them onto the board. on the PCB there were metal coatings so i found the tactic to melt some lead on that part and slowly slide the resistos closer to the placed lead while heating it and placed them in the correct place that way. the second trick i used was to use solder paste to make sure the lead isnt sticking on the tip of the solder pen.
![Screenshot from December 3, 2026|320](<images/Screenshot 2026-12-03 at 21.30.03.png>)
![Screenshot from December 3, 2026|322](<images/Screenshot 2026-12-03 at 21.30.20.png>)
![Screenshot from December 3, 2026|326](<images/Screenshot 2026-12-03 at 21.30.40.png>)
![Screenshot from December 3, 2026|333](<images/Screenshot 2026-12-03 at 21.31.00.png>)




i downloaded Kicad from the web 
downloaded a libary of Fab Academy kicad extentions from the link
https://gitlab.fabcloud.org/pub/libraries/electronics/kicad
I then opened the app pressed 
preferances 
			->manage symbol libaries -> + icon ->added the libary path after naming it "PCM_fab" exactly or else it gives error while using the tools ->the file i added here is the symbols folders from the kicad master libary.
			->manage footprint libaries ->  + icon ->added the libary path after naming it "PCM_fab" exactly or else it gives error while using the tools ->the file i added here is the footprints folder from the kicad master libary.
i pressed the key "A" to add symbols(the objects like resistors etc.)
![Screenshot from December 1, 2026|337](<images/Screenshot 2026-12-01 at 21.09.48.png>)
after adding all the object i labeled each pin points by pressing the "L" key to label the pins that are supposed to be connected, when this is done after we turn to the PCB editor the pins that are supposed to connect will have a thin blue line tracing each other 
after i was sure the pins that should connect to each other arent overlaping i pressed the key "X" to have a wire like line that the PCB machine will carve to trace.
![Screenshot from December 1, 2026|331](<images/Screenshot 2026-12-01 at 21.02.16.png>)

after i am sure the wireings are correct i choose the square like shaped tool i made the cutout with this tool by puting  the entire system in it.
![Screenshot from December 1, 2026|337](<images/Screenshot 2026-12-01 at 21.02.38.png>)

after it was done i used the text tool to write my name on the PCB


after it is complete i did file -> plot ->
![Screenshot from December 3, 2026|353](<images/Screenshot 2026-12-03 at 13.47.56.png>)
and sellected only the sellections in this picture then pressed plot 
it is now downloaded in the file the project is saved in

after they are downloaded i opened the mods project to create the G code for the PCB machine this link 
https://modsproject.org/?program=programs%2Fmachines%2FRoland%2FSRM-20%2520mill%2Fmill%25202D%2520PCB
![[Snake PCB-F_Cu.svg]]![[Snake PCB-Edge_Cuts.svg]]

i put in the SVG files into the platform one at a time with the following setting 
PCB-F_Cu file's settings
![Screenshot from December 3, 2026|341](<images/Screenshot 2026-12-03 at 23.54.25.png>)
PCB-Edge_Cuts file's settings
![Screenshot from December 3, 2026|342](<images/Screenshot 2026-12-03 at 23.50.03.png>)
then i pressed calculate for both of the files and after preview
![Screenshot from December 3, 2026|353](<images/Screenshot 2026-12-03 at 13.48.49.png>)
![Screenshot from December 3, 2026|359](<images/Screenshot 2026-12-03 at 23.54.03.png>)
i downloaded them with the button "save file" on the very right on the screen and we now have ".rml" files that can be used to carve the copper plates.
![[SVG imageDE.rml]]![[EdgeCut.rml]]
I sent the files to the computer connected to the PCB machine and opened the software

![Screenshot from December 3, 2026|350](<images/Screenshot 2026-12-03 at 21.27.28.png>)
First i get a fresh copper board and use the sandpaper to make scratches a little on the surface to remove the jelatine on the board. then i use a double sided tape to lock it in the center of the machine. It is really important to place it in the center because our machine has pour print plate leveling and the center is the most evenly distributed level around the build plate.
the machine has two tips one to make the copper traces and one to cut the PCB out i swap the tips for each file the thin one is used to make the traces it has a black label and the green one is for cutting it out. i change the tip at a high z distance while bringing it back to the i need to make sure the tip doesnt douch the PCB board since the tips are real fragile and they thend to break really easly. so i bring it really close down to douching with the motors loesen it and make it have a real small drop just enough for it to touch the board and rethighten it. when it touches i press the Z button to set the orijin point and then i full it upp 2 mm no make sure i dont scratch the board while seting the x/y orijin point. while seting it i make sure to put it in the very bottom left corner of the board beacues it sets it as the bottom left corner of the pcb as the machine.

![Screenshot from December 3, 2026|349](<images/Screenshot 2026-12-03 at 21.26.00.png>)
when the calibration is complete i press cut this window pops up and i delete all the old files, press add and sellect the file i want to cut out. then press output and it starts automatically so i make sure to close the lid of the machine.
![Screenshot from December 3, 2026|339](<images/Screenshot 2026-12-03 at 21.26.19.png>)

![Screenshot from December 3, 2026|353](<images/Screenshot 2026-12-03 at 21.25.13.png>)

![Screenshot from December 3, 2026|350](<images/Screenshot 2026-12-03 at 21.24.46.png>)

![Screenshot from December 3, 2026|359](<images/Screenshot 2026-12-03 at 21.25.33.png>)

This version and 3 other versions had problems such as having the edge cut too close to the trace itself that there is no more copper to conduct the electricity, having really bad carving that all the traces are still connected to the ground etc.
what i did is to readjust the z orijin and recarve again and that worked for me but i had to make sure to increase the level a little to make it work for some reason.

after the final version was complete i made sure all the traces were working with a multimeter
![Screenshot from December 3, 2026|353](<images/Screenshot 2026-12-03 at 21.29.19.png>)

after i was done printing it and making sure all of the traces worked fully i started with the soldering prosedure
first i found all the components needed :
- 4 switches
- 2 red leds
- pin sockets 2 4x, 2 3x
- 4 pins
![Screenshot from December 17, 2026|352](<images/Screenshot 2026-12-17 at 20.15.13.png>)

![Screenshot from December 17, 2026|355](<images/Screenshot 2026-12-17 at 20.10.34.png>)
i started soldering with terrable technique which was to melt lead on the iron and try to drop that on the pcb but that turned out to ruin the boards entirely.
![Screenshot from December 17, 2026|361](<images/Screenshot 2026-12-17 at 20.10.53.png>)

I continued with a new method i set the heat to about 330 degrees celcius (anything hoter burns the pcb and peals the copper on top).  the new technique i used was to first dip the solder iron in the soldering paste -> put it on the copper plate i tried to solder and heat it up -> after the plate it heated then try to place the lead on the plate to make the lead stick and not get spread over the traces. 
![Screenshot from December 17, 2026|355](<images/Screenshot 2026-12-17 at 20.15.39.png>)
this method worked i was able to place enough lead on the pcb. the next part was to solder the components to place. the best way to do that was to place lead in one side place the component on top of it with a tweezer and press gentally while heating the lead to solder it to place.
![Screenshot from December 17, 2026|364](<images/Screenshot 2026-12-17 at 20.14.59.png>)
until here it all went great but after i started to have some dificulties with the smaller pices
![Screenshot from December 17, 2026|371](<images/Screenshot 2026-12-17 at 20.14.45.png>)
right in the last component the copper plate pealed off because the heat went up to 380 for some reason. to not give up i tried to patch it with copper tape by cutting it to the finest and tiniest size and try to place it where the pealed portion lied. even with that the lead refiused to stick on the copper tape. so i used some sort of pen like thing to make the lead stick on it. i mannaged to make it stick there but i had to form some sort of a bridge to make the led go in so i just decided to continue with how it is right now. 
now it was time to test the work and to put code in the esp32c6 i downloaded the arduino IDE
![Screenshot from December 7, 2026|355](<images/Screenshot 2026-12-07 at 18.23.19.png>)
i downloaded the arduino esp32 boards libary 
![Screenshot from December 7, 2026|357](<images/Screenshot 2026-12-07 at 18.26.43.png>)
then i sellect the device the location it is placed in wich is the unknown usb because i connected it with a type c cable(making sure it is a data cable)
![Screenshot from December 7, 2026|363](<images/Screenshot 2026-12-07 at 18.26.55.png>)
then i have to define the board and i sellect the "esp32c6 dev board" or "xiao esp32c6"
![Screenshot from December 7, 2026|382](<images/Screenshot 2026-12-07 at 18.27.31.png>)

![Screenshot from December 17, 2026|375](<images/Screenshot 2026-12-17 at 20.14.03.png>)
this is the code i tested my pcb board

![[FabBoothcampesp32 copy.ino]]

Video of it working

after making sure the pcb works i got this OLED screen 
![Screenshot from December 17, 2026|320](<images/Screenshot 2026-12-17 at 20.13.48.png>)
![Screenshot from December 17, 2026|326](<images/Screenshot 2026-12-17 at 20.13.34.png>)
and connected it to the esp32 c6  with these pins
SDA -> D4 
SCL -> D5 
VCC -> 3V3
GND -> GND.
i then printed a new pcb to change the direction of the project to play the game snake with a touch pad.
![Screenshot from December 17, 2026|332](<images/Screenshot 2026-12-17 at 20.13.14.png>)
so i solderd the pinsockets and the pins on the pcb then 
![Screenshot from December 17, 2026|336](<images/Screenshot 2026-12-17 at 20.12.37.png>)
the new dirrection is to use these copper tapes as the switches one goes to the 3.3v  -> 1M ohm resistor and the other cable connects to the ground
i then tested it 
![Screenshot from December 17, 2026|351](<images/Screenshot 2026-12-17 at 20.11.44.png>)

![Screenshot from December 17, 2026|353](<images/Screenshot 2026-12-17 at 20.11.58.png>)

![[board-testing-code.ino]]
![Screenshot from December 17, 2026|355](<images/Screenshot 2026-12-17 at 20.12.22.png>)

i calibrated and tested with several versions of the game. i had no progress at all the input wasnt recognised at all, as i continued i first blamed the resistor. the higher the resistors ohm value the more sensetive the input gets so i first changed it with a 10 ohm resistor. 
i calibraterd the treshholds then tested the program again but the code didnt work because the code which is supposed to light up the lamp was blocking the input i am trying to give with the D0 pin so the touch sensetive copper plates are now functioning properly with the new and latest code 
![[snake-game-one-input-touchpad.ino]]

Video of it working


the project worked but when i tried to squeeze everything inside the cube all the electronics just broke into pieces. 

![Screenshot from December 26, 2026|359](<images/Screenshot 2026-12-26 at 16.20.14.png>)

So i had to make a final version that fully works and fits perfectly in the box with an addition of adding a second input.
![Screenshot from December 26, 2026|355](<images/Screenshot 2026-12-26 at 15.20.35.png>)
i soldered all the components again and used curly SMD male pin header to make it more solid with more grip area to the pcb 
![Screenshot from December 26, 2026|362](<images/Screenshot 2026-12-26 at 15.20.22.png>)

since i used this male pin header i used this as an opportunity to learn clipping jumper wires.
here is my version of the tutorial
first we strip the cover of the wire
![Screenshot from December 26, 2026|413](<images/Screenshot 2026-12-26 at 15.19.46.png>)
![Screenshot from December 26, 2026|412](<images/Screenshot 2026-12-26 at 15.19.34.png>)
![Screenshot from December 26, 2026|418](<images/Screenshot 2026-12-26 at 15.19.23.png>)
after stiping it i twist it a few times to make it easier to push in the hole![Screenshot from December 26, 2026|407](<images/Screenshot 2026-12-26 at 16.49.31.png>)
then i take a piece of female stamped crimp terminal and slide the twisted wite through it.
![Screenshot from December 26, 2026|413](<images/Screenshot 2026-12-26 at 15.20.07.png>)
the important detail is that the spikey thing in on the female stamped crimp terminal must go over the rubber cover since it will be pressed and so will hold tight to it so if the copper part isnt allowing the spikes to go over the plastic cut it so that it is able to both touch the metal in the tip and the spikes ate able to touch the rubber.
![Screenshot from December 26, 2026|422](<images/Screenshot 2026-12-26 at 15.19.11.png>)
after inserting it correctly we use the cliamping tool to squeeze the metal spikes.
![Screenshot from December 26, 2026|427](<images/Screenshot 2026-12-26 at 15.18.58.png>)
![Screenshot from December 26, 2026|426](<images/Screenshot 2026-12-26 at 15.18.45.png>)
then we push the plastic case in to make a jumper wire
![Screenshot from December 26, 2026|413](<images/Screenshot 2026-12-26 at 15.18.06.png>)
![Screenshot from December 26, 2026|413](<images/Screenshot 2026-12-26 at 15.17.48.png>)
i also made the copper plates better by making more room to sense input 
![Screenshot from December 26, 2026|418](<images/Screenshot 2026-12-26 at 17.25.41.png>)
![Screenshot from December 26, 2026|423](<images/Screenshot 2026-12-26 at 17.25.55.png>)
