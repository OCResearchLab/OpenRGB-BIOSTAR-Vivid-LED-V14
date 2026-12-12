#include "BiostarVividLEDController.h"
#include "BiostarSmoothRGB.h"
#include "BiostarBoardPolicy.h"
#include <cassert>
#include <iostream>
#include <array>
#include <vector>
struct Bus : i2c_smbus_interface
{
    std::array<int,256> regs{};
    std::vector<int> writes;
    bool fail = false;
    int i2c_smbus_read_byte_data(uint8_t a,uint8_t r) override { assert(a==0x58); return regs[r]; }
    int i2c_smbus_read_word_data(uint8_t a,uint8_t r) override { assert(a==0x58); return regs[r]; }
    int i2c_smbus_write_byte_data(uint8_t a,uint8_t r,uint8_t v) override { assert(a==0x58); writes.push_back(r); if(fail)return -1; regs[r]=v; return 0; }
    int i2c_smbus_write_word_data(uint8_t a,uint8_t r,uint16_t v) override { assert(a==0x58); writes.push_back(r); if(fail)return -1; regs[r]=v; return 0; }
};
int main()
{
    using namespace BiostarBoardPolicy;
    assert(VerifiedModel("A620MP-E PRO") && !VerifiedModel("B650MP-E PRO"));
    assert(CandidateModel("B650MP-E PRO") && CandidateModel("B650MXC PRO") &&
           CandidateModel("B650MT-E PRO") && CandidateModel("A620MH AURORA"));
    assert(!CandidateModel("B760MXC PRO") && !CandidateModel("UNKNOWN"));
    assert(AllowedSubsystem("A620MP-E PRO",0x1565,0x370D));
    assert(!AllowedSubsystem("A620MP-E PRO",0x1565,0x1234));
    assert(AllowedSubsystem("B650MP-E PRO",0x1565,0x1234));
    assert(!AllowedSubsystem("B650MP-E PRO",0x1234,0x1234));
    assert(!AllowedSubsystem("UNKNOWN",0x1565,0x370D));
    assert(PlausibleState(0x82,0x89,50) && PlausibleState(0x80,0x85,240));
    assert(!PlausibleState(0xff,0x89,50) && !PlausibleState(0x80,0,50) &&
           !PlausibleState(0x80,0x85,0));
    Bus bus;
    bus.regs[3]=0x14; bus.regs[0x97]=2;
    bus.regs[0xA4]=0x89; bus.regs[0xAA]=0x89;
    bus.regs[0xA6]=65535; bus.regs[0xAC]=65535;
    BiostarVividLEDController a(&bus), b(&bus,true);
    BiostarVividLEDController::State s{};
    assert(a.ReadState(s) && s.green==255 && s.blue==255 && bus.writes.empty());
    assert(b.ReadState(s) && bus.writes.empty());
    assert(a.SetEnabled(true) && bus.regs[0x97]==0x82);
    assert(b.SetEnabled(true) && bus.regs[0x97]==0xC2);
    assert(a.SetEnabled(false) && bus.regs[0x97]==0x42);
    assert(b.SetEnabled(false) && bus.regs[0x97]==2);
    assert(a.SetColor(0,0,255) && bus.regs[0xA6]==0xFF00);
    assert(b.SetColor(1,2,3) && bus.regs[0xAB]==1 && bus.regs[0xAC]==0x0302);
    auto n=bus.writes.size();
    assert(b.SetColor(1,2,3,true) && bus.writes.size()==n);
    assert(b.SetColor(2,2,3,true) && bus.writes.size()==n+1 && bus.writes.back()==0xAB);
    bus.fail=true;
    assert(!b.SetColor(2,3,4,true));
    bus.fail=false;
    n=bus.writes.size();
    assert(b.SetColor(2,2,3,true) && bus.writes.size()==n+2);
    s={2,0x87,10,20,30,127,64};
    assert(a.Apply(s,true,true,true) && bus.regs[0xA4]==0x87 && bus.regs[0xA5]==10 && bus.regs[0xA6]==0x1E14 && bus.regs[0xA8]==127 && bus.regs[0xA9]==64);
    assert(b.Apply(s,true,true,true) && bus.regs[0xAA]==0x87 && bus.regs[0xAB]==10 && bus.regs[0xAC]==0x1E14 && bus.regs[0xAE]==127 && bus.regs[0xAF]==64);
    assert(bus.regs[0x97]==0xC2);
    n=bus.writes.size();
    s.speed=32;
    assert(a.Apply(s,true,true,true) && bus.writes.size()==n+1 && bus.writes.back()==0xA9);
    n=bus.writes.size();
    s.brightness=64;
    assert(a.Apply(s,true,true,true) && bus.writes.size()==n+1 && bus.writes.back()==0xA8);
    n=bus.writes.size();
    assert(a.Apply(s,true,true,true) && bus.writes.size()==n);
    bus.fail=true; s.speed=16;
    assert(!a.Apply(s,true,true,true) && a.LastErrorRegister()==0xA9);
    bus.fail=false;
    assert(a.Apply(s,true,true,true) && bus.regs[0xA9]==16);
    using namespace BiostarSmoothRGB;
    Color p[]={{255,0,0},{0,0,255},{0,255,0}};
    assert(Period(255)==2.0 && Period(1)==60.0);
    Color c=Sample(Rainbow,0,6,p); assert(c.r==255 && c.g==0 && c.b==0);
    c=Sample(Rainbow,1,6,p); assert(c.r==255 && c.g==255 && c.b==0);
    c=Sample(Rainbow,6,6,p); assert(c.r==255 && c.g==0 && c.b==0);
    c=Sample(Breathe,3,6,p); assert(c.r==255);
    c=Sample(Breathe,6,6,p); assert(c.r==0);
    c=Sample(Cycle,2,6,p); assert(c.b==255);
    c=Sample(Transition,3,6,p); assert(c.b==255 && c.r==0);
    std::cout << "PASS: protocol, independent channel masks, cached writes, error recovery, smooth sampling\n";
}
