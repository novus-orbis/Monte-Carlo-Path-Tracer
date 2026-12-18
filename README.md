# Monte Carlo Path Tracer
A basic path tracer written in C++. I wrote this as a demonstration of what I've learned from the literature I've read about 3D graphics.
The path tracer is a library that uses code to make scenes to render. Scenes are be built, configured, and rendered via the functions and
classes provided by the main header. This renderer uses a right handed Z-up Cartesian coordinate system for positioning objects.

# Features
### Configurable Camera
- Origin
- Rotation
- Focal Length
- Sensor Width
- Render Dimensions
### Scene Primitives
- Sphere
- Triangle (CCW wound)
- Quadrilateral (coplanar only)
### Materials
- Lambertian Diffuse
- Emissive (light)
- Metallic
- Glass
### Saving Renders
- Save renders in the Netpbm format as .ppm or pfm

# Example Scene Code
