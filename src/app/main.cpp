// mpm_app: run a demo scene and dump frames as images.
//
//   mpm_app --list
//   mpm_app --scene jelly_drop --frames 180 --out frames
//   ffmpeg -framerate 60 -i frames/%04d.ppm -pix_fmt yuv420p jelly.mp4

#include "app/image_writer.hpp"
#include "scene/scenes.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <string>
#include <string_view>

namespace {

struct Options {
    std::string scene = "jelly_drop";
    int frames = 180;
    int fps = 60;
    int imageSize = 512;
    std::filesystem::path out = "frames";
    bool list = false;
};

void printUsage() {
    std::puts("usage: mpm_app [--scene NAME] [--frames N] [--fps N] [--size PX] [--out DIR] "
              "[--list]");
}

Options parseArgs(int argc, char** argv) {
    Options o;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        auto next = [&]() -> std::string {
            if (i + 1 >= argc) throw std::runtime_error("missing value for " + std::string(arg));
            return argv[++i];
        };
        if (arg == "--scene") o.scene = next();
        else if (arg == "--frames") o.frames = std::stoi(next());
        else if (arg == "--fps") o.fps = std::stoi(next());
        else if (arg == "--size") o.imageSize = std::stoi(next());
        else if (arg == "--out") o.out = next();
        else if (arg == "--list") o.list = true;
        else if (arg == "-h" || arg == "--help") { printUsage(); std::exit(0); }
        else throw std::runtime_error("unknown argument: " + std::string(arg));
    }
    return o;
}

} // namespace

int main(int argc, char** argv) try {
    const Options opt = parseArgs(argc, argv);

    if (opt.list) {
        for (const auto& s : mpm::sceneRegistry())
            std::printf("  %-20.*s %.*s\n", static_cast<int>(s.name.size()), s.name.data(),
                        static_cast<int>(s.description.size()), s.description.data());
        return 0;
    }

    const mpm::SceneEntry* scene = mpm::findScene(opt.scene);
    if (!scene) {
        std::fprintf(stderr, "unknown scene '%s' (see --list)\n", opt.scene.c_str());
        return 1;
    }

    mpm::Simulation sim(scene->config);
    scene->build(sim);
    std::filesystem::create_directories(opt.out);
    std::printf("scene '%s': %zu particles, grid %d^2, dt %g\n", opt.scene.c_str(),
                sim.particles().size(), sim.grid().resolution(),
                static_cast<double>(sim.config().dt));

    const mpm::Real frameDt = mpm::Real(1) / static_cast<mpm::Real>(opt.fps);
    const auto start = std::chrono::steady_clock::now();
    for (int f = 0; f < opt.frames; ++f) {
        char name[32];
        std::snprintf(name, sizeof(name), "%04d.ppm", f);
        mpm::app::writeFramePPM(sim, opt.out / name, opt.imageSize);
        sim.advance(frameDt);
        std::printf("\rframe %d/%d", f + 1, opt.frames);
        std::fflush(stdout);
    }
    const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
    std::printf("\ndone in %.2fs -> %s/\n", elapsed.count(), opt.out.string().c_str());
    return 0;
} catch (const std::exception& e) {
    std::fprintf(stderr, "error: %s\n", e.what());
    return 1;
}
