#pragma once
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>
#import "Drawing.hpp"
#include "../core/State.hpp"

@class MDShelf, MDPet, MDLibrary, MDSettings, MDAlbum;
@interface MDPet : NSView {
  @public
    std::unique_ptr<show::Scene> _performance;
}
@property(nonatomic, weak) MDShelf *shelf;
@property(nonatomic) NSInteger number;
@property(nonatomic) BOOL pressed, dragging, preview;
- (void)load:(show::Pick)pick;
- (NSSize)goal;
- (BOOL)tick:(double)elapsed cursor:(NSPoint)cursor;
- (void)cancelGrab;
- (void)performAt:(show::Point)point;
- (void)updatePose;
@end

@interface MDLibrary : NSWindowController<NSTableViewDataSource, NSTableViewDelegate, NSWindowDelegate,
                                          NSSearchFieldDelegate> {
  @public
    show::Pick _choice;
}
@property(nonatomic, weak) MDShelf *shelf;
@property(nonatomic, strong) MDPet *sample;
@property(nonatomic) NSInteger target;
- (instancetype)initWithShelf:(MDShelf *)owner;
- (void)chooseFor:(NSInteger)target;
- (void)refreshPreview;
@end
@interface MDSettings : NSWindowController
@property(nonatomic, weak) MDShelf *shelf;
- (instancetype)initWithShelf:(MDShelf *)owner;
- (void)present;
@end
@interface MDAlbum : NSWindowController
@property(nonatomic, weak) MDShelf *shelf;
- (instancetype)initWithShelf:(MDShelf *)owner;
- (void)showPage:(int)index;
@end
@interface MDShelf : NSObject<NSApplicationDelegate, NSMenuDelegate> {
  @public
    std::unique_ptr<show::Library> _library;
    std::filesystem::path _media;
    show::Desk _desk;
}
@property(nonatomic, strong) NSStatusItem *status;
@property(nonatomic, strong) NSMutableDictionary<NSNumber *, NSPanel *> *panels;
@property(nonatomic, strong) MDLibrary *picker;
@property(nonatomic, strong) MDSettings *settings;
@property(nonatomic, strong) MDAlbum *album;
@property(nonatomic, strong) NSUserDefaults *preferences;
@property(nonatomic) NSInteger focused;
- (void)startWithMedia:(NSString *)path defaults:(NSUserDefaults *)preferences;
- (void)wake;
- (void)powerChanged:(NSNotification *)note;
- (void)layout;
- (void)save;
- (void)drop:(MDPet *)actor;
- (void)apply:(show::Pick)pick to:(NSInteger)number;
- (NSMenu *)menuFor:(NSInteger)number;
- (void)cardsFor:(show::Pick)pick;
- (void)showSettings:(id)sender;
- (void)realign:(id)sender;
@end
