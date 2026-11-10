* Demo.R  --  Resources for the template program
* This is the RMAKER source for the Mac C template application.
*
* The menu items for things that aren't in the template (yet) have
* been dimmed.  As things are filled in, you'll have to edit this 
* file to un-dim & thus activate the corresponding menu items.
*
* 23-Jul-86 JSF Updated for Mac C 5.0
* 18-Feb-86 JSF Updated for RMaker 2.0d1
* 11-Aug-85 RBD	Updated for newer RMAKER which now works OK except
*	    for processing \0D as a return.  You still gotta fix up
*	    the dialog with Redit.

Demo.rsrc
RSRC????

TYPE WIND
  ,256
Please Wait ...
50 50 250 250
Visible GoAway
0
0

TYPE MENU
  ,1
\14
About Bob's Demo...
(-

  ,256
File
Quit

  ,257
Edit
(Undo /Z
(-
Cut/X
Copy/C
Paste/V
Clear/D

  ,258
Options
New Edit Window
New Scrawl Window
(-
Play a tune

TYPE DLOG
  ,256 (32)

55 102 197 399
Visible NoGoAway
1
0
256


TYPE DITL
  ,256 (32)
2

button
114 97 133 201
Resume Demo

staticText Disabled
9 30 105 274
This program was written as an example of native Macintosh application ++
programming in C, using Consulair Mac C Version 5.0. ++
\0D\0DWritten by Bob Denny, Alisa Systems

