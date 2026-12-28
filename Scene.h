#pragma once
#include "Maze.h"
struct Scene {
    static constexpr int legacyCount=8,count=9;
    inline static constexpr const char* names[]={"Pipes","Pump","Presence","Lost","Bloom","Dread","Steam","Echo","Maze"};
    inline static constexpr std::array<double,count> defaults={.63,.69,.76,.72,.72,.66,.54,.88,1.};
    Space corridor;
    Maze maze;
    double pipe=0,hit=0,steam=0,air=0,pump=0,angle=0,shift=0,near=0,power=0,wait=0;
    double next=3.1,release=8.7;
    void step(double t,double fs,const auto& p,double n) {
        maze.step(t,fs,p,n);
        double clock=std::fmod(t,34.);
        // The motors coast to silence, revealing a slow pressure beat underneath.
        double cut=std::clamp(std::min(clock-16.,25.-clock),0.,1.);
        power=1-.99*cut*cut*(3-2*cut);
        wait=p[5]*std::exp(-std::pow((clock-16.)*.18,2));
        if(t>next) {
            hit=1;angle=std::sin(12.71*t);
            next=t+.54+2.6*(1-p[2])+1.41*(1+n);
        }
        if(t>release) {steam=1; release=t+9.7+4*n;}
        hit-=hit*4.8/fs;
        steam-=steam*1.72/fs;
        air+=(n-air)*1540/fs;
        near=.5+.5*std::sin(.46*t);
        shift=p[3]*std::sin(.31*t+.84*std::sin(t*.19));
        pipe+=tau*(145+4*angle+47*hit)/fs;
        pump+=tau*(47.1+1.6*power+.43*std::sin(.76*t))/fs;
    }
    void voice(auto& v,const auto& p,double t,double n,double& l,double& r,double hz,double fs) {
        maze.voice(v,p,hz,fs,n);
        if(p[8]==1.) return;
        double a=v.phase,b=v.companion;
        double tone=.31*std::sin(a)+.21*std::sin(b+shift)+.12*std::sin(3*a);
        double tension=(.21*wait+.1*p[5])*std::sin(2*b+2.1*std::sin(t*1.9+v.drift));
        double x=v.amp*p[0]*(tone*(.39+.6*power)+tension+
            .18*hit*p[2]*std::sin(5*a+.6*std::sin(b)));
        double pan=v.pan+.4*shift;
        l+=x*(1-pan); r+=x*(1+pan);
    }
    void environment(const auto& p,double fs,double t,double,double n,double m,double& l,double& r,double env) {
        maze.run(p,fs,t,n,m,env);
        double machine=p[1]*power*(.62+.31*std::sin(12.3*t))*
            (.62*std::sin(pump)+.43*std::sin(2*pump)+.16*std::sin(5*pump)+.27*air);
        double knock=p[2]*hit*(.3+.64*near)*(.51*std::sin(pipe)+.21*std::sin(3*pipe)+.68*n*std::pow(hit,18));
        double valve=p[6]*steam*(1-steam)*1.3;
        double under=p[5]*(1-power)*(.23*std::sin(39*tau*t)+.18*std::sin(40.2*tau*t));
        l+=env*(machine+under+knock*(1-angle)+valve*(n+air)*(1-shift));
        r+=env*(machine+under+knock*(1+angle)+valve*(m+air)*(1+shift));
    }
    void space(double& l,double& r,double fs,const auto& p) {
        corridor.run(l,r,fs,p[7]*(1.1+.36*shift),.22+.16*shift,.78+.12*shift);
        l=(1-p[8])*l+p[8]*maze.l; r=(1-p[8])*r+p[8]*maze.r;
    }
};
