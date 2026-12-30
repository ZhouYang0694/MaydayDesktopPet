#import "../macos/Drawing.hpp"
#import <CoreText/CoreText.h>
#include "../core/State.hpp"
#include <cstdio>
using namespace show;

struct Set {
    std::string title;
    std::vector<std::string> cards;
};
static const Set program[] = {
    {"打开桌面", {"pink", "blue", "bunny", "future", "srrose", "shrimp"}},
    {"阿信的六个瞬间", {"apple", "balloon", "racer", "pepsi", "thai", "orbit"}},
    {"唱到看台前", {"stadium", "express", "roadster", "giant", "horizon", "threeguitar"}},
    {"再拍一张合照", {"school", "graduation", "rewind", "park", "parkseat", "hello"}},
    {"一起唱", {"handrose", "family", "circle", "seats", "chorus"}},
    {"唱片里的时光", {"first", "loves", "poem", "autobio", "backroom"}},
    {"演出还没结束", {"heroes", "signs", "golden", "carrot", "karaoke"}}};
static Pick entry(const std::string &key) {
    for (auto p : album())
        if (p.card().key == key) return p;
    throw std::runtime_error("No entry for " + key);
}
static void label(CGContextRef c, std::string text, double x, double y, double px, bool left = false) {
    auto attributes = @{
        NSFontAttributeName : [NSFont systemFontOfSize:px
                                                weight:left ? NSFontWeightSemibold : NSFontWeightMedium],
        NSForegroundColorAttributeName : [NSColor colorWithSRGBRed:.115 green:.158 blue:.239 alpha:.94]
    };
    auto caption = [[NSAttributedString alloc] initWithString:cocoa::text(text) attributes:attributes];
    CTLineRef line = CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)caption);
    CGFloat length = CTLineGetTypographicBounds(line, nullptr, nullptr, nullptr);
    CGContextSetTextMatrix(c, CGAffineTransformIdentity);
    CGContextSetTextPosition(c, left ? x : x - length * .5, y);
    CTLineDraw(line, c);
    CFRelease(line);
}
static void play(Library &lib, const Set &set, bool compact) {
    int width = compact ? 1120 : 1920, height = compact ? 288 : 1080, rate = compact ? 24 : 60;
    int duration = compact ? 4 : 6;
    auto image = cocoa::canvas(width, height);
    auto c = image.get();
    std::vector<std::unique_ptr<Scene>> takes;
    for (auto &name : set.cards) {
        auto p = entry(name);
        if (compact && p.id == "orbs") p.members = 1;
        takes.emplace_back(std::make_unique<Scene>(lib, p));
    }
    for (int frame = 0; frame < rate * duration; frame++)
        @autoreleasepool {
            CGContextSetRGBFillColor(c, 1., 1., 1., 1.);
            CGContextFillRect(c, CGRectMake(0, 0, width, height));
            if (!compact) {
                label(c, set.title, 87, 982, 46., true);
                label(c, "五月之约", 1740, 982, 33.);
            }
            for (int i = 0; i < int(takes.size()); i++) {
                Scene &s = *takes[i];
                bool firstRow = i < 3;
                int count = firstRow ? 3 : int(takes.size()) - 3;
                double col = compact ? 280. : 1788. / count;
                double cx = compact ? col * (i + .5) : 66 + col * (i % 3 + .5);
                double h = compact ? (i == 0 ? 179. : 264.) : 350.;
                double base = compact ? (i == 0 ? 46. : 12.) : firstRow ? 584. : 142.;
                if (!compact) label(c, s.selection().card().title, cx, base - 37., 29.5);
                auto area = CGRectMake(cx - col / 2. + 12, base, col - 24, h);
                bool soon = frame == int(rate * ((compact ? .21 : .51) + i * .069));
                if (soon && s.selection().card().key != "stadium") s.tap({s.width() * .56, s.height() * .55});
                if (s.selection().card().key == "stadium") {
                    for (int k = 0; k < 4; k++)
                        if (frame == int(rate * (.57 + .52 * k))) s.tap({155. + 171 * k, 146});
                }
                s.advance(1. / rate);
                cocoa::paint(c, s, area);
            }
            if (!compact) {
                auto alpha = 1 - ease(std::min(frame, duration * rate - 1 - frame) / (rate * .2));
                CGContextSetRGBFillColor(c, 1., 1., 1., alpha);
                CGContextFillRect(c, CGRectMake(0, 0, width, height));
            }
            auto line = CGBitmapContextGetBytesPerRow(c);
            auto bytes = (uint8_t *)CGBitmapContextGetData(c);
            for (int row = 0; row < height; row++)
                if (fwrite(bytes + row * line, width * 4, 1, stdout) != 1)
                    throw std::runtime_error("Broken stream");
        }
}
int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc != 3) return 2;
        Library lib(argv[1], cocoa::decode);
        std::string mode = argv[2];
        if (mode == "readme")
            play(lib, {"", {"pink", "apple", "bunny", "blue"}}, true);
        else if (mode == "all")
            for (auto &set : program)
                play(lib, set, false);
        else
            return 2;
    }
}
