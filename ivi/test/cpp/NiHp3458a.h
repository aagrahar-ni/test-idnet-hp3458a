//==============================================================================
//
//:>  Title     : NiHp3458a.h
//:>  Copyright : National Instruments 2001.  All Rights Reserved.
//:>  Purpose   : Defines the following classes:
//  
//:>                  * CNiHp3458a
//
//==============================================================================
#pragma once
#pragma comment(lib, "hp3458a.lib")

//==============================================================================
//:>  Includes
//==============================================================================
#include <hp3458a.h>
#include "NiIviDriver.h"
#include "NiHp3458aImpl.h"

//==============================================================================
//:>  Macros
//==============================================================================
#define GET_PUT_PROPERTY(type, name, id)\
__declspec(property(put=Set##name,get=Get##name)) type name;\
void Set##name (const type& value) { impl.Set("",HP3458A_ATTR_##id,value); }\
type Get##name (void) const {\
    type value;\
    impl.Get("",HP3458A_ATTR_##id,value); \
    return value;\
}
#define GET_PROPERTY(type, name, id)\
__declspec(property(get=Get##name)) type name;\
type Get##name (void) const {\
    type value;\
    impl.Get("",HP3458A_ATTR_##id,value); \
    return value;\
}

//==============================================================================
//:>  Namespace
//==============================================================================
namespace NI {

//==============================================================================
//:>  Type Definitions
//==============================================================================
typedef CNiIviSubObject<CNiHp3458aImpl> CNiHp3458aSubObject;

//=============================================================================
//:>  CNiHp3458aAdvancedMath
//=============================================================================
////@CNiHp3458aAdvancedMath
class CNiHp3458aAdvancedMath: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aAdvancedMath (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aAdvancedMathScale
    GET_PUT_PROPERTY(double, Scale, MATH_REG_SCALE);

    //@CNiHp3458aAdvancedMathDbmReference
    GET_PUT_PROPERTY(double, DbmReference, MATH_REG_DBM_REF);

    //@CNiHp3458aAdvancedMathDbReference
    GET_PUT_PROPERTY(double, DbReference, MATH_REG_DB_REF);

    //@CNiHp3458aAdvancedMathPercent
    GET_PUT_PROPERTY(double, Percent, MATH_REG_PERCENT);

    //@CNiHp3458aAdvancedMathOffset
    GET_PUT_PROPERTY(double, Offset, MATH_REG_OFFSET);

    //@CNiHp3458aAdvancedMathMinimum
    GET_PUT_PROPERTY(double, Minimum, MATH_REG_MIN);

    //@CNiHp3458aAdvancedMathMaximum
    GET_PUT_PROPERTY(double, Maximum, MATH_REG_MAX);

    //@CNiHp3458aAdvancedMathDegree
    GET_PUT_PROPERTY(double, Degree, MATH_REG_DEGREE);

    //@CNiHp3458aAdvancedMathRealTimeMathA
    GET_PUT_PROPERTY(long, RealTimeMathA, REAL_TIME_MATH_A);

    //@CNiHp3458aAdvancedMathRealTimeMathB
    GET_PUT_PROPERTY(long, RealTimeMathB, REAL_TIME_MATH_B);

    //@CNiHp3458aAdvancedMathPostProcessMathA
    GET_PUT_PROPERTY(long, PostProcessMathA, POST_PROCESS_MATH_A);

    //@CNiHp3458aAdvancedMathPostProcessMathB
    GET_PUT_PROPERTY(long, PostProcessMathB, POST_PROCESS_MATH_B);


};
//=============================================================================
//:>  CNiHp3458aTriggerLevel
//=============================================================================
////@CNiHp3458aTriggerLevel
class CNiHp3458aTriggerLevel: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aTriggerLevel (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerLevelTriggerVoltage
    GET_PUT_PROPERTY(double, TriggerVoltage, LEVEL_TRIGGER_VOLTAGE);

    //@CNiHp3458aTriggerLevelTriggerSlope
    GET_PUT_PROPERTY(long, TriggerSlope, LEVEL_TRIGGER_SLOPE);

    //@CNiHp3458aTriggerLevelTriggerCoupling
    GET_PUT_PROPERTY(long, TriggerCoupling, LEVEL_TRIGGER_COUPLING);

    //@CNiHp3458aTriggerLevelFilterEnable
    GET_PUT_PROPERTY(bool, FilterEnable, LEVEL_FILTER_ENABLE);


};
//=============================================================================
//:>  CNiHp3458aTriggerExternal
//=============================================================================
////@CNiHp3458aTriggerExternal
class CNiHp3458aTriggerExternal: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aTriggerExternal (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerExternalOutputPolarity
    GET_PUT_PROPERTY(long, OutputPolarity, EXTERNAL_OUT_POLARITY);

    //@CNiHp3458aTriggerExternalOutputEvent
    GET_PUT_PROPERTY(long, OutputEvent, EXTERNAL_OUT_EVENT);

    //@CNiHp3458aTriggerExternalBufferEnable
    GET_PUT_PROPERTY(bool, BufferEnable, TRIGGER_BUFFER_ENABLE);


};
//=============================================================================
//:>  CNiHp3458aTriggerSubSampling
//=============================================================================
////@CNiHp3458aTriggerSubSampling
class CNiHp3458aTriggerSubSampling: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aTriggerSubSampling (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerSubSamplingSyncSource
    GET_PUT_PROPERTY(long, SyncSource, SYNC_SOURCE);

    //@CNiHp3458aTriggerSubSamplingSyncMode
    GET_PUT_PROPERTY(long, SyncMode, SYNC_MODE);

    //@CNiHp3458aTriggerSubSamplingSweepInterval
    GET_PUT_PROPERTY(double, SweepInterval, SWEEP_INTERVAL);

    //@CNiHp3458aTriggerSubSamplingSweepCount
    GET_PUT_PROPERTY(long, SweepCount, SWEEP_COUNT);


    //-------------------------------------------------------------------------
    //:> Methods
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerSubSamplingConfigureSubSamplingTrigger
    inline void ConfigureSubSamplingTrigger(
        //@CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSyncSource
        long SyncSource,
        //@CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSweepCount
        long SweepCount,
        //@CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSweepIntervalsec
        double SweepIntervalsec);

};
//=============================================================================
//:>  CNiHp3458aDc
//=============================================================================
////@CNiHp3458aDc
class CNiHp3458aDc: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aDc (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aDcFixedInputZEnable
    GET_PUT_PROPERTY(bool, FixedInputZEnable, FIXED_INPUT_Z_ENABLE);


};
//=============================================================================
//:>  CNiHp3458aResistance
//=============================================================================
////@CNiHp3458aResistance
class CNiHp3458aResistance: CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aResistance (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aResistanceOffsetCompOhmsEnable
    GET_PUT_PROPERTY(bool, OffsetCompOhmsEnable, OFFSET_COMP_OHMS_ENABLE);


};


//==============================================================================
//:>  CNiHp3458aAc
//==============================================================================
//@CNiHp3458aAc
class CNiHp3458aAc : CNiHp3458aSubObject {
public:
    //---------------------------------------------------------------------
    //:> Constructor
    //---------------------------------------------------------------------
    //:Ignore
    CNiHp3458aAc (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
	//@CNiHp3458aAcFrequencyMax
    GET_PUT_PROPERTY(double, FrequencyMax, AC_MAX_FREQ);
	
	//@CNiHp3458aAcFrequencyMin
    GET_PUT_PROPERTY(double, FrequencyMin, AC_MIN_FREQ);
	

    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
    //@CNiHp3458aAcConfigureBandwidth
    inline void ConfigureBandwidth (
		//@CNiHp3458aAcConfigureBandwidth1
        double min, 
        //@CNiHp3458aAcConfigureBandwidth2
        double max);
    
};

//==============================================================================
//:>  CNiHp3458aAdvanced
//==============================================================================
//@CNiHp3458aAdvanced
class CNiHp3458aAdvanced : CNiHp3458aSubObject{
public:
    //---------------------------------------------------------------------
    //:> Constructor
    //---------------------------------------------------------------------
    //:Ignore
    CNiHp3458aAdvanced (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl), Math(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
	//@CNiHp3458aAdvancedApertureTime
    GET_PUT_PROPERTY(double, ApertureTime, APERTURE_TIME);
	    
	//@CNiHp3458aAdvancedApertureTimeUnit
    GET_PROPERTY(long, ApertureTimeUnit, APERTURE_TIME_UNITS);
	    
	//@CNiHp3458aAdvancedAutoZero
    GET_PUT_PROPERTY(long, AutoZero, AUTO_ZERO);
	    
	//@CNiHp3458aAdvancedPowerlineFrequency
    GET_PUT_PROPERTY(double, PowerlineFrequency, POWERLINE_FREQ);
	    
	//@CNiHp3458aAdvancedActualRange
    GET_PROPERTY(double, ActualRange, AUTO_RANGE_VALUE);
	
    //@CNiHp3458aAdvancedDisplayEnable
    GET_PUT_PROPERTY(bool, DisplayEnable, DISPLAY_ENABLE);

    //@CNiHp3458aAdvancedBeepMode
    GET_PUT_PROPERTY(long, BeepMode, BEEP_MODE);

    //@CNiHp3458aAdvancedRatioEnable
    GET_PUT_PROPERTY(bool, RatioEnable, RATIO_ENABLE);


    
    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
    //@CNiHp3458aAdvancedRecallState
    inline void RecallState(
        //@CNiHp3458aAdvancedRecallStateStateName
        const CString& StateName);
    //@CNiHp3458aAdvancedSaveState
    inline void SaveState(
        //@CNiHp3458aAdvancedSaveStateStateName
        const CString& StateName);
    //@CNiHp3458aAdvancedDeleteState
    inline void DeleteState(
        //@CNiHp3458aAdvancedDeleteStateStateName
        const CString& StateName);
    //@CNiHp3458aAdvancedDeleteStateMemory
    inline void DeleteStateMemory(
);


    //-------------------------------------------------------------------------
    //:> Subobjects
    //-------------------------------------------------------------------------
    //@CNiHp3458aAdvancedMath
    CNiHp3458aAdvancedMath Math;

};

//==============================================================================
//:>  CNiHp3458aFrequency
//==============================================================================
//@CNiHp3458aFrequency
class CNiHp3458aFrequency : CNiHp3458aSubObject{
public:
    //---------------------------------------------------------------------
    //:> Constructor
    //---------------------------------------------------------------------
    //:Ignore
    CNiHp3458aFrequency (CNiHp3458aImpl& impl) : CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aFrequencyVoltageRange
    GET_PUT_PROPERTY(double, VoltageRange, FREQ_VOLTAGE_RANGE);
    
    //@CNiHp3458aFrequencySource
    GET_PUT_PROPERTY(long, Source, FREQ_SOURCE);

};




//==============================================================================
//:>  CNiHp3458aMeasurement
//==============================================================================
//@CNiHp3458aMeasurement
class CNiHp3458aMeasurement : CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aMeasurement(CNiHp3458aImpl& impl): CNiHp3458aSubObject(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
    //@CNiHp3458aMeasurementRead
    inline double Read (
        //@CNiHp3458aMeasurementRead1
        long int maxTime);
	
    //@CNiHp3458aMeasurementFetch
    inline double Fetch (
	    //@CNiHp3458aMeasurementFetch1
		long int maxTime);
    
    //@CNiHp3458aMeasurementAbort
    inline void Abort (void);
	
	//@CNiHp3458aMeasurementInitiate
    inline void Initiate (void);
	
	//@CNiHp3458aMeasurementIsOverRange
    inline bool IsOverRange (
	//@CNiHp3458aMeasurementIsOverRange1
        double measurementValue);
	
	//@CNiHp3458aMeasurementReadMultiPoint
    inline CNiReal64Vector ReadMultiPoint (
	    //@CNiHp3458aMeasurementReadMultiPoint1
        long int maxTime);
	
	//@CNiHp3458aMeasurementFetchMultiPoint
    inline CNiReal64Vector FetchMultiPoint (
		//@CNiHp3458aMeasurementFetchMultiPoint1
		long int maxTime);
	
	
    //@CNiHp3458aMeasurementFetchStats
    inline void FetchStats(
        //@CNiHp3458aMeasurementFetchStatsSmallestReading
        double* SmallestReading,
        //@CNiHp3458aMeasurementFetchStatsLargestReading
        double* LargestReading,
        //@CNiHp3458aMeasurementFetchStatsAverage
        double* Average,
        //@CNiHp3458aMeasurementFetchStatsStandardDeviation
        double* StandardDeviation,
        //@CNiHp3458aMeasurementFetchStatsNumberofReadings
        double* NumberofReadings);
    //@CNiHp3458aMeasurementFetchPassFail
    inline void FetchPassFail(
        //@CNiHp3458aMeasurementFetchPassFailNumberofReadings
        double* NumberofReadings);

};


//==============================================================================
//:>  CNiHp3458aTriggerMultiPoint
//==============================================================================
//@CNiHp3458aTriggerMultiPoint
class CNiHp3458aTriggerMultiPoint : CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aTriggerMultiPoint(CNiHp3458aImpl& impl): CNiHp3458aSubObject(impl){}
    //:End Ignore
    
    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerMultiPointMeasurementCompleteDestination
    GET_PUT_PROPERTY (long, MeasurementCompleteDestination, MEAS_COMPLETE_DEST);
	    
    //@CNiHp3458aTriggerMultiPointCount
    GET_PUT_PROPERTY (long, Count, TRIGGER_COUNT);
	    
    //@CNiHp3458aTriggerMultiPointSampleCount
    GET_PUT_PROPERTY (long, SampleCount, SAMPLE_COUNT);
	    
    //@CNiHp3458aTriggerMultiPointSampleInterval
    GET_PUT_PROPERTY (double, SampleInterval, SAMPLE_INTERVAL);
	    
    //@CNiHp3458aTriggerMultiPointSampleTrigger
    GET_PUT_PROPERTY (long, SampleTrigger, SAMPLE_TRIGGER);
	

    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerMultiPointConfigure
    inline void Configure (
	    //@CNiHp3458aTriggerMultiPointConfigure1
        long int count,
        //@CNiHp3458aTriggerMultiPointConfigure2
        long int sampleCount,
        //@CNiHp3458aTriggerMultiPointConfigure3
        long sampleTrigger, 
        //@CNiHp3458aTriggerMultiPointConfigure4
        double sampleInterval);
	
};

//==============================================================================
//:>  CNiHp3458aTrigger
//==============================================================================
//@CNiHp3458aTrigger
class CNiHp3458aTrigger : CNiHp3458aSubObject {
public:
    //-------------------------------------------------------------------------
    //:> Constructor
    //-------------------------------------------------------------------------
    //:Ignore
    CNiHp3458aTrigger::CNiHp3458aTrigger(CNiHp3458aImpl& impl) :
        CNiHp3458aSubObject(impl), MultiPoint(impl), Level(impl), External(impl), SubSampling(impl){}
    //:End Ignore

    //-------------------------------------------------------------------------
    //:> Properties
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerSlope
    GET_PUT_PROPERTY (long, Slope, TRIGGER_SLOPE);
	    
    //@CNiHp3458aTriggerSource
    GET_PUT_PROPERTY (long, Source, TRIGGER_SOURCE);
	    
    //@CNiHp3458aTriggerDelay
    GET_PUT_PROPERTY (double, Delay, TRIGGER_DELAY);

	
    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerConfigure
	inline void Configure (
	    //@CNiHp3458aTriggerConfigure1
        long source,
        //@CNiHp3458aTriggerConfigure2
        double delay);
	

    //-------------------------------------------------------------------------
    //:> Subobjects
    //-------------------------------------------------------------------------
    //@CNiHp3458aTriggerMultiPoint
    CNiHp3458aTriggerMultiPoint MultiPoint;
    //@CNiHp3458aTriggerLevel
    CNiHp3458aTriggerLevel Level;
    //@CNiHp3458aTriggerExternal
    CNiHp3458aTriggerExternal External;
    //@CNiHp3458aTriggerSubSampling
    CNiHp3458aTriggerSubSampling SubSampling;

};

//==============================================================================
//:>  CNiHp3458a
//==============================================================================
//@CNiHp3458a
class CNiHp3458a : public CNiIviDriver {
public:
    //--------------------------------------------------------------------------
    //:> Static Constants
    //--------------------------------------------------------------------------
    static const long VoltsDcFunction;
    static const long VoltsAcFunction;
    static const long CurrentDcFunction;
    static const long CurrentAcFunction;
    static const long Resistance2WireFunction;
    static const long Resistance4WireFunction;
    static const long VoltsAcPlusDcFunction;
    static const long CurrentAcPlusDcFunction;
    static const long FrequencyFunction;
    static const long PeriodFunction;
    static const long PowerLineCycles;
    static const long OffAutoZero;
    static const long OnAutoZero;
    static const long OnceAutoZero;
    static const long NoneDest;
    static const long ExternalDest;
    static const long ImmediateSampleTrigger;
    static const long ExternalSampleTrigger;
    static const long IntervalSampleTrigger;
    static const long ImmediateTrigger;
    static const long ExternalTrigger;
    static const long Positive;
    static const long Negative;
    static const long InfiniteMaxTime;
    static const long ImmediateMaxTime;
    static const double OffAutoRange;
    static const double OnAutoRange;
    static const long AcVoltsRndm;
    static const long AcVoltsSync;
    static const long AcPlusDcVoltsRndm;
    static const long AcPlusDcVoltsSync;
    static const long AcCplDirect;
    static const long DcCplDirect;
    static const long AcCplSub;
    static const long DcCplSub;
    static const double AutoRangeOnce;
    static const long Level;
    static const long Line;
    static const double Frequency60Hz;
    static const long LineFreq;
    static const long SyncAuto;
    static const long SyncHold;
    static const long BeepOff;
    static const long BeepOn;
    static const long BeepOnce;
    static const long InputComplete;
    static const long PulseOnce;
    static const long ApertureWaveform;
    static const long BurstComplete;
    static const long SrqOccurred;
    static const long MeasComplete;
    static const long DcCoupling;
    static const long AcCoupling;
    static const long MathOff;
    static const long MathCont;
    static const long MathCthrm;
    static const long MathDb;
    static const long MathDbm;
    static const long MathFilter;
    static const long MathFthrm;
    static const long MathNull;
    static const long MathPercent;
    static const long MathPfail;
    static const long MathRms;
    static const long MathScale;
    static const long MathStat;
    static const long MathCthrm2k;
    static const long MathCthrm10k;
    static const long MathFthrm2k;
    static const long MathFthrm10k;
    static const long MathCrtd85;
    static const long MathCrtd92;
    static const long MathFrtd85;
    static const long MathFrtd92;

    //--------------------------------------------------------------------------
    //:> Constructors
    //--------------------------------------------------------------------------
    //@IviDefaultConstructor
    inline CNiHp3458a (void);
    
    //@IviConstructor
    inline CNiHp3458a (
        //@CNiIviDriverSetSessionRsrcName
        const CString &resourceName,
        //@CNiIviDriverSetSessionIdQuery
        bool idQuery = true,
        //@CNiIviDriverSetSessionReset
        bool reset = true,
        //@CNiIviDriverSetSessionOptions
        const CString &options = "");

    //--------------------------------------------------------------------------
    //:> Properties
    //--------------------------------------------------------------------------
    //@CNiHp3458aFunction
    GET_PUT_PROPERTY(long, Function, FUNCTION);
	    
    //@CNiHp3458aRange
    GET_PUT_PROPERTY(double, Range, RANGE);
	    
    //@CNiHp3458aResolution
	GET_PUT_PROPERTY(double, Resolution, RESOLUTION_ABSOLUTE);
	
    //@CNiHp3458aIdQueryResponse
    GET_PROPERTY(CString, IdQueryResponse, ID_QUERY_RESPONSE);


    //-------------------------------------------------------------------------
    //:> Functions
    //-------------------------------------------------------------------------
	//@CNiHp3458aConfigure
    inline void Configure (
	    //@CNiHp3458aConfigure1
        long function,
        //@CNiHp3458aConfigure2
        double range,
        //@CNiHp3458aConfigure3
        double resolution);
	

    //-------------------------------------------------------------------------
    //:> Subobjects
    //-------------------------------------------------------------------------
    //@CNiHp3458aAc
    CNiHp3458aAc Ac;
    //@CNiHp3458aAdvanced
    CNiHp3458aAdvanced Advanced;
    //@CNiHp3458aFrequency
    CNiHp3458aFrequency Frequency;
    //@CNiHp3458aMeasurement
    CNiHp3458aMeasurement Measurement;
    //@CNiHp3458aTrigger
    CNiHp3458aTrigger Trigger;
    //@CNiHp3458aDc
    CNiHp3458aDc Dc;
    //@CNiHp3458aResistance
    CNiHp3458aResistance Resistance;

private:
    //-------------------------------------------------------------------------
    //:> Data
    //-------------------------------------------------------------------------
    CNiHp3458aImpl impl;

};  //  class CNiHp3458a

//==============================================================================
//:>  Inline includes
//==============================================================================
#include "NiHp3458a.inl"
}  //  namespace NI

//:Ignore
//==============================================================================
//:>  Macro Undefines
//==============================================================================
#undef GET_PUT_PROPERTY
#undef GET_PROPERTY
//:End Ignore