#pragma once
#import <AppKit/AppKit.h>
namespace pink {
inline void paint(CGContextRef c, unsigned hex, CGFloat opacity = 1) {
    CGContextSetRGBFillColor(c, (hex >> 16) / 255., ((hex >> 8) & 255) / 255., (hex & 255) / 255., opacity);
}
inline void ellipse(CGContextRef c, double cx, double cy, double w, double h) {
    CGContextFillEllipseInRect(c, CGRectMake(cx - w * .5, cy - h * .5, w, h));
}
inline void mouth(CGContextRef c, double thickness) {
    CGContextBeginPath(c);
    CGContextMoveToPoint(c, -89, 96);
    CGContextAddCurveToPoint(c, -66, 121, -41, 121, -16, 101);
    CGContextAddQuadCurveToPoint(c, 0, 88, 16, 101);
    CGContextAddCurveToPoint(c, 41, 121, 66, 121, 89, 96);
    CGContextSetLineWidth(c, thickness);
    CGContextSetLineCap(c, kCGLineCapRound);
    CGContextStrokePath(c);
}
// Draw the independent 18 pt template directly on the status button.
inline NSImage *statusIcon() {
    auto icon = [NSImage imageWithSize:NSMakeSize(21, 18)
                               flipped:YES
                        drawingHandler:^BOOL(NSRect box) {
                            auto c = NSGraphicsContext.currentContext.CGContext;
                            CGContextSaveGState(c);
                            CGContextTranslateCTM(c, NSMidX(box), NSMidY(box));
                            CGContextSetLineWidth(c, 1.56);
                            CGContextSetRGBStrokeColor(c, 0, 0, 0, 1);
                            CGContextStrokeEllipseInRect(c, CGRectMake(-7.79, -7.79, 15.58, 15.58));
                            CGContextRotateCTM(c, -.11);
                            paint(c, 0);
                            ellipse(c, -2.15, -1.74, 2.36, 3.93);
                            ellipse(c, 2.15, -1.74, 2.36, 3.93);
                            CGContextScaleCTM(c, .035, .032);
                            CGContextTranslateCTM(c, 0, -29);
                            mouth(c, 45.);
                            CGContextRestoreGState(c);
                            return YES;
                        }];
    [icon setTemplate:YES];
    icon.accessibilityDescription = @"五月之约";
    return icon;
}
} // namespace pink
