# Virtual Reality and Visualization (CMPS 615) Class Projects

## About

Class projects and files for Virtual Reality and Visualization (CMPS 615) in the Spring of 2009.

## Context

The main work is a class project: a virtual roman candle. The user holds a tracked wand and wears a head-mounted display (HMD). When the user shakes the wand, the candle fires projectiles that leave a trail of sparks and then explode. The program uses the VR Juggler suite for the tracker (InterSense IS-900) and the HMD (eMagin Z800 3DVisor).

These files are from other sources:

- `box`: a VR Juggler sample application (VR Juggler is (C) Iowa State University, GNU LGPL), with optional code for a PHANToM haptic device and VR Juggler configuration files from the lab.
- `model.C`, `model.H` and `milkshapeModel.C`/`.H` in `project` and `project_windows`: the Milkshape 3D model loader by Brett Porter, taken without changes from the CajunBot visualizer source code. `terrain_large.ms3d` and `grass.bmp` are also from the CajunBot visualizer.
- `utils.C`/`utils.H`: the pseudo-Gaussian random number function by Christoph Borst (originally by Donald H. House), and a cubic spline routine that C. Borst derived from C. de Boor's `cubspl` routine and the TSpline class by Rene Brun and Fons Rademakers. The spline routine was only for the CMPS 415/515 class and is not for distribution, so its code is not in this repository. Without it, `project_prelim`, `project_windows` and `project` do not link.
- The proposal includes a photo from Wikimedia Commons (`RomanCandleBurst.jpg`).

## project: Virtual roman candle

- Project proposal, with the plan for each week: [PDF](project/project_proposal.pdf), [ODT](project/project_proposal.odt)
- Final report, "A Particle-based Virtual Roman Candle": [PDF](project/report.pdf), [ODT](project/report.odt)

The PDF files are exports of the ODT files, made in 2026 with LibreOffice.

The virtual world has a textured ground model and a candle: a textured cylinder that follows the pose of the wand. When the tip of the candle moves faster than a configured speed, the candle fires a projectile. The path of each projectile is a natural cubic spline through 4 control points. The first point is at the candle base. The program calculates the other points from Gaussian random values for the distance along the candle direction and for the distance to the side. Each projectile has particles for the spark trail and for the explosion at the end of the path. The particle start speeds and colors also come from Gaussian random values. The program keeps a number of projectile paths in memory and uses them again. `config.txt` sets the parameters, and the `juggler_configs*.txt` files list the VR Juggler configurations for each device setup (standalone, wand and monitor, wand and HMD, wand and projector).

The project was developed on Linux with simulated devices. The lab hardware needed Windows, so `project_windows` is the Windows version from the same day. The report gives these limitations:

- On Windows, the textured ground model did not work, so a gray ground plane replaces it.
- The HMD has a resolution of 800x600, so some sparks are too small to see.
- The HMD has a limited field of view, so it is difficult to follow projectiles that fly in different directions.

`compile_and_run.sh` shows the build and run commands. The build needs VR Juggler (`VJ_BASE_DIR`).

## project_prelim: Desktop prototype

A desktop OpenGL/GLUT version of the roman candle, before the move to VR Juggler. It has the candle, projectiles on spline paths, particles, lights and a camera, and reads its parameters from `config.txt`. The proposal says that the project started from a particle system assignment in the computer graphics class.
