//:Macro CNiHp3458a
// This instrument driver provides programming support for the hp3458a.
//+The driver contains all the functions that IVI and VXIplug&play require.
//:End Macro

//:Macro CNiHp3458aAdvancedMath
// Additional properties that configure the math capabilities of the DMM.
//:End Macro

//:Macro CNiHp3458aAdvancedMathScale
// The divisor in the SCALE math operation.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathDbmReference
// The reference impedance for the DBM math operation.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathDbReference
// Reference value for the DB math operation.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathPercent
// The percent value for the PERC math operation.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathOffset
// The subtrahend for NULL and SCALE math operations.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathMinimum
// The lower limit for PFAIL math operations.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathMaximum
// The upper limit for PFAIL math operations.
//+
//+
//+Valid Range: -1.0E9 to 1.0E9
//:End Macro

//:Macro CNiHp3458aAdvancedMathDegree
// Specifies the time constant for FILTER and RMS math operations.
//+
//+
//+Valid Range: 0 to 2147483644
//:End Macro

//:Macro CNiHp3458aAdvancedMathRealTimeMathA
// Specifies the first real time math operation.
//+The FILTER, RMS, STAT, or PFAIL math operations are performed on all
//+subsequent readings.  However, whenever the multimeter's configuration is
//+changed, the previous math results are erased and the operation starts over
//+on the new readings.  All other math operations stays enabled until you
//+disable or change math operation, or enable post-process math operations.
//+
//+
//+When two real-time math operations are enabled, Math A is performed on the
//+reading first.  Next Math B is performed on the result of Math A.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::MathOff!! - Disable math operation
//+*!!CNiHp3458a::MathCont!! - Enable previous math operation
//+*!!CNiHp3458a::MathCthrm!! - Temperature (celsius) of a 5kohm thermistor
//+*!!CNiHp3458a::MathDb!! - 20*log(reading/REF register).  The dB REF register
//+value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathDbm!! - 10*log(reading^2/RES register/1mW).  The dBm RES
//+register value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathFilter!! - Output of exponentially weighted digital
//+low-pass filter
//+*!!CNiHp3458a::MathFthrm!! - Temperature (fahrenheit) of a 5kohm thermistor
//+*!!CNiHp3458a::MathNull!! - Selects the NULL math operation.  The NULL
//+operation subtracts a value from each reading (following the first reading). 
//+After you select the NULL operation, the first reading made 9real-time) or
//+the first reading taken from memory (post-process) is stored in the OFFSET
//+register.  If you do not want the first reading to be the null offset, you
//+can select another value with the !!Advanced.Math.Offset!! property.
//+*!!CNiHp3458a::MathPercent!! - ((reading-PERC register/PERC register)*100. 
//+The percent PERC register is specified by the !!Advanced.Math.Percent!!.
//+*!!CNiHp3458a::MathPfail!! - Reading vs. the MAX and MIN registers.  The MAX
//+and MIN registers are specified by the !!Advanced.Math.Maximum!! and the
//+!!Advanced.Math.Minimum!! properties respectively.
//+*!!CNiHp3458a::MathRms!! - Square the reading, apply filter operation, take
//+square root.
//+*!!CNiHp3458a::MathScale!! - (reading-OFFSET register)/SCALE register.  The
//+SCALE register is specified by the !!Advanced.Math.Scale!! property.
//+*!!CNiHp3458a::MathStat!! - Performs statistical calculations on the present
//+set of readings and stores the results.  The results can be retrieved using
//+the !!Measurement.FetchStats!! function.
//+*!!CNiHp3458a::MathCthrm2k!! - Temperature (celsius) of a 2kohm thermistor
//+*!!CNiHp3458a::MathCthrm10k!! - Temperature (celsius) of a 10kohm thermistor
//+*!!CNiHp3458a::MathFthrm2k!! - Temperature (fahrenheit) of a 2kohm
//+thermistor
//+*!!CNiHp3458a::MathFthrm10k!! - Temperature (fahrenheit) of a 10kohm
//+thermistor
//+*!!CNiHp3458a::MathCrtd85!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathCrtd92!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .003916
//+*!!CNiHp3458a::MathFrtd85!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathFrtd92!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .003916
//:End Macro

//:Macro CNiHp3458aAdvancedMathRealTimeMathB
// Specifies the second real time math operation.
//+The FILTER, RMS, STAT, or PFAIL math operations are performed on all
//+subsequent readings.  However, whenever the multimeter's configuration is
//+changed, the previous math results are erased and the operation starts over
//+on the new readings.  All other math operations stays enabled until you
//+disable or change math operation, or enable post-process math operations.
//+
//+
//+When two real-time math operations are enabled, Math A is performed on the
//+reading first.  Next Math B is performed on the result of Math A.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::MathOff!! - Disable math operation
//+*!!CNiHp3458a::MathCont!! - Enable previous math operation
//+*!!CNiHp3458a::MathCthrm!! - Temperature (celsius) of a 5kohm thermistor
//+*!!CNiHp3458a::MathDb!! - 20*log(reading/REF register).  The dB REF register
//+value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathDbm!! - 10*log(reading^2/RES register/1mW).  The dBm RES
//+register value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathFilter!! - Output of exponentially weighted digital
//+low-pass filter
//+*!!CNiHp3458a::MathFthrm!! - Temperature (fahrenheit) of a 5kohm thermistor
//+*!!CNiHp3458a::MathNull!! - Selects the NULL math operation.  The NULL
//+operation subtracts a value from each reading (following the first reading). 
//+After you select the NULL operation, the first reading made 9real-time) or
//+the first reading taken from memory (post-process) is stored in the OFFSET
//+register.  If you do not want the first reading to be the null offset, you
//+can select another value with the !!Advanced.Math.Offset!! property.
//+*!!CNiHp3458a::MathPercent!! - ((reading-PERC register/PERC register)*100. 
//+The percent PERC register is specified by the !!Advanced.Math.Percent!!.
//+*!!CNiHp3458a::MathPfail!! - Reading vs. the MAX and MIN registers.  The MAX
//+and MIN registers are specified by the !!Advanced.Math.Maximum!! and the
//+!!Advanced.Math.Minimum!! properties respectively.
//+*!!CNiHp3458a::MathRms!! - Square the reading, apply filter operation, take
//+square root.
//+*!!CNiHp3458a::MathScale!! - (reading-OFFSET register)/SCALE register.  The
//+SCALE register is specified by the !!Advanced.Math.Scale!! property.
//+*!!CNiHp3458a::MathStat!! - Performs statistical calculations on the present
//+set of readings and stores the results.  The results can be retrieved using
//+the !!Measurement.FetchStats!! function.
//+*!!CNiHp3458a::MathCthrm2k!! - Temperature (celsius) of a 2kohm thermistor
//+*!!CNiHp3458a::MathCthrm10k!! - Temperature (celsius) of a 10kohm thermistor
//+*!!CNiHp3458a::MathFthrm2k!! - Temperature (fahrenheit) of a 2kohm
//+thermistor
//+*!!CNiHp3458a::MathFthrm10k!! - Temperature (fahrenheit) of a 10kohm
//+thermistor
//+*!!CNiHp3458a::MathCrtd85!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathCrtd92!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .003916
//+*!!CNiHp3458a::MathFrtd85!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathFrtd92!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .003916
//:End Macro

//:Macro CNiHp3458aAdvancedMathPostProcessMathA
// Specifies the first post process math operation.
//+Any enabled post-process math operations except STAT and PFAIL are performed
//+on each reading as it is moved from reading memory to the display or the
//+output buffer.  The readings in memory are not altered by any post-process
//+math operations.  The STAT and PFAIL post-process operations are performed
//+using the readings in memory immediately after being enabled.  It is
//+mandatory that you have readings available in memory before enabling the STAT
//+or PFAIL post-process operation.
//+
//+
//+An enabled post-process math operation stays enabled until you disable or
//+change math operation, or enable real-time math operations.
//+
//+
//+When two post-process math operations are enabled, Math A is performed on the
//+reading first.  Next Math B is performed on the result of Math A.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::MathOff!! - Disable math operation
//+*!!CNiHp3458a::MathCont!! - Enable previous math operation
//+*!!CNiHp3458a::MathCthrm!! - Temperature (celsius) of a 5kohm thermistor
//+*!!CNiHp3458a::MathDb!! - 20*log(reading/REF register).  The dB REF register
//+value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathDbm!! - 10*log(reading^2/RES register/1mW).  The dBm RES
//+register value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathFilter!! - Output of exponentially weighted digital
//+low-pass filter
//+*!!CNiHp3458a::MathFthrm!! - Temperature (fahrenheit) of a 5kohm thermistor
//+*!!CNiHp3458a::MathNull!! - Selects the NULL math operation.  The NULL
//+operation subtracts a value from each reading (following the first reading). 
//+After you select the NULL operation, the first reading made 9real-time) or
//+the first reading taken from memory (post-process) is stored in the OFFSET
//+register.  If you do not want the first reading to be the null offset, you
//+can select another value with the !!Advanced.Math.Offset!! property.
//+*!!CNiHp3458a::MathPercent!! - ((reading-PERC register/PERC register)*100. 
//+The percent PERC register is specified by the !!Advanced.Math.Percent!!.
//+*!!CNiHp3458a::MathPfail!! - Reading vs. the MAX and MIN registers.  The MAX
//+and MIN registers are specified by the !!Advanced.Math.Maximum!! and the
//+!!Advanced.Math.Minimum!! properties respectively.
//+*!!CNiHp3458a::MathRms!! - Square the reading, apply filter operation, take
//+square root.
//+*!!CNiHp3458a::MathScale!! - (reading-OFFSET register)/SCALE register.  The
//+SCALE register is specified by the !!Advanced.Math.Scale!! property.
//+*!!CNiHp3458a::MathStat!! - Performs statistical calculations on the present
//+set of readings and stores the results.  The results can be retrieved using
//+the !!Measurement.FetchStats!! function.
//+*!!CNiHp3458a::MathCthrm2k!! - Temperature (celsius) of a 2kohm thermistor
//+*!!CNiHp3458a::MathCthrm10k!! - Temperature (celsius) of a 10kohm thermistor
//+*!!CNiHp3458a::MathFthrm2k!! - Temperature (fahrenheit) of a 2kohm
//+thermistor
//+*!!CNiHp3458a::MathFthrm10k!! - Temperature (fahrenheit) of a 10kohm
//+thermistor
//+*!!CNiHp3458a::MathCrtd85!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathCrtd92!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .003916
//+*!!CNiHp3458a::MathFrtd85!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathFrtd92!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .003916
//:End Macro

