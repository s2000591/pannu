#pragma once
#include "Space.h"
#include <vector>

// Contractive complex poles. Normalise the noise drive by the pole radius
// so changing the decay changes the colour without a large loudness jump.
struct Mode {
    double x=0,y=0;
    double run(double force,double hz,double fs,double loss) {
        const double a=tau*std::min(.455,hz/fs);
        const double k=std::min(.5,loss/fs);
        const double c=(1-k)*std::cos(a), s=(1-k)*std::sin(a);
        const double old=x;
        x=c*x-s*y+std::sqrt(6*k)*force*std::clamp(5.-11*hz/fs,0.,1.);
        y=c*y+s*old;
        return x;
    }
};
struct Pipe {
    Mode air,column,bend;
    double run(double hz,double fs,double force,double bloom,double pressure) {
        // A stopped column favours odd modes. Pressure stirs the upper ones.
        return .39*air.run(force,hz,fs,3.8-3.1*bloom)
              +(.08+.09*pressure)*column.run(force,hz*(3.014+.022*pressure),fs,11-7*bloom)
              +.053*bend.run(force,hz*(5.08-.07*pressure),fs,28-13*bloom);
    }
};

// Crossfade fixed reflections. Moving a single read head would make the
// listener hear a conspicuous pitch sweep whenever the corridor changes.
struct Room {
    std::vector<float> memory;
    size_t cursor=0;
    double wall=0;
    void prepare(double fs,double delay) {
        memory.assign(std::max(1,int(fs*delay+.5)),0);
        cursor=0;
        wall=0;
    }
    double tick(double input,double k,double feedback) {
        wall+=k*(memory[cursor]-wall);
        memory[cursor]=float(input+feedback*wall);
        if(++cursor==memory.size()) cursor=0;
        return wall;
    }
};
struct Maze {
    Room door,hall,stairs;
    Mode valve,caseRing,grind,low;
    double l=0,r=0,space=0,pressure=0,spin=0,bearing=0,rotor=0;
    double steam=0,hiss=0,opening=0,power=1,coast=1;
    double stop=16.5,restart=24.2,landmark=0,position=0;
    void prepare(double fs) {
        door.prepare(fs,.024); hall.prepare(fs,.153); stairs.prepare(fs,.097);
    }
    void step(double t,double fs,const auto& p,double n) {
        l=r=0;
        if(t>restart+3) {
            stop=t+16+6*n;
            restart=stop+7+2*std::sin(.46*t);
        }
        auto ease=[](double a) {
            a=std::clamp(a,0.,1.);
            return a*a*(3-2*a);
        };
        power=1.-ease((t-stop+1.9)/1.9)*ease((restart+2.6-t)/2.6);
        coast=1.-ease((t-stop-1.6)/2.3)*ease((restart+1.-t)/1.4);
        position=p[3]*std::sin(.127*t+.51*std::sin(.31*t)-.85);
        space=p[3]*(.5+.5*std::sin(.276*t-1.74+.68*std::sin(.17*t)));
        pressure=.16+.55*power+.14*std::sin(.86*t)+.12*std::sin(.29*t);
        spin+=tau*(46.8+.32*std::sin(.55*t))*(.48+.52*power)/fs;
        rotor+=tau*(2.32+.28*std::sin(.37*t))*(.48+.52*power)/fs;
        bearing+=tau*(2.32+.28*std::sin(.37*t))*(.65+.35*coast)/fs;
        hiss+=std::min(1.,5200/fs)*(n-hiss);
        steam+=std::min(1.,1200/fs)*(n-steam);
        // Same double tap and whistle every visit, independent of pump speed.
        const double u=std::fmod(t,11.8);
        auto puff=[](double x,double scale) {
            x=std::max(0.,x*scale);
            return x*std::exp(1-x);
        };
        landmark=puff(u-2.1,31)+.65*puff(u-2.43,27);
        opening=puff(u-2.53,2.1);
    }
    void voice(auto& v,const auto& p,double hz,double fs,double n) {
        const double flutter=.69+.23*std::sin(spin*.003+6*v.pan)+.08*std::sin(rotor*.45);
        const double drive=n*(.36+pressure*.59+p[6]*opening*.34+p[2]*landmark*.76);
        double x=p[0]*v.amp*flutter*v.pipe.run(hz,fs,drive,p[4],pressure);
        const double pan=v.pan+.31*position;
        l+=x*(1-pan); r+=x*(1+pan);
    }
    void run(const auto& p,double fs,double t,double n,double m,double env) {
        double motor=p[1]*power*(.84+.16*std::sin(rotor))*
            (.34*std::sin(spin)+.095*std::sin(2*spin)+.18*low.run(n,83,fs,39));
        // A rubbing race outlives the audible motor. Sometimes the same rasp
        // merely gets louder as the stairwell comes into acoustic view.
        double rub=.5+.5*std::sin(bearing+.23*std::sin(bearing*2));
        double wear=p[5]*coast*(.16+.42*space+.38*(.5+.5*std::sin(t*.47+.6)));
        double scrape=wear*(.19+rub*rub*rub)*(.48*(hiss-steam)+.16*grind.run(m,372+36*rub,fs,180));
        double mark=p[2]*.23*caseRing.run(n*landmark,173,fs,6);
        double whistle=p[6]*(.092*valve.run(m*opening,699,fs,8)+.39*opening*hiss);
        double breath=p[6]*(.13+.34*pressure)*steam;
        double pan=.47-.84*space;
        l+=env*((motor+scrape)*(1+.47*position)+(mark+whistle)*(1-pan)+breath);
        r+=env*((motor+scrape)*(1-.47*position)+(mark+whistle)*(1+pan)+breath);
        double send=.5*(l+r);
        const double k=std::min(1.,9900/fs);
        const double a=door.tick(send,k,.47), b=hall.tick(send,.64*k,.72);
        const double c=stairs.tick(.6*b+.4*a,.45*k,.61);
        const double fade=1-.27*space*p[7];
        l=fade*l+p[7]*(.49*(1-space)*a+.92*space*b+.34*c);
        r=fade*r+p[7]*(.28*(1-space)*a+.52*space*b+.72*c);
    }
};
