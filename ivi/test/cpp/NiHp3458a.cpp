#include "NiHp3458a.h"

namespace NI {

//==============================================================================
//:>  CNiHp3458a
//==============================================================================
const long CNiHp3458a::VoltsDcFunction = HP3458A_VAL_DC_VOLTS;
const long CNiHp3458a::VoltsAcFunction = HP3458A_VAL_AC_VOLTS;
const long CNiHp3458a::CurrentDcFunction = HP3458A_VAL_DC_CURRENT;
const long CNiHp3458a::CurrentAcFunction = HP3458A_VAL_AC_CURRENT;
const long CNiHp3458a::Resistance2WireFunction = HP3458A_VAL_2_WIRE_RES;
const long CNiHp3458a::Resistance4WireFunction = HP3458A_VAL_4_WIRE_RES;
const long CNiHp3458a::VoltsAcPlusDcFunction = HP3458A_VAL_AC_PLUS_DC_VOLTS;
const long CNiHp3458a::CurrentAcPlusDcFunction = HP3458A_VAL_AC_PLUS_DC_CURRENT;
const long CNiHp3458a::FrequencyFunction = HP3458A_VAL_FREQ;
const long CNiHp3458a::PeriodFunction = HP3458A_VAL_PERIOD;
const long CNiHp3458a::PowerLineCycles = HP3458A_VAL_POWER_LINE_CYCLES;
const long CNiHp3458a::OffAutoZero = HP3458A_VAL_AUTO_ZERO_OFF;
const long CNiHp3458a::OnAutoZero = HP3458A_VAL_AUTO_ZERO_ON;
const long CNiHp3458a::OnceAutoZero = HP3458A_VAL_AUTO_ZERO_ONCE;
const long CNiHp3458a::NoneDest = HP3458A_VAL_NONE;
const long CNiHp3458a::ExternalDest = HP3458A_VAL_EXTERNAL;
const long CNiHp3458a::ImmediateSampleTrigger = HP3458A_VAL_IMMEDIATE;
const long CNiHp3458a::ExternalSampleTrigger = HP3458A_VAL_EXTERNAL;
const long CNiHp3458a::IntervalSampleTrigger = HP3458A_VAL_INTERVAL;
const long CNiHp3458a::ImmediateTrigger = HP3458A_VAL_IMMEDIATE;
const long CNiHp3458a::ExternalTrigger = HP3458A_VAL_EXTERNAL;
const long CNiHp3458a::Positive = HP3458A_VAL_POSITIVE;
const long CNiHp3458a::Negative = HP3458A_VAL_NEGATIVE;
const long CNiHp3458a::InfiniteMaxTime = HP3458A_VAL_MAX_TIME_INFINITE;
const long CNiHp3458a::ImmediateMaxTime = HP3458A_VAL_MAX_TIME_IMMEDIATE;
const double CNiHp3458a::OffAutoRange = HP3458A_VAL_AUTO_RANGE_OFF;
const double CNiHp3458a::OnAutoRange = HP3458A_VAL_AUTO_RANGE_ON;
const long CNiHp3458a::AcVoltsRndm = HP3458A_VAL_AC_VOLTS_RNDM;
const long CNiHp3458a::AcVoltsSync = HP3458A_VAL_AC_VOLTS_SYNC;
const long CNiHp3458a::AcPlusDcVoltsRndm = HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM;
const long CNiHp3458a::AcPlusDcVoltsSync = HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC;
const long CNiHp3458a::AcCplDirect = HP3458A_VAL_AC_CPL_DIRECT;
const long CNiHp3458a::DcCplDirect = HP3458A_VAL_DC_CPL_DIRECT;
const long CNiHp3458a::AcCplSub = HP3458A_VAL_AC_CPL_SUB;
const long CNiHp3458a::DcCplSub = HP3458A_VAL_DC_CPL_SUB;
const double CNiHp3458a::AutoRangeOnce = HP3458A_VAL_AUTO_RANGE_ONCE;
const long CNiHp3458a::Level = HP3458A_VAL_LEVEL;
const long CNiHp3458a::Line = HP3458A_VAL_LINE;
const double CNiHp3458a::Frequency60Hz = HP3458A_VAL_60_HERTZ;
const long CNiHp3458a::LineFreq = HP3458A_VAL_LINE_FREQ;
const long CNiHp3458a::SyncAuto = HP3458A_VAL_SYNC_AUTO;
const long CNiHp3458a::SyncHold = HP3458A_VAL_SYNC_HOLD;
const long CNiHp3458a::BeepOff = HP3458A_VAL_BEEP_OFF;
const long CNiHp3458a::BeepOn = HP3458A_VAL_BEEP_ON;
const long CNiHp3458a::BeepOnce = HP3458A_VAL_BEEP_ONCE;
const long CNiHp3458a::InputComplete = HP3458A_VAL_INPUT_COMPLETE;
const long CNiHp3458a::PulseOnce = HP3458A_VAL_PULSE_ONCE;
const long CNiHp3458a::ApertureWaveform = HP3458A_VAL_APERTURE_WAVEFORM;
const long CNiHp3458a::BurstComplete = HP3458A_VAL_BURST_COMPLETE;
const long CNiHp3458a::SrqOccurred = HP3458A_VAL_SRQ_OCCURRED;
const long CNiHp3458a::MeasComplete = HP3458A_VAL_MEAS_COMPLETE;
const long CNiHp3458a::DcCoupling = HP3458A_VAL_DC;
const long CNiHp3458a::AcCoupling = HP3458A_VAL_AC;
const long CNiHp3458a::MathOff = HP3458A_VAL_MATH_OFF;
const long CNiHp3458a::MathCont = HP3458A_VAL_MATH_CONT;
const long CNiHp3458a::MathCthrm = HP3458A_VAL_MATH_CTHRM;
const long CNiHp3458a::MathDb = HP3458A_VAL_MATH_DB;
const long CNiHp3458a::MathDbm = HP3458A_VAL_MATH_DBM;
const long CNiHp3458a::MathFilter = HP3458A_VAL_MATH_FILTER;
const long CNiHp3458a::MathFthrm = HP3458A_VAL_MATH_FTHRM;
const long CNiHp3458a::MathNull = HP3458A_VAL_MATH_NULL;
const long CNiHp3458a::MathPercent = HP3458A_VAL_MATH_PERCENT;
const long CNiHp3458a::MathPfail = HP3458A_VAL_MATH_PFAIL;
const long CNiHp3458a::MathRms = HP3458A_VAL_MATH_RMS;
const long CNiHp3458a::MathScale = HP3458A_VAL_MATH_SCALE;
const long CNiHp3458a::MathStat = HP3458A_VAL_MATH_STAT;
const long CNiHp3458a::MathCthrm2k = HP3458A_VAL_MATH_CTHRM2K;
const long CNiHp3458a::MathCthrm10k = HP3458A_VAL_MATH_CTHRM10K;
const long CNiHp3458a::MathFthrm2k = HP3458A_VAL_MATH_FTHRM2K;
const long CNiHp3458a::MathFthrm10k = HP3458A_VAL_MATH_FTHRM10K;
const long CNiHp3458a::MathCrtd85 = HP3458A_VAL_MATH_CRTD85;
const long CNiHp3458a::MathCrtd92 = HP3458A_VAL_MATH_CRTD92;
const long CNiHp3458a::MathFrtd85 = HP3458A_VAL_MATH_FRTD85;
const long CNiHp3458a::MathFrtd92 = HP3458A_VAL_MATH_FRTD92;


}; // namespace NI