# Monte Carlo Path Tracer
A basic path tracer written in C++. I wrote this as a demonstration of what I've learned from the literature I've read about 3D graphics.
The path tracer is a library that uses code to make scenes to render. Scenes are be built, configured, and rendered via the functions and
classes provided by `path_tracer.hpp`. This renderer uses a right handed Z-up Cartesian coordinate system for positioning objects.

# Features
### Configurable Camera
- Origin
- Rotation
- Focal Length (in mm)
- Sensor Width (in mm)
- Render Dimensions
### Scene Primitives
- Sphere
- Triangle (CCW wound)
- Quad (coplanar only, expects 4 points in perimeter order)
### Materials
- Lambertian Diffuse
    - Simulates ideal rough surfaces without specular reflections
    - Adjustable reflection color
- Emissive
    - Simulates surfaces that emit light
    - Adjustable emission color
- Metallic
    - Simulates surfaces that only reflect (i.e. metals)
    - Adjustable reflection color and roughness
- Glass
    - Simulates materials that transmit and refract light
    - Adjustable transmission color and material refractive index
### Rendering
- Render with sample count, max ray depth, and anti-aliasing filter width
- Save renders in the Netpbm format as .ppm or .pfm

# Example Scene Code
```cpp
#include <memory>
#include <path_tracer.hpp>

int main() {
    Diffuse red = Diffuse(Color(1.0F, 0.0F, 0.0F));
    Diffuse green = Diffuse(Color(0.0F, 1.0F, 0.0F));
    Diffuse blue = Diffuse(Color(0.0F, 0.0F, 1.0F));
    Diffuse gray = Diffuse(Color(0.5F, 0.5F, 0.5F));
    Metallic metal = Metallic(Color(1.0F, 0.6795F, 0.0F), 0.2F);

    auto world = World(Color(0.2423F, 0.6172F, 0.8308F));
    world.add(std::make_unique<Sphere>(Vec3(-0.4F, 0.4F, 0.25F), 0.25F, &red));
    world.add(std::make_unique<Sphere>(Vec3(0.0F, 0.0F, 0.25F), 0.25F, &green));
    world.add(std::make_unique<Sphere>(Vec3(0.4F, 0.4F, 0.25F), 0.25F, &blue));
    world.add(std::make_unique<Sphere>(Vec3(0.0F, 1.1F, 0.5F), 0.5F, &metal));
    world.add(std::make_unique<Quad>(
        Vec3(-100.0F, -100.0F, 0.0F),
        Vec3(100.0F, -100.0F, 0.0F),
        Vec3(100.0F, 100.0F, 0.0F),
        Vec3(-100.0F, 100.0F, 0.0F), 
        &gray
    ));

    auto camera = Camera(Vec3(0.0F, -1.61081F, 1.36116F), Vec3(65.0F, 0.0F, 0.0F), 512, 512, 50.0F);
    RenderParameters parameters = {.samples = 16};
    RenderBuffer buffer = render(camera, world, parameters);
    buffer.write_ppm("render.ppm");
}
```
### Expected Output
![Example Scene Render](example_renders/example_code.png)

# Example Renders
### Cornell Box
The Cornell box rendered with my path tracer based on the original data provided by Cornell.\
![Cornell Box Render](example_renders/cornell_box.png)
### Glass Bubble
The the red and blue spheres are viewed through a 30 mm thick glass bubble.\
![Cornell Box Render](example_renders/glass_bubble.png)