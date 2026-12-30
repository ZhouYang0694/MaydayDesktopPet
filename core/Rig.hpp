#pragma once
#include "Face.hpp"
#include "motion/Effects.hpp"

namespace show {
struct Rig {
    Art art;
    Model model = Model::Other;
    std::vector<Face> faces;
#ifdef MAYDAY_STUDIO
    explicit Rig(Model style) : model(style) {}
    void build(Raster &r) {
        art.w = r.w;
        art.h = r.h;
        faces.reserve(5);

        if (model == M::Ball)
            makeBall(r);
        else if (orb(model))
            makeOrb(r);
        else if (model == M::Bun)
            makeBun(r);
        else if (stayReal(model))
            makeMojo(r);
        else if (model == M::H04)
            makeStory(r);
        else if (model == M::E07)
            makePhoto(r);
        else
            throw std::runtime_error("Missing drawing recipe");
    }
    void makeBall(Raster &r);
    void makeOrb(Raster &r);
    void makeBun(Raster &r);
    void makeMojo(Raster &r);
    void makeStory(Raster &r);
    void makePhoto(Raster &r);
#endif
    void perform(const Acting &m, Player put) const {
        if (model == M::Ball)
            ball(m, put);
        else if (orb(model))
            playOrb(m, put);
        else if (model == M::Bun)
            bun(m, put);
        else if (stayReal(model))
            mojo(m, put);
        else if (model == M::H04)
            story(m, put);
        else if (model == M::E07)
            photo(m, put);
    }
    void ball(const Acting &m, Player put) const;
    void playOrb(const Acting &m, Player put) const;
    void bun(const Acting &m, Player put) const;
    void mojo(const Acting &m, Player put) const;
    void story(const Acting &m, Player put) const;
    void photo(const Acting &m, Player put) const;
};
} // namespace show
#include "motion/Harvest.hpp"
#include "motion/Orbs.hpp"
#include "motion/Carrot.hpp"
#include "motion/Memories.hpp"
#include "motion/Figures.hpp"
