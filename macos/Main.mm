#import "Mayday.hpp"
int main() {
    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyAccessory];
        __attribute__((objc_precise_lifetime)) MDShelf *shelf = [MDShelf new];
        app.delegate = shelf;
        [app run];
    }
    return 0;
}