//:Macro CNiHp3458aAdvancedMathPostProcessMathB
// Specifies the second post process math operation.
//+Any enabled post-process math operations except STAT and PFAIL are performed
//+on each reading as it is moved from reading memory to the display or the
//+output buffer.  The readings in memory are not altered by any post-process
//+math operations.  The STAT and PFAIL post-process operations are performed
//+using the readings in memory immediately after being enabled.  It is
//+mandatory that you have readings available in memory before enabling the STAT
//+or PFAIL post-process operation.
//+
//+
//+An enabled post-process math operation stays enabled until you disable or
//+change math operation, or enable real-time math operations.
//+
//+
//+When two post-process math operations are enabled, Math A is performed on the
//+reading first.  Next Math B is performed on the result of Math A.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::MathOff!! - Disable math operation
//+*!!CNiHp3458a::MathCont!! - Enable previous math operation
//+*!!CNiHp3458a::MathCthrm!! - Temperature (celsius) of a 5kohm thermistor
//+*!!CNiHp3458a::MathDb!! - 20*log(reading/REF register).  The dB REF register
//+value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathDbm!! - 10*log(reading^2/RES register/1mW).  The dBm RES
//+register value is specified by the !!Advanced.Math.DbReference!!.
//+*!!CNiHp3458a::MathFilter!! - Output of exponentially weighted digital
//+low-pass filter
//+*!!CNiHp3458a::MathFthrm!! - Temperature (fahrenheit) of a 5kohm thermistor
//+*!!CNiHp3458a::MathNull!! - Selects the NULL math operation.  The NULL
//+operation subtracts a value from each reading (following the first reading). 
//+After you select the NULL operation, the first reading made 9real-time) or
//+the first reading taken from memory (post-process) is stored in the OFFSET
//+register.  If you do not want the first reading to be the null offset, you
//+can select another value with the !!Advanced.Math.Offset!! property.
//+*!!CNiHp3458a::MathPercent!! - ((reading-PERC register/PERC register)*100. 
//+The percent PERC register is specified by the !!Advanced.Math.Percent!!.
//+*!!CNiHp3458a::MathPfail!! - Reading vs. the MAX and MIN registers.  The MAX
//+and MIN registers are specified by the !!Advanced.Math.Maximum!! and the
//+!!Advanced.Math.Minimum!! properties respectively.
//+*!!CNiHp3458a::MathRms!! - Square the reading, apply filter operation, take
//+square root.
//+*!!CNiHp3458a::MathScale!! - (reading-OFFSET register)/SCALE register.  The
//+SCALE register is specified by the !!Advanced.Math.Scale!! property.
//+*!!CNiHp3458a::MathStat!! - Performs statistical calculations on the present
//+set of readings and stores the results.  The results can be retrieved using
//+the !!Measurement.FetchStats!! function.
//+*!!CNiHp3458a::MathCthrm2k!! - Temperature (celsius) of a 2kohm thermistor
//+*!!CNiHp3458a::MathCthrm10k!! - Temperature (celsius) of a 10kohm thermistor
//+*!!CNiHp3458a::MathFthrm2k!! - Temperature (fahrenheit) of a 2kohm
//+thermistor
//+*!!CNiHp3458a::MathFthrm10k!! - Temperature (fahrenheit) of a 10kohm
//+thermistor
//+*!!CNiHp3458a::MathCrtd85!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathCrtd92!! - Temperature (celsius) of a 100ohm RTD with
//+alpha of .003916
//+*!!CNiHp3458a::MathFrtd85!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .00385
//+*!!CNiHp3458a::MathFrtd92!! - Temperature (fahrenheit) of a 100ohm RTD with
//+alpha of .003916
//:End Macro

//:Macro CNiHp3458aTriggerLevel
// Additional configuration for level trigger.
//:End Macro

//:Macro CNiHp3458aTriggerLevelTriggerVoltage
// Specifies the Level trigger voltage as a percentage of the present range.
//+The valid range for this property is -500% to +500% in 5% steps for
//+direct-sampling or sub-sampling; or -120% to +120% in 1% steps for DC
//+voltage.
//:End Macro

//:Macro CNiHp3458aTriggerLevelTriggerSlope
// Specifies whether to trigger the DMM on a positive or negative slope when
// using Level triggering.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::Negative!! - 
//+*!!CNiHp3458a::Positive!! -
//:End Macro

//:Macro CNiHp3458aTriggerLevelTriggerCoupling
// Specifies the coupling of the signal being sent to the level detection
// circuitry used for the Level trigger source or the Level sample trigger.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::DcCoupling!! - DC-coupled input to
//+level-detection circuitry.
//+*!!CNiHp3458a::AcCoupling!! - AC-coupled input to level-detection circuitry.
//:End Macro

//:Macro CNiHp3458aTriggerLevelFilterEnable
// Specifies whether to enable the level filter function.
//+When enabled, the level filter function connects a single pole low-pass
//+filter circuit to the input of the level-detection circuitry.  The low-pass
//+prevents high frequency components from causing false triggers.
//:End Macro

//:Macro CNiHp3458aTriggerExternal
// Additional configuration for external trigger.
//:End Macro

//:Macro CNiHp3458aTriggerExternalOutputPolarity
// Specifies the polarity (slope) of the Ext Out signal.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::Negative!! - 
//+*!!CNiHp3458a::Positive!! -
//:End Macro

//:Macro CNiHp3458aTriggerExternalOutputEvent
// Specifies the event that will generate a signal on the rear panel Ext Out
// connector.
//+Use the property !!Trigger.External.OutputPolarity!! to specify the polarity
//+of the signal.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::NoneDest!! - Disable the Ext Out connector.
//+*!!CNiHp3458a::InputComplete!! - Generate signal on input complete.  A 1 us
//+pulse is generated after A/D converter has integrated each reading or, for
//+direct-sampling or sub-sampling measurement functions, after the track and
//+hold has acquired the input signal.
//+*!!CNiHp3458a::PulseOnce!! - Generate a 1 us pulse immediately and then set
//+the external output to none.
//+*!!CNiHp3458a::ApertureWaveform!! - Generate signal on aperture waveform.  A
//+level indicating when the A/D converter is making a measurement.
//+*!!CNiHp3458a::BurstComplete!! - Generate signal on burst complete.  A 1 us
//+pulse is generated following a group of readings.
//+*!!CNiHp3458a::SrqOccurred!! - Generate signal on status event occurring.  A
//+1 us pulse is generated whenever a status register event occurs that has been
//+enabled to assert the GPIB SRQ.
//+*!!CNiHp3458a::MeasComplete!! - Generate signal on measure complete.  A 1 us
//+pulse is generated after each reading.
//:End Macro

//:Macro CNiHp3458aTriggerExternalBufferEnable
// Specifies whether to enable the external trigger buffer which stores triggers
// that occur while the DMM is taking a measurement.
//+Enabling the trigger buffer can correct for a TRIGGER TOO FAST error that can
//+occur when using an external trigger source or an external sample trigger.
//:End Macro

