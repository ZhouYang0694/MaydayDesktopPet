#import "../macos/Drawing.hpp"
#include "../core/State.hpp"
#include <iostream>
using namespace show;
namespace fs = std::filesystem;
int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc < 5) return 2;
        fs::path media = argv[1], out = argv[2];
        fs::create_directories(out);
        Library library(media, cocoa::decode);
        const int height = std::stoi(argv[3]);
        for (int i = 4; i < argc; ++i)
            @autoreleasepool {
                std::istringstream row(argv[i]);
                std::string key;
                std::getline(row, key, ':');
                auto it =
                    std::find_if(album().begin(), album().end(), [&](auto p) { return p.card().key == key; });
                if (it == album().end()) throw std::runtime_error("Unknown " + key);
                Scene scene(library, *it);
                double moment = 0, time;
                std::vector<double> frames;
                while (row >> time)
                    frames.push_back(time);
                if (frames.empty()) frames = {0, .76, 1.66, 2.36};
                int width = int(std::round(height * scene.aspect()));
                auto c = cocoa::canvas(width * frames.size(), height);
                for (size_t k = 0; k < frames.size(); ++k) {
                    if (k == 0) scene.tap({scene.width() * .58, scene.height() * .43});
                    while (moment + 1. / 120. < frames[k]) {
                        scene.advance(1. / 60.);
                        moment += 1. / 60.;
                    }
                    auto box = CGRectMake(k * width, 0, width, height);
                    CGContextSaveGState(c.get());
                    CGContextClipToRect(c.get(), box);
                    if (frames.size() > 1) {
                        CGContextSetRGBFillColor(c.get(), .92 + double(k % 2) * .05,
                                                 .94 + double(k % 2) * .04, .97 + double(k % 2) * .03, 1.);
                        CGContextFillRect(c.get(), box);
                    }
                    cocoa::paint(c.get(), scene, box);
                    CGContextRestoreGState(c.get());
                }
                cocoa::save(c.get(), out / (key + ".png"));
                std::cout << key << " " << scene.layers().size() << " parts" << std::endl;
            }
    }
}
