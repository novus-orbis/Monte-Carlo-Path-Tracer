#include "camera.hpp"
#include "material.hpp"
#include "quad.hpp"
#include "world.hpp"

#include "path_tracer.hpp"

int main() {
    auto camera = Camera(Vec3(0.278F, -0.8F, 0.273F), Vec3(90.0F, 0.0F, 0.0F), 512, 512, 35.0F, 25.0F);

    Diffuse white = Diffuse(Color(0.7355122603599159F, 0.73867550258210657F, 0.72153193868759924F));
    Diffuse red = Diffuse(Color(0.49506868180591201F, 0.053518590586661238F, 0.049102383826559258F));
    Diffuse green = Diffuse(Color(0.084520183578195948F, 0.38323505256758955F, 0.080361493166368536F));
    Emissive light = Emissive(Color(16.978032556476808, 8.4613118016025961, 1.7325466211985083), 1.0F);

    World world;

    // floor
    world.add(std::make_unique<Quad>(Vec3(0.0032F, 0.0F, 0.0F), Vec3(0.556F, 0.0F, 0.0F), Vec3(0.556F, 0.5592F, 0.0F), Vec3(0.0064F, 0.5592F, 0.0F), &white));

    // ceiling
    world.add(std::make_unique<Quad>(Vec3(0.556F, 0.0F, 0.5488F), Vec3(0.343F, 0.227F, 0.5488F), Vec3(0.343F, 0.332F, 0.5488F), Vec3(0.556F, 0.5592F, 0.5488F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.556F, 0.0F, 0.5488F), Vec3(0.0F, 0.0F, 0.5488F), Vec3(0.213F, 0.227F, 0.5488F), Vec3(0.343F, 0.227F, 0.5488F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.0F, 0.5592F, 0.5488F), Vec3(0.213F, 0.332F, 0.5488F), Vec3(0.213F, 0.227F, 0.5488F), Vec3(0.0F, 0.0F, 0.5488F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.556F, 0.5592F, 0.5488), Vec3(0.343F, 0.332F, 0.5488F), Vec3(0.213F, 0.332F, 0.5488F), Vec3(0.0F, 0.5592F, 0.5488F), &white));

    // light
    world.add(std::make_unique<Quad>(Vec3(0.213F, 0.227F, 0.5488F), Vec3(0.213F, 0.332F, 0.5488F), Vec3(0.343F, 0.332F, 0.5488F), Vec3(0.343F, 0.227F, 0.5488F), &light));

    // back wall
    world.add(std::make_unique<Quad>(Vec3(0.0064F, 0.5592F, 0.0F), Vec3(0.556F, 0.5592F, 0.0F), Vec3(0.556F, 0.5592F, 0.5488F), Vec3(0.0F, 0.5592F, 0.5488F), &white));

    // left wall
    world.add(std::make_unique<Quad>(Vec3(0.0032F, 0.0F, 0.0F), Vec3(0.0F, 0.0F, 0.5488F), Vec3(0.0F, 0.5592F, 0.5488F), Vec3(0.0064F, 0.5592F, 0.0F), &red));

    // right wall
    world.add(std::make_unique<Quad>(Vec3(0.556F, 0.5592F, 0.0F), Vec3(0.556F, 0.5592F, 0.5488F), Vec3(0.556F, 0.0F, 0.5488F), Vec3(0.556F, 0.0F, 0.0F), &green));

    // short block
    world.add(std::make_unique<Quad>(Vec3(0.426F, 0.065F, 0.165F), Vec3(0.474F, 0.225F, 0.165F), Vec3(0.316F, 0.272F, 0.165F), Vec3(0.266F, 0.114F, 0.165F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.266F, 0.114F, 0.0F), Vec3(0.266F, 0.114F, 0.165F), Vec3(0.316F, 0.272F, 0.165F), Vec3(0.316F, 0.272F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.426F, 0.065F, 0.0F), Vec3(0.426F, 0.065F, 0.165F), Vec3(0.266F, 0.114F, 0.165F), Vec3(0.266F, 0.114F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.474F, 0.225F, 0.0F), Vec3(0.474F, 0.225F, 0.165F), Vec3(0.426F, 0.065F, 0.165F), Vec3(0.426F, 0.065F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.316F, 0.272F, 0.0F), Vec3(0.316F, 0.272F, 0.165F), Vec3(0.474F, 0.225F, 0.165F), Vec3(0.474F, 0.225F, 0.0F), &white));

    // tall block
    world.add(std::make_unique<Quad>(Vec3(0.133F, 0.247F, 0.330F), Vec3(0.291F, 0.296F, 0.330F), Vec3(0.242F, 0.456F, 0.330F), Vec3(0.084F, 0.406F, 0.330F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.133F, 0.247F, 0.0F), Vec3(0.133F, 0.247F, 0.330F), Vec3(0.084F, 0.406F, 0.330F), Vec3(0.084F, 0.406F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.084F, 0.406F, 0.0F), Vec3(0.084F, 0.406F, 0.330F), Vec3(0.242F, 0.456F, 0.330F), Vec3(0.242F, 0.456F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.242F, 0.456F, 0.0F), Vec3(0.242F, 0.456F, 0.330F), Vec3(0.291F, 0.296F, 0.330F), Vec3(0.291F, 0.296F, 0.0F), &white));
    world.add(std::make_unique<Quad>(Vec3(0.291F, 0.296F, 0.0F), Vec3(0.291F, 0.296F, 0.330F), Vec3(0.133F, 0.247F, 0.330F), Vec3(0.133F, 0.247F, 0.0F), &white));

    RenderParameters parameters = {.samples = 512};
    RenderBuffer buffer = render(camera, world, parameters);
    buffer.write_ppm("render.ppm");

    return 0;
}