//:Macro CNiHp3458aTriggerSubSampling
// Additional configuration trigger of AC Coupled Sub-Sampling or DC Coupled
// Sub-Sampling measurements.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingSyncSource
// For sub-sampling measurement functions, this property allows you to
// synchronize bursts to an external signal or to a voltage level on the input
// signal.
//+
//+
//+For synchronous AC Volts or AC+DC Volts, this property allows you to
//+synchronize sampling to an external signal or to a voltage on the input
//+signal.  Use the !!Trigger.SubSampling.SyncMode!! property to specify the
//+synchronization mode.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ExternalDest!! - Synchronize with Ext Trig input.
//+*!!CNiHp3458a::Level!! - Synchronize with voltage level (specified by the
//+!!Trigger.Level.TriggerVoltage!!) on the input signal using the slope
//+(specified by the !!Trigger.Level.TriggerSlope!!).  
//+
//+
//+For the synchronous AC Volts and AC+DC Volts, the level trigger voltage and
//+the slope are determined automatically and cannot be specified.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingSyncMode
// For synchronous AC Volts and AC+DC Volts, this property specifies the
// synchronization mode.
//+The synchronization mode ca prevent the measurement method from changing to
//+random should level triggering not occur within certain time limits.  Use the
//+!!Trigger.SubSampling.SyncSource!! property to specify the synchronization
//+source.
//+
//+
//+The time limit is determined by the bandwidth specified in the
//+!!Ac.FrequencyMin!! and the !!Ac.FrequencyMax!! properties.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::SyncAuto!! - For synchronous AC Volts or AC+DC Volts
//+measurement functions using the level trigger source, if the input signal is
//+removed during a reading and does not return within a certain amount of time,
//+the measurement method changes to random so that the reading can be
//+completed.  After the reading, the measurement method returns to
//+synchronous.
//+
//+*!!CNiHp3458a::SyncHold!! - For synchronous AC Volts or AC+DC Volts
//+measurement functions using the level trigger source, the measurement method
//+will not automatically change from synchronous to random when the input
//+signal is removed.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingSweepInterval
// Specifies the spacing of samples in the reconstructed waveform for
// sub-sampling measurement functions.
//+This property can only be accessed when !!.Function!! is set to
//+!!CNiHp3458a::AcCplSub!! or !!CNiHp3458a::DcCplSub!!.
//+
//+
//+Valid Range: 10.0E-9 to 6000.0 seconds
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingSweepCount
// Specifies the number of samples taken for sub-sampling measurement functions.
//+This property can only be accessed when !!.Function!! is set to
//+!!CNiHp3458a::AcCplSub!! or !!CNiHp3458a::DcCplSub!!.
//+
//+
//+Valid Range: 1 to 2560
//+
//+
//+Notes:
//+
//+
//+(1) If you have the Extended Reading Memory option installed, then the valid
//+range is then increased to 1 - 18944.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingConfigureSubSamplingTrigger
// This function configures the properties for trigger measurements when in the
// AC Coupled Sub-Sampling or DC Coupled Sub-Sampling measurement function.
//+These properties include the sync source, sweep count, and sweep interval.
//+
//+
//+Notes:
//+
//+
//+(1) This function can only be used when the DMM is set to the AC Coupled
//+Sub-Sampling or DC Coupled Sub-Sampling measurement function.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSyncSource
// Pass the type of source you want to use to synchronize the input signal with.
//+The driver sets the !!Trigger.SubSampling.SyncSource!! property to this
//+value. 
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ExternalDest!!  - External  
//+*!!CNiHp3458a::Level!!     - Level
//+
//+
//+Notes:
//+
//+
//+(1) The External sync source allows you to use the Ext Trig connector.  With
//+External sync source, the trigger occurs on the negative-edge transition on
//+the DMM's Ext Trig connector.  This requires an external pulse that is
//+synchronous with the input signal.  The synchronizing signal does not
//+necessarily have to occur once for every period of the input signal.  It
//+does, however, have to be synchronized in time with the input signal.
//+
//+
//+(2) With Level sync source, the trigger occurs when the input signal reaches
//+a specified voltage level on the specified slope.   
//+
//+The specified voltage level and the specified slope was be set using
//+!!Trigger.Level.TriggerVoltage!! and !!Trigger.Level.TriggerSlope!!
//+respectively.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSweepCount
// Pass the number of samples you want the DMM to take each time it is
// initiated.
//+The driver sets the !!Trigger.SubSampling.SweepCount!! property to this
//+value. 
//+
//+
//+Valid Range:  1 - 2560
//+
//+
//+Notes:
//+
//+
//+(1) If you have the Extended Reading Memory option installed, then the valid
//+range is then increased to 1 - 18944.
//:End Macro

//:Macro CNiHp3458aTriggerSubSamplingConfigureSubSamplingTriggerSweepIntervalsec
// Pass the effective interval between samples.
//+Express this value in seconds.  The driver sets the
//+!!Trigger.SubSampling.SweepInterval!! property to this value. 
//+
//+
//+Valid Range: 10.0E-9 - 6000.0 (seconds)
//:End Macro

//:Macro CNiHp3458aDc
// 
//:End Macro

//:Macro CNiHp3458aDcFixedInputZEnable
// Enabled or disables fixed input resistance for the DC Volts measurement
// function.
//:End Macro

//:Macro CNiHp3458aResistance
// 
//:End Macro

//:Macro CNiHp3458aResistanceOffsetCompOhmsEnable
// Specifies whether to enable the offset compensation ohms function.
//+With the offset compensation enabled, the DMM measures the external offset
//+voltage (with the ohms current source shut off) before each resistance
//+reading and subtracts the offset from the following readings.  This prevents
//+the offset voltage from affecting the resistance reading but doubles the time
//+required per reading.
//:End Macro

//:Macro CNiHp3458aAc
// Additional settings for taking AC measurements.
//+These settings affect the behavior of the instrument only if the !!Function!!
//+property is set to an AC voltage or AC current measurement.
//:End Macro

//:Macro CNiHp3458aAcFrequencyMax
// Specifies the maximum frequency component of the input signal for AC
// measurements.
//+The value of this property affects instrument behavior only when you set the
//+!!.Function!! property to an AC measurement.
//+    
//+
//+This parameter affects the DMM only when you set the Measurement Function
//+parameter to AC Volts, AC Current, AC plus DC Volts, AC plus DC Current,
//+Frequency, or Period measurement function.
//+
//+
//+Valid Ranges:  Depends on selected AC measurement function.
//+
//+!AC Volts (Analog):           10.0 - 2.0E6 Hz
//+!AC Volts (Sync):              1.0 - 10.0E6 Hz
//+!AC Volts (Random):           20.0 - 10.0E6 Hz 
//+!AC plus DC Volts (Analog):   10.0 - 2.0E6 Hz
//+!AC plus DC Volts (Sync):      1.0 - 10.0E6 Hz
//+!AC plus DC Volts (Random):   20.0 - 10.0E6 Hz 
//+!AC Current:                  10.0 - 100.0E3 Hz
//+!AC plus DC Current:          10.0 - 100.0E3 Hz
//+!Frequency:                    1.0 - 10.0E6 Hz ** See Notes (1)
//+!Period:                       1.0 - 10.0E6 Hz ** See Notes (1)
//+
//+
//+Notes:
//+
//+
//+(1) For the Frequency and Period measurement functions, the valid range
//+maximum depends on the frequency source you are set to.  The frequency source
//+is specified by the !!Frequency.Source!! property.  If the frequency source
//+is set to AC Current or AC plus DC Current, the valid range is reduce to 1.0
//+to 100.0E3 Hz.
//:End Macro

//:Macro CNiHp3458aAcFrequencyMin
// Specifies the minimum frequency component of the input signal for AC
// measurements.
//+The value of this property affects instrument behavior only when you set the
//+!!.Function!! property to an AC measurement.
//+
//+
//+This parameter affects the DMM only when you set !!.Function!! to AC Volts,
//+AC Current, AC plus DC Volts, AC plus DC Current, Frequency, or Period
//+measurement function.
//+
//+
//+Valid Ranges:  Depends on selected AC measurement function.
//+
//+!AC Volts (Analog):           10.0 -   2.0E6 Hz
//+!AC Volts (Sync):              1.0 -  10.0E6 Hz
//+!AC Volts (Random):           20.0 -  10.0E6 Hz 
//+!AC plus DC Volts (Analog):   10.0 -   2.0E6 Hz
//+!AC plus DC Volts (Sync):      1.0 -  10.0E6 Hz
//+!AC plus DC Volts (Random):   20.0 -  10.0E6 Hz 
//+!AC Current:                  10.0 - 100.0E3 Hz
//+!AC plus DC Current:          10.0 - 100.0E3 Hz
//+!Frequency:                    1.0 -  10.0E6 Hz ** See Notes (1)
//+!Period:                       1.0 -  10.0E6 Hz ** See Notes (1)
//+
//+
//+Notes:
//+
//+
//+(1) For the Frequency and Period measurement functions, the valid range
//+maximum depends on the frequency source you are set to.  The frequency source
//+is specified by the !!Frequency.Source!! property.  If the frequency source
//+is set to AC Current or AC plus DC Current, the valid range is reduce to 1.0
//+to 100.0E3 Hz.
//:End Macro

//:Macro CNiHp3458aAcConfigureBandwidth
// This function configures the AC minimum and maximum frequency for DMMs that
// take AC voltage or AC current measurements.
//+
//+
//+This function affects the behavior of the instrument only if the
//+!!.Function!! property is set to an AC voltage or AC current measurement.
//:End Macro

//:Macro CNiHp3458aAcConfigureBandwidth1
// Pass the minimum expected frequency component of the input signal.
//+The units are hertz.  The driver sets the !!Ac.FrequencyMin!! property to
//+this value. 
//+
//+
//+This parameter affects the DMM only when you set the Measurement Function
//+parameter to AC Volts, AC Current, AC plus DC Volts, AC plus DC Current,
//+Frequency, or Period measurement function.
//+
//+
//+Valid Ranges:  Depends on selected AC measurement function.
//+
//+!AC Volts (Analog):          10.0 - 2.0E6 Hz
//+!AC Volts (Sync):             1.0 - 10.0E6 Hz
//+!AC Volts (Random):          20.0 - 10.0E6 Hz 
//+!AC plus DC Volts (Analog):  10.0 - 2.0E6 Hz
//+!AC plus DC Volts (Sync):     1.0 - 10.0E6 Hz
//+!AC plus DC Volts (Random):  20.0 - 10.0E6 Hz 
//+!AC Current:                 10.0 - 100.0E3 Hz
//+!AC plus DC Current:         10.0 - 100.0E3 Hz
//+!Frequency:                   1.0 - 10.0E6 Hz ** See Notes (1)
//+!Period:                      1.0 - 10.0E6 Hz ** See Notes (1)
//+
//+
//+Notes:
//+
//+
//+(1) For the Frequency and Period measurement functions, the valid range
//+maximum depends on the frequency source you are set to.  The frequency source
//+is specified by the !!Frequency.Source!! property.  If the frequency source
//+is set to AC Current or AC plus DC Current, the valid range is reduce to 1.0
//+to 100.0E3 Hz.
//:End Macro

