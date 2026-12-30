#include "../macos/Drawing.hpp"
#import <CoreText/CoreText.h>
#include <iostream>
using namespace show;
namespace fs = std::filesystem;
static constexpr double width = 1440, height = 720;
static void setInk(CGContextRef c, CGFloat v) {
    CGContextSetRGBFillColor(c, v, v, v, 1.);
}
// Prefer a complete phrase over a full line. Balance the remaining lengths
// without introducing line breaks in dates, English words or quoted titles.
static NSString *balanced(NSString *text, NSFont *type, double limit) {
    auto measure = [&](NSInteger i, NSInteger j) {
        return
            [[text substringWithRange:NSMakeRange(i, j - i)] sizeWithAttributes:@{NSFontAttributeName : type}]
                .width;
    };
    NSInteger n = text.length;
    if (measure(0, n) < limit) return text;
    auto isWord = [](unichar c) { return c < 128 && std::isalnum(static_cast<unsigned char>(c)); };
    std::vector<double> cost(n + 1, 1.e12);
    std::vector<int> next(n + 1, 0);
    cost[n] = 0.;
    for (NSInteger i = n - 1; i >= 0; --i) {
        for (NSInteger j = i + 1; j <= n; ++j) {
            double w = measure(i, j);
            if (w > limit - 3.) break;
            double penalty = 0;
            if (j != n) {
                unichar a = [text characterAtIndex:j - 1], b = [text characterAtIndex:j];
                if (isWord(a) && isWord(b)) continue;
                auto before = [text substringWithRange:NSMakeRange(j - 1, 1)],
                     after = [text substringWithRange:NSMakeRange(j, 1)];
                if ([@"《「（“" containsString:before] || [@"。，！？、：」》）”年月日" containsString:after])
                    continue;
                penalty = [@"。！？" containsString:before]     ? 0.
                          : [@"，、」》" containsString:before] ? 380.
                                                                : 5200.;
            }
            double score = cost[j] + penalty + sq(limit - w) * (j == n ? .63 : 1.);
            if (score < cost[i]) {
                cost[i] = score;
                next[i] = int(j);
            }
        }
    }
    if (!next[0]) return text;
    NSMutableArray *lines = [NSMutableArray array];
    for (int i = 0; i < n; i = next[i])
        [lines addObject:[text substringWithRange:NSMakeRange(i, next[i] - i)]];
    return [lines componentsJoinedByString:@"\n"];
}

