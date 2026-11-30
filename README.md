Description: To generate an animated 3D ASCII toroidal (donut) shape which is able to be viewed in a standard console/terminal. A 3D model is rotated and then 2D projected with support for z-buffering for depth and surface normals for shading.

Technologies: 
C++ (C++11 or later)
3D Rotation Matrices & Parametric Geometry
Perspective Projection & Z-Buffering (Depth Buffering)
Surface Normal Lighting & ASCII Shading
ANSI Escape Sequences & Terminal Rendering


Features:
Draws a spinning 3D donut shape made out of text characters inside your terminal.
Keeps the donut rotating smoothly and evenly across the screen.
Hides the back side of the donut so only the front side shows, just like in real life.
Uses brighter symbols (like `@` and `#`) for lit spots and softer symbols (like `.` and `,`) for shaded spots.
Refreshes the same spot on screen over and over instead of scrolling down like a log. 

Tech Stack:
C++11 + Standard Library (<iostream>, <vector>, <cmath>, <thread>, <chrono>)
g++ compiler 
ANSI-compatible terminal emulator