//:Macro CNiHp3458aAcConfigureBandwidth2
// Pass the maximum expected frequency component of the input signal.
//+The units are hertz.  The driver sets the !!Ac.FrequencyMax!! property to
//+this value. 
//+
//+
//+This parameter affects the DMM only when you set the Measurement Function
//+parameter to AC Volts, AC Current, AC plus DC Volts, AC plus DC Current,
//+Frequency, or Period measurement function.
//+
//+
//+Valid Ranges:  Depends on selected AC measurement function.
//+
//+!AC Volts (Analog):         10.0 - 2.0E6 Hz
//+!AC Volts (Sync):            1.0 - 10.0E6 Hz
//+!AC Volts (Random):         20.0 - 10.0E6 Hz 
//+!AC plus DC Volts (Analog): 10.0 - 2.0E6 Hz
//+!AC plus DC Volts (Sync):    1.0 - 10.0E6 Hz
//+!AC plus DC Volts (Random): 20.0 - 10.0E6 Hz 
//+!AC Current:                10.0 - 100.0E3 Hz
//+!AC plus DC Current:        10.0 - 100.0E3 Hz
//+!Frequency:                  1.0 - 10.0E6 Hz ** See Notes (1)
//+!Period:                     1.0 - 10.0E6 Hz ** See Notes (1)
//+
//+
//+Notes:
//+
//+
//+(1) For the Frequency and Period measurement functions, the valid range
//+maximum depends on the frequency source you are set to.  The frequency source
//+is specified by the !!Frequency.Source!! property.  If the frequency source
//+is set to AC Current or AC plus DC Current, the valid range is reduce to 1.0
//+to 100.0E3 Hz.
//:End Macro

//:Macro CNiHp3458aAdvanced
// Advanced Dmm properties.
//:End Macro

//:Macro CNiHp3458aAdvancedApertureTime
// Returns the measurement aperture time for the current configuration.
//+The units for this property are either seconds or powerline cycles (PLCs) and
//+are determined by the value of the !!Advanced.ApertureTimeUnit!! property.
//:End Macro

//:Macro CNiHp3458aAdvancedApertureTimeUnit
// Returns the units for the property !!Advanced.ApertureTime!!.
//+Possible values are the following:
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::PowerLineCycles!! (1) - The units for the
//+!!Advanced.ApertureTime!! property are powerline cycles.
//:End Macro

//:Macro CNiHp3458aAdvancedAutoZero
// Specifies the auto-zero mode.
//+In general, the auto-zero capability of a DMM normalizes all measurements
//+based on a Zero Reading.  When auto-zeroing is enabled, the DMM internally
//+disconnects the input signal and takes a Zero Reading.  The DMM then
//+subtracts the Zero Reading from the measurement.  This prevents offset
//+voltages present in the DMM's input circuitry from affecting measurement
//+accuracy.
//+
//+
//+Notes:
//+
//+
//+(1) Auto Zero cannot be disabled for DC current measurements.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::OffAutoZero!! - Zero measurement is updated once, and updated
//+after every function, range, aperture time, or resolution change.  This value
//+and !!CNiHp3458a::OnceAutoZero!! do the same thing.
//+
//+*!!CNiHp3458a::OnAutoZero!! - Zero measurement is updated after every
//+measurement.
//+
//+*!!CNiHp3458a::OnceAutoZero!! - Zero measurement is updated once, then it is
//+done again everytime after a function, range, aperture time, or resolution
//+change.  This value and !!CNiHp3458a::OffAutoZero!! do the same thing.
//:End Macro

//:Macro CNiHp3458aAdvancedPowerlineFrequency
// Specifies the powerline frequency in hertz.
//+This specifies the A/D converter's reference frequency.
//+
//+
//+Valid Range: 45.0 to 65.0; 360.0 to 440.0 Hz
//+
//+
//+Notes:
//+
//+
//+(1) You can also pass in the constant value !!CNiHp3458a::LineFreq!!.  This
//+value instructs the DMM to measure the line frequency and set the reference
//+frequency to the measured value.
//+
//+
//+(2) When you pass in a value in the range of 360.0 to 440.0, the DMM divides
//+the value by 8.  For example, if you specify 400.0, the DMM sets the
//+reference frequency to 400.0/8 = 50.0 Hz.
//:End Macro

//:Macro CNiHp3458aAdvancedActualRange
// Always returns the actual range the DMM is currently using, even when the DMM
// is auto-ranging.
//:End Macro

//:Macro CNiHp3458aAdvancedDisplayEnable
// Specifies whether to enable the DMM's display.
//+Disabling the display increases measurement speed.
//:End Macro

//:Macro CNiHp3458aAdvancedBeepMode
// Specifies the mode of the DMM's speaker.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::BeepOff!! - Turns off beeping
//+*!!CNiHp3458a::BeepOn!! - Turns on beeping
//+*!!CNiHp3458a::BeepOnce!! - Beeps once now, then return to previous mode
//+(either off or on).
//:End Macro

//:Macro CNiHp3458aAdvancedRatioEnable
// Specifies whether to enable the ratio function.
//+The ratio function instructs the DMM to measure a DC reference voltage
//+applied to the Sense terminals and a signal voltage applied to the Input
//+terminals.  The reading is then computed as Signal/DC-Reference.
//:End Macro

//:Macro CNiHp3458aAdvancedRecallState
// This function recalls a stored state from memory and configures the
// Multimeter to that state.
//+
//+
//+Notes:
//+
//+(1) Do not recall a state that was not first saved with the 
//+!!Advanced.SaveState!! function.
//:End Macro

//:Macro CNiHp3458aAdvancedRecallStateStateName
// Pass the name of the stored state that you want to recall.
//+
//+
//+A state name may contain up to 10 characters.  The name can consist of
//+alphanumeric characters, or an integer in the range "0" - "127".  When using
//+an alphanumeric name, the first character must be an alphabetical letter.
//+Alphanumeric state names must not be the same as Multimeter commands or
//+parameters or the name of a stored subprogram.  The character _ and ? can
//+also be used in an alphanumeric name.
//+
//+
//+When using an integer state name ("0" - "127"), the Multimeter assigns the
//+prefix STATE to the integer when the state is stored.  This differentiates an
//+integer state name from an integer subprogram name.  For example, a state
//+stored with the name "8" will be recorded as "STATE8".  State 0 is reserved
//+for the Multimeter's power-down state.
//:End Macro

//:Macro CNiHp3458aAdvancedSaveState
// This function stores the multimeter's present state and assigns it a name.
//:End Macro

//:Macro CNiHp3458aAdvancedSaveStateStateName
// Pass the name that you want to store the state under.
//+The state can be recalled later using the !!Advanced.RecallState!! function. 
//+
//+
//+A state name may contain up to 10 characters.  The name can consist of
//+alphanumeric characters, or an integer in the range "0" - "127".  When using
//+an alphanumeric name, the first character must be an alphabetical letter.
//+Alphanumeric state names must not be the same as Multimeter commands or
//+parameters or the name of a stored subprogram.  The character _ and ? can
//+also be used in an alphanumeric name.
//+
//+
//+When using an integer state name ("0" - "127"), the Multimeter assigns the
//+prefix STATE to the integer when the state is stored.  This differentiates an
//+integer state name from an integer subprogram name.  For example, a state
//+stored with the name "8" will be recorded as "STATE8".  State 0 is reserved
//+for the Multimeter's power-down state.
//:End Macro

//:Macro CNiHp3458aAdvancedDeleteState
// This function removes a single stored state from memory.
//:End Macro

//:Macro CNiHp3458aAdvancedDeleteStateStateName
// Pass the name of the state that you want to delete from the instrument.
//+
//+
//+A state name may contain up to 10 characters.  The name can consist of
//+alphanumeric characters, or an integer in the range "0" - "127".  When using
//+an alphanumeric name, the first character must be an alphabetical letter.
//+Alphanumeric state names must not be the same as Multimeter commands or
//+parameters or the name of a stored subprogram.  The character _ and ? can
//+also be used in an alphanumeric name.
//+
//+
//+When using an integer state name ("0" - "127"), the Multimeter assigns the
//+prefix STATE to the integer when the state is stored.  This differentiates an
//+integer state name from an integer subprogram name.  For example, a state
//+stored with the name "8" will be recorded as "STATE8".  State 0 is reserved
//+for the Multimeter's power-down state.
//:End Macro

//:Macro CNiHp3458aAdvancedDeleteStateMemory
// This function clears all stored states from the instrument's memory.
//+
//+
//+Notes:
//+
//+(1) This function also clears all subprograms stored in the
//+instrument.
//:End Macro

//:Macro CNiHp3458aFrequency
// Additional settings for taking frequency and period measurements.
//+
//+These settings affect the behavior of the instrument only if the
//+!!Function!! property is set to a frequency or period measurement.
//:End Macro

//:Macro CNiHp3458aFrequencyVoltageRange
// The expected maximum value of the input signal for frequency and period
// measurements in volts RMS.
//:End Macro

//:Macro CNiHp3458aFrequencySource
// Specifies the type of signal to be used as the input signal for frequency or
// period measurement functions.
//+This property affects the DMM's functionality only when the !!.Function!! is
//+set to !!CNiHp3458a::FrequencyFunction!! or !!CNiHp3458a::PeriodFunction!!.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::VoltsAcFunction!! - AC volts
//+*!!CNiHp3458a::VoltsAcPlusDcFunction!! - AC plus DC volts
//+*!!CNiHp3458a::CurrentAcFunction!! - AC current
//+*!!CNiHp3458a::CurrentAcPlusDcFunction!! - AC plus DC current
//:End Macro