static void caption(CGContextRef c, NSString *string, CGRect rect, CGFloat size, BOOL title) {
    auto type = [NSFont systemFontOfSize:size weight:title ? NSFontWeightSemibold : NSFontWeightRegular];
    auto style = [NSMutableParagraphStyle new];
    style.lineSpacing = 12;
    style.lineBreakMode = NSLineBreakByWordWrapping;
    if (!title && size > 25) string = balanced(string, type, rect.size.width);
    auto content = [[NSAttributedString alloc]
        initWithString:string
            attributes:@{
                NSFontAttributeName : type,
                NSParagraphStyleAttributeName : style,
                NSForegroundColorAttributeName : [NSColor colorWithSRGBRed:title ? .105 : .232
                                                                     green:title ? .097 : .22
                                                                      blue:title ? .12 : .26
                                                                     alpha:1]
            }];
    auto path = CGPathCreateWithRect(rect, nullptr);
    auto fs = CTFramesetterCreateWithAttributedString((__bridge CFAttributedStringRef)content);
    auto frame = CTFramesetterCreateFrame(fs, CFRangeMake(0, 0), path, nullptr);
    if (CTFrameGetVisibleStringRange(frame).length != NSInteger(content.length))
        throw std::runtime_error(std::string("Text overflow: ") + string.UTF8String);
    CGContextSaveGState(c);
    CGContextSetTextMatrix(c, CGAffineTransformIdentity);
    CTFrameDraw(frame, c);
    CGContextRestoreGState(c);
    CFRelease(frame);
    CFRelease(fs);
    CGPathRelease(path);
}
static double keyMoment(const std::string &key) {
    static const std::map<std::string, double> timing = {
        {"bunny", 1.71}, {"signs", .56}, {"shrimp", .79}, {"backroom", 1.15}};
    auto i = timing.find(key);
    return i == timing.end() ? 0. : i->second;
}
static NSData *jpeg(CGContextRef c) {
    NSMutableData *data = [NSMutableData data];
    auto dst =
        CGImageDestinationCreateWithData((__bridge CFMutableDataRef)data, CFSTR("public.jpeg"), 1, nullptr);
    auto image = CGBitmapContextCreateImage(c);
    auto props = @{(__bridge NSString *)kCGImageDestinationLossyCompressionQuality : @.93};
    CGImageDestinationAddImage(dst, image, (__bridge CFDictionaryRef)props);
    bool ok = CGImageDestinationFinalize(dst);
    CGImageRelease(image);
    CFRelease(dst);
    if (!ok) throw std::runtime_error("Card compression failed");
    return data;
}
static void body(CGContextRef c, const Card &card) {
    caption(c, cocoa::text(card.title), CGRectMake(755, 474, 634, 89), 49., YES);
    caption(c, cocoa::text(card.story), CGRectMake(755, 201, 615, 247), 31., NO);
    caption(c, cocoa::text("出处　" + card.credit), CGRectMake(755, 129, 621, 47), 24., NO);
}
static void illustrations(CGContextRef c, Scene &scene) {
    setInk(c, 1);
    CGContextFillRect(c, CGRectMake(0, 0, width, height));
    cocoa::paint(c, scene, CGRectMake(34, 50, 668, 629));
}
int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc != 3) return 2;
        fs::path media(argv[1]), pdfFile(argv[2]);
        fs::create_directories(media / "cards");
        fs::create_directories(media / "thumbs");
        fs::create_directories(pdfFile.parent_path());
        Library lib(media, cocoa::decode);
        auto url = [NSURL fileURLWithPath:@(pdfFile.c_str())];
        CGRect page = CGRectMake(0, 0, 720, 360);
        auto pdf = CGPDFContextCreateWithURL((__bridge CFURLRef)url, &page, nullptr);
        if (!pdf) return 1;
        unsigned n = 0;
        for (auto &style : catalog())
            for (int i = 0; i < int(style.cards.size()); i++)
                @autoreleasepool {
                    Pick p{style.id, i, everyone};
                    auto &card = p.card();
                    Scene scene(lib, p);
                    auto t = keyMoment(card.key);
                    if (t > 0) {
                        scene.tap({scene.width() * .43, scene.height() * .61});
                        for (int step = 0; step < int(t * 60); step++)
                            scene.advance(1. / 60.);
                    }
                    if (i == 0) {
                        Pick small = p;
                        if (small.id == "orbs") small.members = 1;
                        Scene sample(lib, small);
                        if (t > 0) {
                            sample.tap({sample.width() * .43, sample.height() * .61});
                            for (int step = 0; step < int(t * 60); step++)
                                sample.advance(1. / 60.);
                        }
                        auto c = cocoa::canvas(150, 112);
                        cocoa::paint(c.get(), sample, CGRectMake(0, 0, 150, 112));
                        cocoa::save(c.get(), media / "thumbs" / (style.id + ".png"));
                    }
                    auto c = cocoa::canvas(width, height);
                    illustrations(c.get(), scene);
                    auto picture = jpeg(c.get());
                    body(c.get(), card);
                    auto jpg = media / "cards" / (card.key + ".jpg");
                    if (![jpeg(c.get()) writeToFile:@(jpg.c_str()) atomically:YES]) return 1;
                    CGPDFContextBeginPage(pdf, nullptr);
                    CGContextSaveGState(pdf);
                    CGContextScaleCTM(pdf, .5, .5);
                    auto provider = CGDataProviderCreateWithCFData((__bridge CFDataRef)picture);
                    auto pageArt =
                        CGImageCreateWithJPEGDataProvider(provider, nullptr, true, kCGRenderingIntentDefault);
                    CGContextDrawImage(pdf, CGRectMake(0, 0, width, height), pageArt);
                    CGImageRelease(pageArt);
                    CGDataProviderRelease(provider);
                    body(pdf, card);
                    CGContextRestoreGState(pdf);
                    auto link = [NSURL URLWithString:cocoa::text(card.source)];
                    if (link)
                        CGPDFContextSetURLForRect(pdf, (__bridge CFURLRef)link, CGRectMake(370, 50, 330, 57));
                    CGPDFContextEndPage(pdf);
                    ++n;
                }
        CGPDFContextClose(pdf);
        CGContextRelease(pdf);
        std::cout << n << " cards" << std::endl;
    }
}
