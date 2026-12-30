// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Layer812
#include <cassert>
#include <cmath>
#include <iostream>
#include "GameControls.hpp"
using namespace beg;
static bool near(float a,float b) {return fabsf(a-b)<.0001f;}
int main() {
    TouchGesture t;
    float impact=0;
    const auto none=TouchTarget::NONE, drag=TouchTarget::AIM_DRAG;
    const auto hit=TouchTarget::IMPACT, replay=TouchTarget::REPLAY;
    // Circular glass, impact hitbox and capture: no tap can fire.
    assert(hitTest(0,0,false)==none);
    assert(hitTest(233,402,false)==hit);
    assert(hitTest(233,200,false)==drag);
    assert(t.update(true,0,0,false,impact)==none);
    assert(t.update(true,233,200,false,impact)==none);
    t.update(false,0,0,false,impact);
    assert(t.update(true,140,200,false,impact)==none);
    assert(t.update(true,141,200,false,impact)==none);
    assert(t.update(true,142,200,false,impact)==drag);
    assert(near(t.aimDragDeltaPx,2));
    assert(t.update(true,233,402,false,impact)==drag); // capture stays AIM
    assert(near(impact,0));
    assert(t.update(false,0,0,false,impact)==none);
    assert(t.update(true,233,402,false,impact)==hit && t.isEditingImpact());
    assert(t.update(true,400,200,false,impact)==hit && near(impact,1));
    assert(t.update(true,20,200,false,impact)==hit && near(impact,-1));
    assert(t.update(true,233,402,false,impact)==hit && near(impact,0));
    t.update(false,0,0,false,impact);
    assert(!t.isEditingImpact());
    // Held menu/shot/result touches must not recapture on the next screen.
    t.cancelUntilRelease(true);
    assert(t.update(true,260,402,false,impact)==none && near(impact,0));
    t.update(false,0,0,false,impact);
    assert(t.update(true,260,402,false,impact)==hit);
    const float saved=impact;
    assert(t.update(true,180,402,false,impact,false)==none);
    assert(!t.isEditingImpact() && near(impact,saved));
    assert(t.update(true,180,402,false,impact,true)==none);
    assert(t.update(true,233,233,true,impact)==none);
    t.update(false,0,0,true,impact);
    assert(t.update(true,233,233,true,impact)==replay);
    t.cancelUntilRelease(true);
    assert(t.update(true,233,402,false,impact)==none);
    t.update(false,0,0,false,impact);
    assert(t.update(true,233,402,false,impact)==hit);
    // Signed swipe sensitivity and heading/shot parity; AUTO/CUP unchanged.
    assert(near(aimDegreesForDrag(10,1),-1.2f));
    assert(near(aimDegreesForDrag(10,5),-2.5f));
    assert(near(aimDegreesForDrag(10,10),-4.f));
    Game g; g.setHole(0);
    g.steerAimDelta(aimDegreesForDrag(20,5));
    assert(g.aimX<0);
    g.steerAimDelta(1000); assert(near(g.aimOffset,1.308996939f));
    g.steerAimDelta(-1000); assert(near(g.aimOffset,-1.308996939f));
    g.setAutoAimToCup(false); g.steerAimDelta(12.5f);
    const float ax=g.aimX, az=g.aimZ;
    g.x=2; g.z=4; g.updateAim();
    assert(near(g.aimX,ax)&&near(g.aimZ,az));
    g.hitSide=0; assert(g.shoot());
    const float speed=length2(g.vx,g.vz);
    assert(near(g.vx/speed,ax)&&near(g.vz/speed,az));
    const float offset=g.aimOffset; g.steerAimDelta(90);
    assert(near(g.aimOffset,offset));
    std::cout<<"PASS swipe capture / impact / release guards / aim sensitivity / shot parity\n";
}
