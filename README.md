# Clear Note



### Core
ClearNote investigates how firmware architecture and hardware design choices affect responsiveness and power efficiency in a low-power E-Ink embedded system.

 







### Your productivity monster
I have ran into problems of always wanting to learn or write down quick notes, yet I have found it very inconvient to carry my own pen and paper to write things down. And every time I would write something in my phone I would get distracted and forget what I was trying to write down in the first place. Which led me to want to build my own device that would solve the distraction aspects of phones by being very minamalistic while also being convienet like a pen and paper. Which led me to design Clear note.
The form factor is heavily designed by the brilliant [Ashtf](https://www.youtube.com/watch?v=pf3BxNq1cp4&list=PLTp63iou1QwVIQdRVYZMRFWzoxn4KbLYZ&index=31) and his project of his own productivty tool (which is absolutley brilliant). While was also inspired by the Galaxy Note series for the ability to draw percise notes on screens, IPod for the simple download and listen music functionality, and DSI for the form and UI.

---

### Key aspects
I am designing this to have the following functioanlity
- Simple and usable keyboard
- 360 rotating Clamshell design
- Audio playback from an SD card and headphone jack
- File navigations for saving and playing music
- TFT touch screen display
- Volume ajustment
- USB-C charging
- Real Time Clock

---
### OLD KiCad Schamatic
![clearnote_schem](clear_note_schem_81425.png)
I used to be so young and unaware of just how much this project would really need.

### Current Altium Schem & PCB



#
My current code which is working in parts to ensure the keyboard logic, tft screen, and SD card all work together nicley before commiting to anything crazy. Yet I will commit to some very fun stuff very soon.

#
I understand my ambition for this project, and I do know that this will take me a while before this project is exactly like how I want. Yet I can not wait for this to truly be formed.

---
#
It's currently 9/16/25 and I am just trying to figure out the kinks of the actual sending of the sentence to the SD card and ensuring all the keyboard logic works before I make a bigger keyboard, but I was curious on what gpt could make and it gave me some really good ideas on what the overall product of this code can look like.
Also it just occured to me that I have to change some logic because I have had my ili9341 the wrong orientation that it is going to be when the project is finished.

---

# Update: As of the month of July 2026
My real development code under the branch Firmware is where the RTOS lives, and where my project is being properly develop along the code side of things.