//:Macro CNiHp3458aMeasurement
// Functions for acquiring and retrieving measurements.
//:End Macro

//:Macro CNiHp3458aMeasurementRead
// This function initiates a measurement, waits until the DMM has returned to
// the Idle state, and returns the measured value.
//+
//+
//+Notes:
//+
//+(1) After this function executes, the Reading parameter contains 
//+an actual reading or a value indicating that an over-range condition
//+occurred.
//+
//+(2) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//:End Macro

//:Macro CNiHp3458aMeasurementRead1
// Pass the maximum length of time in which to allow the read operation to
// complete.
//+Express this value in milliseconds.  
//+
//+
//+If the operation does not complete within this time interval, the function
//+throws an exception.  When this occurs,
//+you can call !!Measurement.Abort!! to cancel the read operation and return
//+the instrument to the Idle state.  
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::InfiniteMaxTime!!             
//+*!!CNiHp3458a::ImmediateMaxTime!! 
//+
//+
//+Notes:
//+
//+
//+(1) The Maximum Time parameter affects only this function.  It has no effect
//+on other timeout parameters or properties.
//:End Macro

//:Macro CNiHp3458aMeasurementFetch
// This function returns the value from a previously initiated measurement.
//+
//+
//+You must first call the !!Measurement.Initiate!! function to initiate a
//+measurement before calling this function.
//+
//+
//+Notes:
//+
//+
//+(1) After this function executes, the Reading parameter contains  an actual
//+reading or a value indicating that an over-range condition occurred.
//+
//+(2) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+(3) This function does not check the instrument status.   Typically, you call
//+this function only in a sequence of calls to other low-level driver
//+functions.  The sequence performs one operation.  You use the low-level
//+functions to optimize one or more aspects of interaction with the instrument.
//+ If you want to check the instrument status, call the !!Utility.ErrorQuery!!
//+function at the conclusion of the sequence.
//:End Macro

//:Macro CNiHp3458aMeasurementFetch1
// Pass the maximum length of time in which to allow the fetch operation to
// complete.
//+Express this value in milliseconds.  
//+
//+
//+If the operation does not complete within this time interval, the function
//+throws an exception.  When this occurs,
//+you can call !!Measurement.Abort!! to cancel the fetch operation and return
//+the instrument to the Idle state.  
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::InfiniteMaxTime!!             
//+*!!CNiHp3458a::ImmediateMaxTime!! 
//+
//+
//+Notes:
//+
//+
//+(1) The Maximum Time parameter affects only this function.  It has no effect
//+on other timeout parameters or properties.
//:End Macro

//:Macro CNiHp3458aMeasurementAbort
// This function aborts a previously initiated measurement and returns the DMM
// to the Idle state.
//+
//+
//+Notes:
//+
//+(1) This function does not check the instrument status.  
//+Typically, you call this function only in a sequence of calls to other
//+low-level driver functions.  The sequence performs one operation.  You use
//+the low-level functions to optimize one or more aspects of interaction with
//+the instrument.  If you want to check the instrument status, call the
//+!!Utility.ErrorQuery!! function at the conclusion of the sequence.
//:End Macro

//:Macro CNiHp3458aMeasurementInitiate
// This function initiates a measurement.
//+After you call this function, the DMM leaves the Idle state and waits for a
//+trigger.
//+
//+
//+Notes:
//+
//+
//+(1) This function does not check the instrument status.   Typically, you call
//+this function only in a sequence of calls to other low-level driver
//+functions.  The sequence performs one operation.  You use the low-level
//+functions to optimize one or more aspects of interaction with the instrument.
//+ If you want to check the instrument status, call the !!Utility.ErrorQuery!!
//+function at the conclusion of the sequence.
//:End Macro

//:Macro CNiHp3458aMeasurementIsOverRange
// This function takes a measurement value that you obtain from one of the
// Measure, Read, or Fetch functions and determines if the value is a valid
// measurement value or a value indicating an over-range condition occurred.
//+
//+
//+Notes:
//+
//+(1) If an over-range condition occurs, the measurement value
//+contains an IEEE defined NaN (Not a Number) value indicating that an
//+over-range occurred.
//+
//+(2) This function does not check the instrument status.
//:End Macro

//:Macro CNiHp3458aMeasurementIsOverRange1
// Pass the measurement value that you obtain from one of the Measure, Read, or
// Fetch functions.
//+The driver tests this value to determine if the value is a valid measurement
//+value or a value indicating an over-range condition occurred.  
//+
//+
//+Notes:
//+
//+
//+(1) If an over-range condition occurs, the measurement value contains an IEEE
//+defined NaN (Not a Number) value indicating that an over-range occurred.
//:End Macro

//:Macro CNiHp3458aMeasurementReadMultiPoint
// This function initiates the measurement, waits for the DMM to return to the
// Idle state, and returns an array of measured values.
//+The number of measurements the DMM takes is determined by the values you
//+specify for the Trigger Count and Sample Count parameters of the
//+!!Trigger.MultiPoint.Configure!! function.
//+
//+
//+Notes:
//+
//+
//+(1) After this function executes, each element in the Reading Array parameter
//+is an actual reading or a value indicating that an over-range condition
//+occurred.
//+
//+(2) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//:End Macro

//:Macro CNiHp3458aMeasurementReadMultiPoint1
// Pass the maximum length of time in which to allow the multi-point read
// operation to complete.
//+Express this value in milliseconds.  
//+
//+
//+If the operation does not complete within this time interval, the function
//+throws an exception.  When this occurs, you can call !!Measurement.Abort!!
//+to cancel the multi-point read operation and return the instrument to the
//+Idle state.  
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::InfiniteMaxTime!!             
//+*!!CNiHp3458a::ImmediateMaxTime!! 
//+
//+
//+Notes:
//+
//+
//+(1) The Maximum Time parameter affects only this function.  It has no effect
//+on other timeout parameters or properties.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchMultiPoint
// This function returns an array of values from a previously initiated
// multi-point measurement.
//+The number of measurements the DMM takes is determined by the values you
//+specify for the Trigger Count and Sample Count parameters of the
//+!!Trigger.MultiPoint.Configure!! function.
//+
//+
//+You must first call the !!Measurement.Initiate!! function to initiate a
//+measurement before calling this function.
//+
//+
//+Notes:
//+
//+
//+(1) After this function executes, each element in the Reading Array parameter
//+is an actual reading or a value indicating that an over-range condition
//+occurred.
//+
//+(2) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+(3) This function does not check the instrument status.   Typically, you call
//+this function only in a sequence of calls to other low-level driver
//+functions.  The sequence performs one operation.  You use the low-level
//+functions to optimize one or more aspects of interaction with the instrument.
//+ If you want to check the instrument status, call the !!Utility.ErrorQuery!!
//+function at the conclusion of the sequence.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchMultiPoint1
// Pass the maximum length of time in which to allow the multi-point fetch
// operation to complete.
//+Express this value in milliseconds.  
//+
//+
//+If the operation does not complete within this time interval, the function
//+throws an exception.  When this occurs, you can call !!Measurement.Abort!!
//+to cancel the multi-point fetch operation and return the instrument to the
//+Idle state.  
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::InfiniteMaxTime!!             
//+*!!CNiHp3458a::ImmediateMaxTime!! 
//+         
//+
//+Notes:
//+
//+
//+(1) The Maximum Time parameter affects only this function.  It has no effect
//+on other timeout parameters or properties.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStats
// This function returns the result that is currently in the STAT result math
// registers.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStatsSmallestReading
// Returns the smallest reading in the STAT math operation.
//+The value you specify for the Measurement Function parameter of the
//+!!.Configure!! function determines the units of this parameter as shown in
//+the following table.
//+
//+
//+
//+!  DC Volts                   - volts
//+!  AC Volts                   - volts
//+!  DC Current                 - amperes
//+!  AC Current                 - amperes
//+!  2-Wire Resistance          - ohms
//+!  4-Wire Resistance          - ohms
//+!  AC plus DC Volts           - volts
//+!  AC plus DC Current         - amperes
//+!  Frequency                  - hertz
//+!  Period                     - seconds
//+!  AC Volts (Random)          - volts
//+!  AC Volts (Sync)            - volts
//+!  AC plus DC Volts (Random)  - volts
//+!  AC plus DC Volts (Sync)    - volts
//+!  AC Coupled Direct-Sampling - volts
//+!  DC Coupled Direct-Sampling - volts
//+!  AC Coupled Sub-Sampling    - volts 
//+!  DC Coupled Sub-Sampling    - volts
//+
//+
//+Notes:
//+
//+
//+(1) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+(2) Enabling any of the math operations may affect the units of the
//+measurement.
//+
//+(3) Enabling the ratio function may affect the units of the measurement.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStatsLargestReading
// Returns the largest reading in the STAT math operation.
//+The value you specify for the Measurement Function parameter of the
//+!!.Configure!! function determines the units of this parameter as shown in
//+the following table.
//+
//+
//+!  DC Volts                   - volts
//+!  AC Volts                   - volts
//+!  DC Current                 - amperes
//+!  AC Current                 - amperes
//+!  2-Wire Resistance          - ohms
//+!  4-Wire Resistance          - ohms
//+!  AC plus DC Volts           - volts
//+!  AC plus DC Current         - amperes
//+!  Frequency                  - hertz
//+!  Period                     - seconds
//+!  AC Volts (Random)          - volts
//+!  AC Volts (Sync)            - volts
//+!  AC plus DC Volts (Random)  - volts
//+!  AC plus DC Volts (Sync)    - volts
//+!  AC Coupled Direct-Sampling - volts
//+!  DC Coupled Direct-Sampling - volts
//+!  AC Coupled Sub-Sampling    - volts 
//+!  DC Coupled Sub-Sampling    - volts
//+
//+
//+Notes:
//+
//+
//+(1) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+(2) Enabling any of the math operations may affect the units of the
//+measurement.
//+
//+(3) Enabling the ratio function may affect the units of the measurement.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStatsAverage
// Returns the average of all readings in the STAT math operation.
//+The value you specify for the Measurement Function parameter of the
//+!!.Configure!! function determines the units of this parameter as shown in
//+the following table.
//+
//+
//+!  DC Volts                   - volts
//+!  AC Volts                   - volts
//+!  DC Current                 - amperes
//+!  AC Current                 - amperes
//+!  2-Wire Resistance          - ohms
//+!  4-Wire Resistance          - ohms
//+!  AC plus DC Volts           - volts
//+!  AC plus DC Current         - amperes
//+!  Frequency                  - hertz
//+!  Period                     - seconds
//+!  AC Volts (Random)          - volts
//+!  AC Volts (Sync)            - volts
//+!  AC plus DC Volts (Random)  - volts
//+!  AC plus DC Volts (Sync)    - volts
//+!  AC Coupled Direct-Sampling - volts
//+!  DC Coupled Direct-Sampling - volts
//+!  AC Coupled Sub-Sampling    - volts 
//+!  DC Coupled Sub-Sampling    - volts
//+
//+
//+Notes:
//+
//+
//+(1) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+(2) Enabling any of the math operations may affect the units of the
//+measurement.
//+
//+(3) Enabling the ratio function may affect the units of the measurement.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStatsStandardDeviation
// Returns the standard deviation of all readings in the STAT math operation.
//+The value you specify for the Measurement Function parameter of the
//+!!.Configure!! function determines the units of this parameter as shown in
//+the following table.
//+
//+
//+!  DC Volts                   - volts
//+!  AC Volts                   - volts
//+!  DC Current                 - amperes
//+!  AC Current                 - amperes
//+!  2-Wire Resistance          - ohms
//+!  4-Wire Resistance          - ohms
//+!  AC plus DC Volts           - volts
//+!  AC plus DC Current         - amperes
//+!  Frequency                  - hertz
//+!  Period                     - seconds
//+!  AC Volts (Random)          - volts
//+!  AC Volts (Sync)            - volts
//+!  AC plus DC Volts (Random)  - volts
//+!  AC plus DC Volts (Sync)    - volts
//+!  AC Coupled Direct-Sampling - volts
//+!  DC Coupled Direct-Sampling - volts
//+!  AC Coupled Sub-Sampling    - volts 
//+!  DC Coupled Sub-Sampling    - volts
//+
//+
//+Notes:
//+
//+
//+(1) You can test the measurement value for over-range with the
//+!!Measurement.IsOverRange!! function.
//+
//+
//+(2) Enabling any of the math operations may affect the units of the
//+measurement.
//+
//+
//+(3) Enabling the ratio function may affect the units of the measurement.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchStatsNumberofReadings
// Returns the total number of readings considered in the STAT math operation.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchPassFail
// This function returns the result that is currently in the PFAIL result math
// register.
//:End Macro

