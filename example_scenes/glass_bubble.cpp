#include <memory>
#include <path_tracer.hpp>

int main() {
    Glass glass_outer = Glass(Color(1.0F, 1.0F, 1.0F), 1.5F);
    Glass glass_inner = Glass(Color(1.0F, 1.0F, 1.0F), 1.0F / 1.5F);
    Diffuse red = Diffuse(Color(0.8F, 0.06F, 0.08F));
    Diffuse blue = Diffuse(Color(0.05F, 0.12F, 0.6F));
    Emissive light = Emissive(Color(1.0F, 1.0F, 1.0F), 50.0F);
    Diffuse white = Diffuse(Color(0.8F, 0.8F, 0.8F));

    World world;
    world.add(std::make_unique<Sphere>(Vec3(0.0F, 0.0F, 0.502F), 0.5F, &glass_outer));
    world.add(std::make_unique<Sphere>(Vec3(0.0F, 0.0F, 0.502F), 0.470F, &glass_inner));
    world.add(std::make_unique<Sphere>(Vec3(-0.3F, 0.8F, 0.25F), 0.25, &red));
    world.add(std::make_unique<Sphere>(Vec3(0.3F, 0.6F, 0.125F), 0.125, &blue));
    world.add(std::make_unique<Sphere>(Vec3(0.1F, 1.0F, 0.05F), 0.05, &light));
    world.add(std::make_unique<Quad>(
        Vec3(-100.0F, -100.0F, 0.0F),
        Vec3(100.0F, -100.0F, 0.0F),
        Vec3(100.0F, 100.0F, 0.0F),
        Vec3(-100.0F, 100.0F, 0.0F), 
        &white
    ));

    Camera camera = Camera(Vec3(0.293853F, -1.48407F, 1.13596F), Vec3(67.2F, 0.0F, 11.2F), 512, 512, 50.0F);

    RenderParameters parameters = {.samples = 2048, .ray_depth = 10};
    RenderBuffer buffer = render(camera, world, parameters);
    buffer.write_ppm("render.ppm");

    return 0;
}