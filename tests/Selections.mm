#import "../macos/Drawing.hpp"
#include "../core/State.hpp"
#include <iostream>
using namespace show;
int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc != 4) return 2;
        Library lib(argv[1], cocoa::decode);
        int col = 320, row = 165, n = 0;
        for (auto p : album())
            if (p.selectable()) n++;
        auto c = cocoa::canvas(5 * col, n * row);
        CGContextSetRGBFillColor(c.get(), .943, .954, .977, 1);
        CGContextFillRect(c.get(), CGRectMake(0, 0, 5 * col, n * row));
        for (auto p : album())
            if (p.selectable()) {
                --n;
                std::cout << p.card().key << " ";
                for (int j = 0; j < 5; j++) {
                    if (!(p.available() & (1 << j))) continue;
                    p.members = 1 << j;
                    Scene scene(lib, p);
                    int frames = std::stoi(argv[3]);
                    if (frames) scene.tap({scene.width() * .5, scene.height() * .65});
                    for (int f = 0; f < frames; f++)
                        scene.advance(1. / 60.);
                    auto frame = CGRectMake(j * col + 6, n * row + 4, col - 12, row - 8);
                    CGContextSaveGState(c.get());
                    CGContextClipToRect(c.get(), frame);
                    cocoa::paint(c.get(), scene, frame);
                    CGContextRestoreGState(c.get());
                }
            }
        std::cout << std::endl;
        cocoa::save(c.get(), argv[2]);
    }
}