//:Macro CNiHp3458aMeasurementFetchPassFailNumberofReadings
// Returns the number of reading that passed PFAIL before a failure was
// encountered.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPoint
// Additional settings for taking multiple measurements on a trigger event.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointMeasurementCompleteDestination
// After each measurement, the DMM generates a measurement-complete signal.
//+This properties specifies the destination of the measurement-complete signal.
//+ This signal is commonly referred to as Voltmeter Complete.
//+
//+
//+Notes:
//+
//+(1) This property works by calling the !!Trigger.External.OutputEvent!!
//+property.  See that property for more information.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::NoneDest!! - The DMM does not send the measurement-complete
//+signal.
//+*!!CNiHp3458a::ExternalDest!! - The DMM sends the measurement-complete signal
//+on the external trigger line.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointCount
// Specifies the number of triggers the DMM accepts before it returns to the
// idle state.
//+
//+    
//+Valid Range:  1 
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointSampleCount
// Specifies the number of measurements the DMM takes each time it receives a
// trigger.
//+
//+    
//+    Valid Range:  1 - 16777215
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointSampleInterval
// Specifies the interval between samples in seconds.
//+This property affects instrument operation only when the
//+!!Trigger.MultiPoint.SampleCount!! property is greater than 1 and the
//+!!Trigger.MultiPoint.SampleTrigger!! property is set to
//+!!CNiHp3458a::IntervalSampleTrigger!!.  In this case, the DMM waits between
//+measurements for the length the time you specify with this property.
//+
//+   
//+    Valid Range:  1e-9 - 6e3 seconds
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointSampleTrigger
// Specifies the sample trigger source.
//+This property affects instrument operation only when the
//+!!Trigger.MultiPoint.SampleCount!! property is greater than 1.
//+
//+When the DMM takes a measurement and the !!Trigger.MultiPoint.SampleCount!!
//+property is greater than 1, the DMM does not take the next measurement until
//+the event you specify with this property occurs.
//+
//+    When you set this property to !!CNiHp3458a::ImmediateSampleTrigger!!, the
//+DMM does not wait for a trigger of any kind between measurements.  When you
//+set this property to !!CNiHp3458a::ExternalDest!!, the DMM waits for a
//+trigger on the external trigger input before it takes the next measurement.  
//+ When you set this property to !!CNiHp3458a::IntervalSampleTrigger!!, the DMM
//+waits the length of time you specify with the
//+!!Trigger.MultiPoint.SampleInterval!! property before it takes the next
//+measurement.  When you set this property to !!CNiHp3458a::Level!! the DMM
//+waits for the input voltage to cross the specified value in
//+!!Trigger.Level.TriggerVoltage!! with the slope specified in
//+!!Trigger.Level.TriggerSlope!!.  When you set this property to
//+!!CNiHp3458a::Line!! the DMM triggers when the power line voltage crosses
//+zero volts.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ImmediateSampleTrigger!! - The DMM does not wait for a trigger
//+of any kind between measurements.
//+*!!CNiHp3458a::ExternalDest!! 
//+*!!CNiHp3458a::IntervalSampleTrigger!! - The DMM waits between measurements
//+for the length of time you specify with the !!Trigger.MultiPoint.SampleInterval!!
//+property.
//+*!!CNiHp3458a::Level!! 
//+*!!CNiHp3458a::Line!! 
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointConfigure
// This function configures the properties for multi-point measurements.
//+These properties include the trigger count, sample count, sample trigger and
//+sample interval.
//+
//+
//+Notes:
//+
//+
//+(1) This function cannot be used when the DMM is set to the AC Coupled
//+Sub-Sampling or DC Coupled Sub-Sampling measurement function.  Use instead
//+the function !!Trigger.SubSampling.Configure!!.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointConfigure1
// Pass the number of triggers you want the DMM to receive before returning to
// the Idle state.
//+The driver sets the !!Trigger.MultiPoint.Count!! property to this value.
//+
//+
//+Valid Range:  1 - 2560
//+
//+
//+Notes:
//+
//+
//+(1) If you have the Extended Reading Memory option installed, then the valid
//+range is then increased to 1 - 18944.
//+
//+
//+(2) This value times the value in Sample Count parameter cannot be greater
//+then 2560.  If you have the Extended Reading Memory option installed, then
//+this value times the value in Sample Count parameter cannot be greater then
//+18944.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointConfigure2
// Pass the number of measurements you want the DMM to take each time it
// receives a trigger.
//+The driver sets the !!Trigger.MultiPoint.SampleCount!! property to this
//+value. 
//+
//+
//+Valid Range:  1 - 2560
//+
//+
//+Notes:
//+
//+
//+(1) If you have the Extended Reading Memory option installed, then the valid
//+range is then increased to 1 - 18944.
//+
//+
//+(2) This value times the value in Trigger Count parameter cannot be greater
//+then 2560.  If you have the Extended Reading Memory option installed, then
//+this value times the value in Trigger Count parameter cannot be greater then
//+18944.
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointConfigure3
// Pass the type of sample trigger you want to use.
//+The driver sets the !!Trigger.MultiPoint.SampleTrigger!! property to this
//+value. 
//+
//+
//+When the DMM takes a measurement and the Sample Count parameter is greater
//+than 1, the DMM does not take the next measurement until the event you
//+specify in the Sample Trigger parameter occurs.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ImmediateSampleTrigger!! - Immediate
//+*!!CNiHp3458a::ExternalDest!!  - External  
//+*!!CNiHp3458a::IntervalSampleTrigger!!  - Interval
//+*!!CNiHp3458a::Level!!     - Level
//+*!!CNiHp3458a::Line!!      - Line
//:End Macro

//:Macro CNiHp3458aTriggerMultiPointConfigure4
// Pass the length of time you want the DMM to wait between samples.
//+Express this value in seconds.  The driver sets the
//+!!Trigger.MultiPoint.SampleInterval!! property to this value. 
//+
//+
//+If the Sample Count parameter is greater than 1 and the Sample Trigger
//+parameter is set to !!CNiHp3458a::IntervalSampleTrigger!!, the DMM waits
//+between measurements for the length of time you specify in this parameter.
//+
//+
//+Valid Range: 10.0E-9 - 6000.0 (seconds)
//:End Macro

//:Macro CNiHp3458aTrigger
// Additional settings for taking measurements after a trigger event occurs.
//:End Macro

//:Macro CNiHp3458aTriggerSlope
// Specifies the polarity of the external trigger signal.
//+This property can only be set to HP3458A_VAL_NEG.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::Negative!!
//:End Macro

