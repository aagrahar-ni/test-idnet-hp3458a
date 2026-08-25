//==============================================================================
//:NoHelp
//  Title     : NiHp3458a.inl
//  Copyright : National Instruments 2000.  All Rights Reserved.
//  Purpose   : Implements the following class(es):
//
//						* CNiHp3458a
//
//==============================================================================

//==============================================================================
//:> CNiHp3458aAdvanced
//==============================================================================

void CNiHp3458aAdvanced::RecallState(
        const CString& StateName)
{
    impl.RecallState(StateName);
}
void CNiHp3458aAdvanced::SaveState(
        const CString& StateName)
{
    impl.SaveState(StateName);
}
void CNiHp3458aAdvanced::DeleteState(
        const CString& StateName)
{
    impl.DeleteState(StateName);
}
void CNiHp3458aAdvanced::DeleteStateMemory(
)
{
    impl.DeleteStateMemory();
}

//==============================================================================
//:> CNiHp3458aTriggerSubSampling
//==============================================================================

void CNiHp3458aTriggerSubSampling::ConfigureSubSamplingTrigger(
        long SyncSource,
        long SweepCount,
        double SweepIntervalsec)
{
    impl.ConfigureSubSamplingTrigger(SyncSource, SweepCount, SweepIntervalsec);
}


//==============================================================================
//:>  CNiHp3458aAc
//==============================================================================
void CNiHp3458aAc::ConfigureBandwidth (
    double min, 
    double max)
{
	impl.ConfigureACBandwidth (min, max);
}

//==============================================================================
//:> CNiHp3458aMeasurement
//==============================================================================

void CNiHp3458aMeasurement::FetchStats(
        double* SmallestReading,
        double* LargestReading,
        double* Average,
        double* StandardDeviation,
        double* NumberofReadings)
{
    impl.FetchStats(SmallestReading, LargestReading, Average, StandardDeviation, NumberofReadings);
}
void CNiHp3458aMeasurement::FetchPassFail(
        double* NumberofReadings)
{
    impl.FetchPassFail(NumberofReadings);
}
double CNiHp3458aMeasurement::Read (
    long int maxTime)
{
    return impl.Read(maxTime);
}
double CNiHp3458aMeasurement::Fetch (
	long int maxTime)
{
    return impl.Fetch(maxTime);
}
void CNiHp3458aMeasurement::Abort (void)
{
    impl.Abort();
}
void CNiHp3458aMeasurement::Initiate (void)
{
    impl.Initiate();
}
bool CNiHp3458aMeasurement::IsOverRange (
    double value)
{
    return impl.IsOverRange(value);
}
CNiReal64Vector CNiHp3458aMeasurement::ReadMultiPoint (
    long int maxTime)
{
    return impl.ReadMultiPoint(maxTime);
}
CNiReal64Vector CNiHp3458aMeasurement::FetchMultiPoint (
    long int maxTime)
{
    return impl.FetchMultiPoint(maxTime);
}

//==============================================================================
//:>  CNiHp3458aTriggerMultiPoint
//==============================================================================
void CNiHp3458aTriggerMultiPoint::Configure (
		long int triggerCount,
		long int sampleCount,
		long sampleTrigger, 
		double sampleInterval)
{
    impl.ConfigureMultiPoint(triggerCount, sampleCount, sampleTrigger, sampleInterval);
}

//==============================================================================
//:>  CNiHp3458aTrigger
//==============================================================================
void CNiHp3458aTrigger::Configure (
		long source,
		double delay)
{
    impl.ConfigureTrigger(source, delay);
}

//==============================================================================
//:>  CNiHp3458a
//==============================================================================
//==============================================================================
//  Constructors/destructors
//==============================================================================
CNiHp3458a::CNiHp3458a (void) :
    CNiIviDriver(impl), Ac(impl), Advanced(impl), Frequency(impl), Measurement(impl), Trigger(impl), Dc(impl), Resistance(impl)
{
}

CNiHp3458a::CNiHp3458a (
	const CString& resourceName,
	bool idQuery,
	bool reset,
    const CString& options) :
	CNiIviDriver(impl), Ac(impl), Advanced(impl), Frequency(impl), Measurement(impl), Trigger(impl), Dc(impl), Resistance(impl)
{
    impl.SetSession(resourceName,idQuery,reset,options,true);
}

void CNiHp3458a::Configure (
	long function,
	double range,
	double resolution)
{
    impl.ConfigureMeasurement(function, range, resolution);
}
