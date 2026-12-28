#include "Engine.h"
#include <cassert>
void testBuilding() {
    constexpr double fs=48000;
    Maze maze;
    maze.prepare(fs);
    auto p=Scene::defaults;
    p[3]=1;
    auto visit=[&](double t) {
        maze.step(t,fs,p,.24);
        return std::array{maze.landmark,maze.space};
    };
    auto first=visit(2.14);
    auto again=visit(13.94);
    assert(first[0]>.8 && std::abs(first[0]-again[0])<1e-10);
    assert(std::abs(first[1]-again[1])>.4);
    visit(17);
    assert(maze.power==0 && maze.coast==1);
    visit(22);
    assert(maze.power==0 && maze.coast==0);
    visit(27.5);
    assert(maze.power==1 && maze.coast==1 && maze.stop>27.5);
    p[3]=0;
    visit(30);
    assert(maze.space==0 && maze.position==0);
    for(double sec:{.024,.097,.153}) {
        Room room;
        room.prepare(fs,sec);
        for(int i=0;i<int(fs*sec+.5);++i) assert(room.tick(i==0,1.,.72)==0);
        assert(room.tick(0.,1.,.72)==1);
    }
}
int main() {
    testBuilding();
    for(double fs : {44100.,48000.,96000.}) {
        Engine e;
        e.prepare(fs);
        for(int i=0;i<500;i++) assert(e.tick()[0]==0);
        for(int i=0;i<32;i++) e.on(30+i,1);
        e.target.fill(1);
        for(int i=0;i<fs;i++) {
            if(i%3000==0) {
                e.target[0]=(i/3000%9)/8.;
                e.target[8]=(i/3000)%2;
                e.bend=4*e.target[0]-2;
            }
            for(float x:e.tick()) assert(std::isfinite(x) && std::abs(x)<.89);
        }
        e.target[8]=1;
        e.off();
        e.target[4]=0;
        for(int i=0;i<fs*8;i++) e.tick();
        for(float x:e.tick()) assert(std::abs(x)<.0001);
    }
}