//:Macro CNiHp3458aTriggerSource
// Specifies the trigger source.
//+After you call either the !!Measurement.Read!! or the
//+!!Measurement.Initiate!! function, the DMM waits for the trigger you specify
//+with this property.  After it receives the trigger, the DMM waits the length
//+of time you specify with the !!Trigger.Delay!! property.  The DMM then takes
//+a measurement.  When you set this property to !!CNiHp3458a::Level!! the DMM
//+waits for the input voltage to cross the specified value in
//+!!Trigger.Level.TriggerVoltage!! with the slope specified in
//+!!Trigger.Level.TriggerSlope!!.  When you set this property to
//+!!CNiHp3458a::Line!! the DMM triggers when the power line voltage crosses
//+zero volts.
//+
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ImmediateSampleTrigger!! - The DMM does not wait for a trigger
//+of any kind.
//+*!!CNiHp3458a::ExternalDest!! - The DMM waits for a trigger on the external
//+trigger input.
//+*!!CNiHp3458a::Level!! - The DMM waits for the input voltage to cross a
//+specified value with a specified slope.
//+*!!CNiHp3458a::Line!! - The DMM waits until the power line voltage crosses
//+zero volts.
//:End Macro

//:Macro CNiHp3458aTriggerDelay
// Specifies length of time the DMM waits after it receives the trigger and
// before it takes a measurement.
//+
//+
//+Valid Range:  10.0E-6 to 6000.0 seconds
//:End Macro

//:Macro CNiHp3458aTriggerConfigure
// This function configures the common DMM trigger properties.
//+These properties include the trigger source and trigger delay.
//+
//+
//+Notes:
//+
//+
//+(1) This function cannot be used when the DMM is set to the AC Coupled
//+Sub-Sampling or DC Coupled Sub-Sampling measurement function.  Use instead
//+the function !!Trigger.SubSampling.Configure!!.
//:End Macro

//:Macro CNiHp3458aTriggerConfigure1
// Specify the trigger source you want to use.
//+The driver sets the
//+!!Trigger.Source!! property to this value.
//+
//+
//+After you call either the !!Measurement.Read!! or the
//+!!Measurement.Initiate!! function, the DMM waits for the trigger you specify
//+in this parameter.  After it receives the trigger, the DMM waits the length
//+of time you specify in the Trigger Delay parameter.  The DMM then takes a
//+measurement.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::ImmediateSampleTrigger!!    - Immediate 
//+*!!CNiHp3458a::ExternalDest!!     - External
//+*!!CNiHp3458a::Level!!        - Level
//+*!!CNiHp3458a::Line!!         - Line
//+
//+
//+Notes:
//+
//+
//+(1) !!CNiHp3458a::ImmediateSampleTrigger!! - The DMM does not wait
//+for a trigger of any kind.
//+
//+(2) !!CNiHp3458a::ExternalDest!! - The DMM waits for a
//+trigger on the external trigger input.
//+
//+(3) !!CNiHp3458a::Level!! - The DMM triggers when the input signal reaches
//+the voltage specified by the !!Trigger.Level.TriggerVoltage!! property on the
//+slope specified by !!Trigger.Level.TriggerSlope!! property.
//+
//+(4) !!CNiHp3458a::Line!! - The DMM triggers on a zero crossing of the AC line
//+voltage.
//:End Macro

//:Macro CNiHp3458aTriggerConfigure2
// Pass the value you want to use for the trigger delay.
//+Express this value in seconds.  The driver sets the !!Trigger.Delay!!
//+property to this value. 
//+
//+
//+The trigger delay specifies the length of time the DMM waits after it
//+receives the trigger and before it takes a measurement.
//+
//+
//+Valid Range:  1.0E-7 - 6000.0 (seconds)
//:End Macro

//:Macro CNiHp3458aFunction
// Specifies the measurement function.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::VoltsDcFunction!! - DC Volts
//+*!!CNiHp3458a::VoltsAcFunction!! - AC Volts (analog RMS conversion)
//+*!!CNiHp3458a::CurrentDcFunction!! - DC Current
//+*!!CNiHp3458a::CurrentAcFunction!! - AC Current
//+*!!CNiHp3458a::Resistance2WireFunction!! - 2 Wire Resistance
//+*!!CNiHp3458a::Resistance4WireFunction!! - 4 Wire Resistance
//+*!!CNiHp3458a::VoltsAcPlusDcFunction!! - AC + DC Volts (analog RMS
//+conversion)
//+*!!CNiHp3458a::CurrentAcPlusDcFunction!! - AC + DC Current
//+*!!CNiHp3458a::FrequencyFunction!! - Frequency.  Use the !!Frequency.Source!!
//+property to specify the type of signal to be used as the input signal.
//+*!!CNiHp3458a::PeriodFunction!! - Period.  Use the !!Frequency.Source!!
//+property to specify the type of signal to be used as the input signal.
//+*!!CNiHp3458a::AcVoltsRndm!! - AC Volts (random sampling conversion)
//+*!!CNiHp3458a::AcPlusDcVoltsRndm!! - AC + DC Volts (random sampling
//+conversion)
//+*!!CNiHp3458a::AcVoltsSync!! - AC Volts (synchronous sampling conversion)
//+*!!CNiHp3458a::AcPlusDcVoltsSync!! - AC + DC Volts (synchronous sampling
//+conversion)
//+*!!CNiHp3458a::AcCplDirect!! - AC coupled direct sampling.  This function
//+measures only the AC component of the input waveform.
//+*!!CNiHp3458a::DcCplDirect!! - DC coupled direct sampling.  This function
//+measures the AC and DC components of the input waveform.
//+*!!CNiHp3458a::AcCplSub!! - AC coupled sub-sampling.  This function measures
//+only the AC component of the input waveform.
//+*!!CNiHp3458a::DcCplSub!! - DC coupled sub-sampling.  This function measures
//+the AC and DC components of the input waveform.
//:End Macro

//:Macro CNiHp3458aRange
// Specifies the measurement range.
//+You use positive values to represent the absolute value of the maximum
//+expected measurement.  The value is in units appropriate for the current
//+value of the !!.Function!! property.  For example, when you set the
//+!!.Function!! property to !!CNiHp3458a::VoltsDcFunction!!, the units are
//+volts.  For example, setting this property to 10.0 configures the DMM to
//+measure DC voltages from -10.0 to +10.0 volts.
//+
//+
//+Negative values are reserved for controlling the DMM's auto-ranging
//+capability.
//+
//+*!!CNiHp3458a::OnAutoRange!! (-1.0) - Configures the DMM to calculate the
//+range before each measurement automatically.
//+*!!CNiHp3458a::OffAutoRange!! (-2.0) - Disables auto-ranging.  The DMM sets
//+the range to the value it most recently calculated.
//+*!!CNiHp3458a::AutoRangeOnce!! (-3.0) - Configures the DMM to calculate the
//+range before the next measurement.  The DMM uses this range value for all
//+subsequent measurements.
//+    
//+
//+Valid Manual Range:  The valid manual range depends on the measurement
//+function you select with the !!.Function!! property:
//+
//+!DC Volts:                   0.1 to 1000.0 volts
//+!AC Volts:                   0.01 to 1000.0 volts
//+!DC Current:                 0.0000001 to 1.0 amperes
//+!AC Current:                 0.0001 to 1.0 amperes
//+!2-Wire Resistance:          10.0 to 1.0E9 ohms
//+!4-Wire Resistance:          10.0 to 1.0E9 ohms
//+!AC plus DC Volts:           0.01 to 1000.0 volts
//+!AC plus DC Current:         0.0001 to 1.0 amperes
//+!Frequency:                  ** See Notes (1) below
//+!Period:                     ** See Notes (1) below
//+!AC Volts (Random):          0.01 to 1000.0 volts
//+!AC Volts (Sync):            0.01 to 1000.0 volts
//+!AC plus DC Volts (Random):  0.01 to 1000.0 volts
//+!AC plus DC Volts (Sync):    0.01 to 1000.0 volts
//+!AC Coupled Direct-Sampling: 0.01 to 1000.0 volts
//+!DC Coupled Direct-Sampling: 0.01 to 1000.0 volts
//+!AC Coupled Sub-Sampling:    0.01 to 1000.0 volts
//+!DC Coupled Sub-Sampling:    0.01 to 1000.0 volts
//+
//+
//+Notes:
//+
//+
//+(1) The value you pass in is coerced to the lowest multiple of 10 value that
//+can handle the specified value.  For example if you pass in the value 15.0,
//+it is coerced to 100.0.
//+
//+
//+(2) For the Frequency and Period measurement functions, this property
//+determines the voltage or current threshold.  The valid manual range depends
//+on the frequency source you are set to.  The frequency source is specified by
//+the !!Frequency.Source!! property.  For example, if the frequency source is
//+set to AC Volts, the valid manual range is the same as the AC Volts
//+measurement function's.
//+
//+
//+(3) The AC Coupled Direct-Sampling, DC Coupled Direct-Sampling, AC Coupled
//+Sub-Sampling, and DC Coupled Sub-Sampling measurement functions do not
//+support !!CNiHp3458a::AutoRangeOnce!!, !!CNiHp3458a::OffAutoRange!!, or
//+!!CNiHp3458a::OnAutoRange!!. 
//+
//+
//+(4) Setting this parameter to !!CNiHp3458a::AutoRangeOnce!! configures the
//+DMM to auto-range once, turn auto-range off, and then remain at the current
//+maximum range.
//+
//+
//+(5) Setting this parameter to !!CNiHp3458a::OffAutoRange!! configures the DMM
//+to stop auto-ranging and keep the range fixed at the current maximum range. 
//+
//+
//+(6) After you set this property to !!CNiHp3458a::OffAutoRange!! or
//+!!CNiHp3458a::AutoRangeOnce!!, further queries of this property return the
//+actual range.  When you set this property to !!CNiHp3458a::OnAutoRange!!, you
//+can obtain the actual range the DMM is currently using by getting the value
//+of the !!Advanced.ActualRange!! property.
//:End Macro

