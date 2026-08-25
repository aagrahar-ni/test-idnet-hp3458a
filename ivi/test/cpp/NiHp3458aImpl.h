//==============================================================================
//:NoHelp
//:>  Title     : NiHp3458aImpl.h
//:>  Copyright : National Instruments 2001.  All Rights Reserved.
//:>  Purpose   : Defines the following classes:
//
//:>                  * CNiHp3458aImpl;
//==============================================================================
#pragma once

//==============================================================================
//:>  Includes
//==============================================================================
#include "ivisupport/DmmFlatClass.h"

//==============================================================================
//:>  Namespace
//==============================================================================
namespace Ivi {
namespace Hp3458a {
//==============================================================================
//:>  CFns
//==============================================================================
struct CFns {
    ViStatus (_VI_FUNC *RecallState) (
		ViSession,
		ViConstString);
ViStatus (_VI_FUNC *SaveState) (
		ViSession,
		ViConstString);
ViStatus (_VI_FUNC *DeleteState) (
		ViSession,
		ViConstString);
ViStatus (_VI_FUNC *DeleteStateMemory) (
		ViSession);
ViStatus (_VI_FUNC *FetchStats) (
		ViSession,
		ViReal64*,
		ViReal64*,
		ViReal64*,
		ViReal64*,
		ViReal64*);
ViStatus (_VI_FUNC *FetchPassFail) (
		ViSession,
		ViReal64*);
ViStatus (_VI_FUNC *ConfigureSubSamplingTrigger) (
		ViSession,
		ViInt32,
		ViInt32,
		ViReal64);

}; // struct CFns

//==============================================================================
//:>  CImpl
//==============================================================================
class CImpl : public Ivi::Dmm::CImpl {
public:
    //Destructor
    virtual ~CImpl(void) {};
    
    inline void RecallState (
        ViConstString StateName)
    {
        CheckStatus (m_hp3458aFns.RecallState (Session(), StateName));
    }
inline void SaveState (
        ViConstString StateName)
    {
        CheckStatus (m_hp3458aFns.SaveState (Session(), StateName));
    }
inline void DeleteState (
        ViConstString StateName)
    {
        CheckStatus (m_hp3458aFns.DeleteState (Session(), StateName));
    }
inline void DeleteStateMemory (
)
    {
        CheckStatus (m_hp3458aFns.DeleteStateMemory (Session()));
    }
inline void FetchStats (
        ViReal64* SmallestReading,
        ViReal64* LargestReading,
        ViReal64* Average,
        ViReal64* StandardDeviation,
        ViReal64* NumberofReadings)
    {
        CheckStatus (m_hp3458aFns.FetchStats (Session(), SmallestReading, LargestReading, Average, StandardDeviation, NumberofReadings));
    }
inline void FetchPassFail (
        ViReal64* NumberofReadings)
    {
        CheckStatus (m_hp3458aFns.FetchPassFail (Session(), NumberofReadings));
    }
inline void ConfigureSubSamplingTrigger (
        ViInt32 SyncSource,
        ViInt32 SweepCount,
        ViReal64 SweepIntervalsec)
    {
        CheckStatus (m_hp3458aFns.ConfigureSubSamplingTrigger (Session(), SyncSource, SweepCount, SweepIntervalsec));
    }

    
protected:
    //Constructor
    CImpl (const Ivi::CFns& inherent_fns, const Ivi::Dmm::CFns& dmm_fns, const CFns& hp3458a_fns) :
         Ivi::Dmm::CImpl(inherent_fns, dmm_fns),
      m_hp3458aFns(hp3458a_fns)
    {
    }

private:
    //Data
    const CFns& m_hp3458aFns;
}; //CImpl

}; //namespace Hp3458a

}; //namespace Ivi

//==============================================================================
//:>  Namespace
//==============================================================================
namespace NI {

//==============================================================================
//:>  CNiHp3458aImpl
//==============================================================================
class CNiHp3458aImpl : public Ivi::Hp3458a::CImpl {
public:
    //-------------------------------------------------------------------------
    //:> Constructors
    //-------------------------------------------------------------------------
    CNiHp3458aImpl (void) :
        Ivi::Hp3458a::CImpl(inherentFns, classFns, specificFns){}

private:
    //-------------------------------------------------------------------------
    //:>  Data
    //-------------------------------------------------------------------------
    static const Ivi::CFns inherentFns;
    static const Ivi::Dmm::CFns classFns;
        static const Ivi::Hp3458a::CFns specificFns;
};

}; // namespace NI
