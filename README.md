#	PCBauble: a CH32V003-based, low-power & low-cost Christmas decoration

##	Hardware

*	CH32V003 in SOP-16 footprint. Every pin is utilised for simple GPIO-based control of the LEDs with the except of the SWIO and RST pins

###	Schematic
![Schematic](schematic.png)

###	PCB - Front
![PCB Front](front.png)
![Finished PCB Front](front_finished.jpg)

###	PCB - Back
![PCB Back](back.png)
![Finished PCB Back](back_finished.jpg)

##	Software

*	I utilised Cnlohr's ch32fun SDK, leveraging the autowake standby functionality of the library to greatly reduce power consumption