//:Macro CNiHp3458aResolution
// Specifies the  measurement resolution in absolute units.
//+
//+
//+Setting this parameter to lower values increases the measurement accuracy. 
//+Setting this parameter to higher values increases the measurement speed.     
//+
//+
//+The valid range depends on the current measurement function and the current
//+measurement range that you select with the !!.Function!! and the !!.Range!!
//+properties.
//:End Macro

//:Macro CNiHp3458aIdQueryResponse
// Returns the ID Query response string.
//+The instrument driver gets the value of this property when you pass !!true!!
//+for the ID Query parameter to the constructor.
//:End Macro

//:Macro CNiHp3458aConfigure
// This function configures the common properties of the DMM.
//+These properties include the measurement function, maximum range, and the
//+absolute resolution.
//:End Macro

//:Macro CNiHp3458aConfigure1
// Pass the measurement function you want the DMM to perform.
//+The driver sets the !!.Function!! property to this value. 
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::VoltsDcFunction!!              - DC Volts
//+*!!CNiHp3458a::VoltsAcFunction!!              - AC Volts (Analog)
//+*!!CNiHp3458a::CurrentDcFunction!!            - DC Current
//+*!!CNiHp3458a::CurrentAcFunction!!            - AC Current
//+*!!CNiHp3458a::Resistance2WireFunction!!      - 2-Wire Resistance
//+*!!CNiHp3458a::Resistance4WireFunction!!      - 4-Wire Resistance
//+*!!CNiHp3458a::VoltsAcPlusDcFunction!!        - AC plus DC Volts (Analog)
//+*!!CNiHp3458a::CurrentAcPlusDcFunction!!      - AC plus DC Current
//+*!!CNiHp3458a::FrequencyFunction!!            - Frequency
//+*!!CNiHp3458a::PeriodFunction!!               - Period
//+*!!CNiHp3458a::AcVoltsRndm!!                  - AC Volts (Random)
//+*!!CNiHp3458a::AcVoltsSync!!                  - AC Volts (Sync)
//+*!!CNiHp3458a::AcPlusDcVoltsRndm!!   - AC plus DC Volts (Random)
//+*!!CNiHp3458a::AcPlusDcVoltsSync!!   - AC plus DC Volts (Sync)
//+*!!CNiHp3458a::AcCplDirect!!         - AC Coupled Direct-Sampling
//+*!!CNiHp3458a::DcCplDirect!!         - DC Coupled Direct-Sampling
//+*!!CNiHp3458a::AcCplSub!!            - AC Coupled Sub-Sampling
//+*!!CNiHp3458a::DcCplSub!!            - DC Coupled Sub-Sampling
//+
//+
//+Notes:
//+
//+
//+(1) The AC Volts and AC plus DC Volts measurement functions have 3 types of
//+RMS conversion technique: analog, random sampling, or synchronous sampling. 
//+Analog is the most common used.
//+
//+
//+(2) For the Frequency and Period measurement functions, use the
//+!!Frequency.Source!! property to specify the type of signal to be used as the
//+input signal.
//+
//+
//+(3) The AC Coupled Direct-Sampling and AC Coupled Sub-Sampling measurement
//+functions measure only the AC component of the input waveform.
//+
//+
//+(4) The DC Coupled Direct-Sampling and DC Coupled Sub-Sampling measurement
//+functions measure the combined AC and DC components of the input waveform.
//+
//+
//+(5) The AC Coupled Sub-Sampling and DC Coupled Sub-Sampling measurement
//+functions use a completely different trigger model from the other measurement
//+functions.  Use the function !!Trigger.SubSampling.Configure!! to configure
//+the trigger when you are in the AC Coupled Sub-Sampling or DC Coupled
//+Sub-Sampling measurement functions.
//:End Macro

//:Macro CNiHp3458aConfigure2
// Pass the measurement range you want to use.
//+The driver sets the !!.Range!! property to this value.  
//+
//+
//+Use positive values to represent the absolute value of the maximum expected
//+measurement.  The value must be in units appropriate for the Measurement
//+Function.  For example, when you set the Measurement Function to
//+!!CNiHp3458a::VoltsDcFunction!!, you must specify the Range in volts. 
//+Setting this parameter to 10.0 configures the DMM to measure DC voltages from
//+-10.0 to +10.0 volts.
//+
//+
//+The driver reserves special negative values for controlling the DMM's
//+auto-ranging capability.
//+
//+
//+Valid Values:
//+
//+*!!CNiHp3458a::AutoRangeOnce!! - Auto-range Once
//+*!!CNiHp3458a::OffAutoRange!!  - Auto-range Off
//+*!!CNiHp3458a::OnAutoRange!!   - Auto-range On
//+
//+
//+Valid Manual Range:  The valid manual range depends on the value you pass for
//+the Measurement Function parameter as shown below
//+
//+
//+!DC Volts                   - 0.1 to 1000.0 volts
//+!AC Volts                   - 0.01 to 1000.0 volts
//+!DC Current                 - 0.0000001 to 1.0 amperes
//+!AC Current                 - 0.0001 to 1.0 amperes
//+!2-Wire Resistance          - 10.0 to 1.0E9 ohms
//+!4-Wire Resistance          - 10.0 to 1.0E9 ohms
//+!AC plus DC Volts           - 0.01 to 1000.0 volts
//+!AC plus DC Current         - 0.0001 to 1.0 amperes
//+!Frequency                  - ** See Notes (1) below
//+!Period                     - ** See Notes (1) below
//+!AC Volts (Random)          - 0.01 to 1000.0 volts
//+!AC Volts (Sync)            - 0.01 to 1000.0 volts
//+!AC plus DC Volts (Random)  - 0.01 to 1000.0 volts
//+!AC plus DC Volts (Sync)    - 0.01 to 1000.0 volts
//+!AC Coupled Direct-Sampling - 0.01 to 1000.0 volts
//+!DC Coupled Direct-Sampling - 0.01 to 1000.0 volts
//+!AC Coupled Sub-Sampling    - 0.01 to 1000.0 volts
//+!DC Coupled Sub-Sampling    - 0.01 to 1000.0 volts
//+
//+
//+Notes:
//+
//+
//+(1) The value you pass in is coerced to the lowest multiple of 10 value that
//+can handle the specified value.  For example if you pass in the value 15.0,
//+it is coerced to 100.0.
//+
//+
//+(2) For the Frequency and Period measurement functions, this property
//+determines the voltage or current threshold.  The valid manual range depends
//+on the frequency source you are set to.  The frequency source is specified by
//+the !!Frequency.Source!! property.  For example, if the frequency source is
//+set to AC Volts, the valid manual range is the same as the AC Volts
//+measurement function's.
//+
//+
//+(3) The AC Coupled Direct-Sampling, DC Coupled Direct-Sampling, AC Coupled
//+Sub-Sampling, and DC Coupled Sub-Sampling measurement functions do not
//+support !!CNiHp3458a::AutoRangeOnce!!, !!CNiHp3458a::OffAutoRange!!, or
//+!!CNiHp3458a::OnAutoRange!!. 
//+
//+
//+(4) Setting this parameter to !!CNiHp3458a::AutoRangeOnce!! configures the
//+DMM to auto-range once, turn auto-range off, and then remain at the current
//+maximum range.
//+
//+
//+(5) Setting this parameter to !!CNiHp3458a::OffAutoRange!! configures the DMM
//+to stop auto-ranging and keep the range fixed at the current maximum range.
//:End Macro

//:Macro CNiHp3458aConfigure3
// Pass your desired measurement resolution in absolute units.
//+The driver sets the !!.Resolution!! property to this value.
//+
//+
//+Setting this parameter to lower values increases the measurement accuracy. 
//+Setting this parameter to higher values increases the measurement speed.     
//+
//+
//+Valid Range:
//+
//+
//+The valid range depends on the current measurement function and the current
//+measurement range that you select with the !!.Function!! and the !!.Range!!
//+properties. The table below shows the minimum and maximum resolution values
//+for each measurement type. The minimum resolution values are based on the
//+maximum possible range for that measurement function. The maximum resolution
//+values are based on the minimum possible range. 
//+
//+
//+!  ---------------------------------------------------------------
//+!  |    Function    | Min Resolution|  Max Resolution   | Unit   |
//+!  ---------------------------------------------------------------
//+!  | AC+DC Volts    |               |                   |        |
//+!  | DC Volts       |               |                   | volts  |
//+!  | AC Volts       |  1.0          |  10.0E-9          | volts  |
//+!  | DC Current     |  0.001        |  1.0E-12          | amps   |
//+!  | AC Current     |  0.01         |  100.0E-12        | amps   |
//+!  | 2-Wire Res     |  1000000      |  10.0E-6          | ohms   |
//+!  | 4-Wire Res     |  1000000      |  0.01             | ohms   |
//+!  ---------------------------------------------------------------
//+
//+
//+Notes:
//+
//+
//+(1) Direct, random, sync, and sub-sampling DC and AC measurements have the
//+same valid resolution as the corresponding AC or DC resolution given in the
//+above table.
//+
//+
//+(2) This parameter is ignored if the 'Range' parameter is set to
//+!!CNiHp3458a::OnAutoRange!!.
//:End Macro

