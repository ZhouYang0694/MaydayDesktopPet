#import <PDFKit/PDFKit.h>
#import "../macos/Drawing.hpp"
#include "../core/State.hpp"
#include <iostream>

static NSString *joined(NSString *text) {
    return [[text componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]
        componentsJoinedByString:@""];
}
int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc < 3) return 2;
        auto pdf = [[PDFDocument alloc] initWithURL:[NSURL fileURLWithPath:@(argv[1])]];
        std::filesystem::path media = argv[2];
        if (!pdf || pdf.pageCount != show::album().size()) return 1;
        for (NSUInteger i = 0; i < pdf.pageCount; i++)
            @autoreleasepool {
                auto &card = show::album()[i].card();
                auto page = [pdf pageAtIndex:i];
                auto bounds = [page boundsForBox:kPDFDisplayBoxMediaBox];
                auto text = joined(page.string);
                auto title = joined(cocoa::text(card.title)), story = joined(cocoa::text(card.story));
                if (bounds.size.width != 720 || bounds.size.height != 360 || ![text containsString:title] ||
                    ![text containsString:story]) {
                    std::cerr << "Missing text or incorrect page size " << i + 1 << " "
                              << (text.UTF8String ?: "") << "\n";
                    return 1;
                }
                bool found = false;
                for (PDFAnnotation *a in page.annotations)
                    if ([a.URL.absoluteString isEqualToString:cocoa::text(card.source)] &&
                        NSPointInRect({396., 81.}, a.bounds))
                        found = true;
                if (!found) {
                    std::cerr << "Missing hyperlink " << i + 1 << "\n";
                    return 1;
                }
                auto file = media / "cards" / (card.key + ".jpg");
                auto data = [NSData dataWithContentsOfFile:@(file.c_str())];
                if (!data) return 1;
                auto image = cocoa::decode((const uint8_t *)data.bytes, data.length);
                auto bitmap = static_cast<CGImageRef>(image.get());
                if (!bitmap || CGImageGetWidth(bitmap) != 1440 || CGImageGetHeight(bitmap) != 720) return 1;
                auto output = cocoa::canvas(720, 360);
                CGContextSetRGBFillColor(output.get(), 1, 1, 1, 1);
                CGContextFillRect(output.get(), bounds);
                CGContextDrawPDFPage(output.get(), page.pageRef);
                if (argc > 3) cocoa::save(output.get(), std::filesystem::path(argv[3]) / (card.key + ".png"));
            }
        std::cout << pdf.pageCount
                  << " pages verified with PDFKit, including text, size, links and offline cards\n";
    }
}
