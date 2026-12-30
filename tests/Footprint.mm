// Run the same scene loads against each version. Distinguish decoded pixels
// from process footprint. No app preferences, display or screen access needed.
#import "../macos/Drawing.hpp"
#include "../core/State.hpp"
#include <mach/mach.h>
#include <iostream>
#include <set>
#include <iomanip>
using namespace show;
static double footprint() {
    task_vm_info_data_t info{};
    mach_msg_type_number_t n = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&info, &n) != KERN_SUCCESS) return -1;
    return double(info.phys_footprint) / 1048576.;
}
int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc < 3) return 2;
        size_t decodes = 0;
        std::vector<std::weak_ptr<void>> weak;
        Library library(argv[1], [&](const uint8_t *p, size_t n) {
            ++decodes;
            auto im = cocoa::decode(p, n);
            weak.emplace_back(im);
            return im;
        });
        std::vector<std::unique_ptr<Scene>> live;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "scene,decodes,textures,bitmap_MiB,mask_KiB,process_MiB\n";
        auto sample = [&](std::string name) {
            std::set<const void *> images, masks;
            size_t area = 0, mask = 0;
            for (auto &s : live)
                for (auto &d : s->layers()) {
                    if (auto image = (CGImageRef)s->pixels(d.sprite); image && images.insert(image).second)
                        area += CGImageGetBytesPerRow(image) * CGImageGetHeight(image);
                    if (masks.insert(d.sprite.image.get()).second) mask += d.sprite.image->coverage.size();
                }
            std::cout << name << "," << decodes << "," << images.size() << "," << area / 1048576. << ","
                      << mask / 1024. << "," << footprint() << "\n";
        };
        sample("start");
        auto clear = [&]() {
            live.clear();
            for (auto &w : weak)
                if (!w.expired()) return false;
            weak.clear();
            sample("clear");
            return true;
        };
        auto open = [&](Pick choice) {
            @autoreleasepool {
                auto scene = std::make_unique<Scene>(library, choice);
                auto c = cocoa::canvas(int(scene->aspect() * 380.), 380);
                cocoa::paint(c.get(), *scene, CGRectMake(0, 0, int(scene->aspect() * 380.), 380));
                live.push_back(std::move(scene));
            }
            sample(choice.card().key);
        };
        if (argc == 3 && std::string(argv[2]) == "--all") {
            for (const auto &choice : album()) {
                auto before = decodes;
                open(choice);
                auto first = decodes;
                open(choice);
                open(choice);
                if (first == before || decodes != first) {
                    std::cerr << "Expected one shared set of layers for " << choice.card().key << "\n";
                    return 5;
                }
                if (!clear()) return 4;
            }
            std::cerr << "Layer sharing and release verified for " << album().size() << " scenes.\n";
            return 0;
        }
        for (int i = 2; i < argc; ++i) {
            std::string key = argv[i];
            if (key == "clear") {
                if (!clear()) return 4;
                continue;
            }
            auto it =
                std::find_if(album().begin(), album().end(), [&](auto p) { return p.card().key == key; });
            if (it == album().end()) return 3;
            auto choice = *it;
            if (key == "pink") choice.members = 1;
            open(choice);
        }
    }
    return 0;
}
