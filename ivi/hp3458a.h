/****************************************************************************
 *                                  hp3458a                           
 *---------------------------------------------------------------------------
 *  (c) 1998-2015, National Instruments, Corporation.  All Rights Reserved.         
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:    hp3458a.h                                        
 * Purpose:  hp3458a                                       
 *           instrument driver declarations.                                
 *                                                                          
 ****************************************************************************/

#ifndef __hp3458a_HEADER
#define __hp3458a_HEADER

#include <ivi.h>
#include <ividmm.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/
 
#define HP3458A_MAJOR_VERSION                4     /* Instrument driver major version   */
#define HP3458A_MINOR_VERSION                2     /* Instrument driver minor version   */

#define HP3458A_CLASS_SPEC_MAJOR_VERSION     3     /* Class specification major version */
#define HP3458A_CLASS_SPEC_MINOR_VERSION     0     /* Class specification minor version */

#define HP3458A_SUPPORTED_INSTRUMENT_MODELS  "3458A"

#define HP3458A_DRIVER_VENDOR                "National Instruments"

#ifdef _IVI_msvin64_
#define HP3458A_DRIVER_DESCRIPTION           "Hewlett-Packard 3458A Digital Multimeter [Compiled for 64-bit.]"
#else
#define HP3458A_DRIVER_DESCRIPTION           "Hewlett-Packard 3458A Digital Multimeter" 
#endif

#define HP3458A_IO_SESSION_TYPE              "VISA"

/**************************************************************************** 
 *---------------------------- Attribute Defines ---------------------------* 
 ****************************************************************************/

    /*- IVI Inherent Instrument Attributes ---------------------------------*/

        /* User Options */
#define HP3458A_ATTR_RANGE_CHECK                   IVI_ATTR_RANGE_CHECK                    /* ViBoolean */
#define HP3458A_ATTR_QUERY_INSTRUMENT_STATUS       IVI_ATTR_QUERY_INSTR_STATUS             /* ViBoolean */
#define HP3458A_ATTR_CACHE                         IVI_ATTR_CACHE                          /* ViBoolean */
#define HP3458A_ATTR_SIMULATE                      IVI_ATTR_SIMULATE                       /* ViBoolean */
#define HP3458A_ATTR_RECORD_COERCIONS              IVI_ATTR_RECORD_COERCIONS               /* ViBoolean */

        /* Instrument Capabilities */
#define HP3458A_ATTR_CHANNEL_COUNT                 IVI_ATTR_NUM_CHANNELS                   /* ViInt32,  read-only  */
#define HP3458A_ATTR_GROUP_CAPABILITIES            IVI_ATTR_GROUP_CAPABILITIES             /* ViString, read-only */

        /* Driver Information  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_PREFIX        IVI_ATTR_SPECIFIC_DRIVER_PREFIX         /* ViString, read-only  */
#define HP3458A_ATTR_SUPPORTED_INSTRUMENT_MODELS   IVI_ATTR_SUPPORTED_INSTRUMENT_MODELS    /* ViString, read-only  */
#define HP3458A_ATTR_INSTRUMENT_MANUFACTURER       IVI_ATTR_INSTRUMENT_MANUFACTURER        /* ViString, read-only  */
#define HP3458A_ATTR_INSTRUMENT_MODEL              IVI_ATTR_INSTRUMENT_MODEL               /* ViString, read-only  */
#define HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION  IVI_ATTR_INSTRUMENT_FIRMWARE_REVISION   /* ViString, read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_MAJOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_MAJOR_VERSION  /* ViInt32,  read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_MINOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_MINOR_VERSION  /* ViInt32,  read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_REVISION      IVI_ATTR_SPECIFIC_DRIVER_REVISION       /* ViString, read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_VENDOR        IVI_ATTR_SPECIFIC_DRIVER_VENDOR         /* ViString, read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_DESCRIPTION   IVI_ATTR_SPECIFIC_DRIVER_DESCRIPTION    /* ViString, read-only  */
#define HP3458A_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MAJOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MAJOR_VERSION /* ViInt32, read-only */
#define HP3458A_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MINOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MINOR_VERSION /* ViInt32, read-only */
#define HP3458A_ATTR_DRIVER_SETUP                  IVI_ATTR_DRIVER_SETUP
#define HP3458A_ATTR_INTERCHANGE_CHECK             IVI_ATTR_INTERCHANGE_CHECK

        /* Error Info */

        /* Advanced Session Information */
#define HP3458A_ATTR_LOGICAL_NAME                  IVI_ATTR_LOGICAL_NAME                   /* ViString, read-only  */
#define HP3458A_ATTR_IO_RESOURCE_DESCRIPTOR        IVI_ATTR_RESOURCE_DESCRIPTOR            /* ViString, read-only  */
    
    /*- Instrument-Specific Attributes -------------------------------------*/

    /*- Basic Instrument Operation -----------------------------------------*/

#define HP3458A_ATTR_FUNCTION                   IVIDMM_ATTR_FUNCTION             /* ViInt32   */
#define HP3458A_ATTR_RANGE                      IVIDMM_ATTR_RANGE                /* ViReal64  */
#define HP3458A_ATTR_RESOLUTION_ABSOLUTE        IVIDMM_ATTR_RESOLUTION_ABSOLUTE  /* ViReal64  */
#define HP3458A_ATTR_TRIGGER_SOURCE             IVIDMM_ATTR_TRIGGER_SOURCE       /* ViInt32   */
#define HP3458A_ATTR_TRIGGER_DELAY              IVIDMM_ATTR_TRIGGER_DELAY        /* ViReal64  */
                                                                            
    /*- Advanced Triggering ------------------------------------------------*/

#define HP3458A_ATTR_SAMPLE_COUNT               IVIDMM_ATTR_SAMPLE_COUNT         /* ViInt32   */
#define HP3458A_ATTR_SAMPLE_TRIGGER             IVIDMM_ATTR_SAMPLE_TRIGGER       /* ViInt32   */
#define HP3458A_ATTR_SAMPLE_INTERVAL            IVIDMM_ATTR_SAMPLE_INTERVAL      /* ViReal64  */
#define HP3458A_ATTR_TRIGGER_COUNT              IVIDMM_ATTR_TRIGGER_COUNT        /* ViInt32   */
#define HP3458A_ATTR_TRIGGER_SLOPE              IVIDMM_ATTR_TRIGGER_SLOPE        /* ViInt32   */
#define HP3458A_ATTR_MEAS_COMPLETE_DEST         IVIDMM_ATTR_MEAS_COMPLETE_DEST   /* ViInt32   */

    /*- AC Measurments -----------------------------------------------------*/         

#define HP3458A_ATTR_AC_MIN_FREQ                IVIDMM_ATTR_AC_MIN_FREQ          /* ViReal64  */
#define HP3458A_ATTR_AC_MAX_FREQ                IVIDMM_ATTR_AC_MAX_FREQ          /* ViReal64  */

    /*- Frequency Measurments -----------------------------------------------------*/         

#define HP3458A_ATTR_FREQ_VOLTAGE_RANGE         IVIDMM_ATTR_FREQ_VOLTAGE_RANGE

    /*- AutoRange Value ----------------------------------------------------*/

#define HP3458A_ATTR_AUTO_RANGE_VALUE           IVIDMM_ATTR_AUTO_RANGE_VALUE     /* ViReal64, read-only */

    /*- Configuration Information  -----------------------------------------*/

#define HP3458A_ATTR_APERTURE_TIME              IVIDMM_ATTR_APERTURE_TIME        /* ViReal64  */
#define HP3458A_ATTR_APERTURE_TIME_UNITS        IVIDMM_ATTR_APERTURE_TIME_UNITS  /* ViInt32   */

    /*- Trigger Slope  -----------------------------------------------------*/

#define HP3458A_ATTR_TRIGGER_SLOPE              IVIDMM_ATTR_TRIGGER_SLOPE        /* ViInt32   */

    /*- Auto Zero Mode -----------------------------------------------------*/

#define HP3458A_ATTR_AUTO_ZERO                  IVIDMM_ATTR_AUTO_ZERO            /* ViInt32   */

    /*- Powerline Frequency  -----------------------------------------------*/

#define HP3458A_ATTR_POWERLINE_FREQ             IVIDMM_ATTR_POWERLINE_FREQ       /* ViReal64  */

    /*- Miscellaneous  -----------------------------------------------------*/

#define HP3458A_ATTR_ID_QUERY_RESPONSE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 1L)     /* ViString (Read Only) */
#define HP3458A_ATTR_FREQ_SOURCE                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 2L)
#define HP3458A_ATTR_FIXED_INPUT_Z_ENABLE       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 3L)
#define HP3458A_ATTR_OFFSET_COMP_OHMS_ENABLE    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 4L)
#define HP3458A_ATTR_RATIO_ENABLE               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 5L)
#define HP3458A_ATTR_TRIGGER_BUFFER_ENABLE      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 6L)
#define HP3458A_ATTR_DISPLAY_ENABLE             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 7L)
#define HP3458A_ATTR_BEEP_MODE                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 8L)
#define HP3458A_ATTR_EXTERNAL_OUT_EVENT         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 9L)
#define HP3458A_ATTR_EXTERNAL_OUT_POLARITY      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 10L)
#define HP3458A_ATTR_LEVEL_FILTER_ENABLE        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 11L)
#define HP3458A_ATTR_LEVEL_TRIGGER_SLOPE        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 12L)
#define HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 13L)
#define HP3458A_ATTR_LEVEL_TRIGGER_COUPLING     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 14L)
#define HP3458A_ATTR_SYNC_SOURCE                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 15L)
#define HP3458A_ATTR_SYNC_MODE                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 16L)
#define HP3458A_ATTR_REAL_TIME_MATH_A           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 17L)
#define HP3458A_ATTR_REAL_TIME_MATH_B           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 18L)
#define HP3458A_ATTR_POST_PROCESS_MATH_A        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 19L)
#define HP3458A_ATTR_POST_PROCESS_MATH_B        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 20L)
#define HP3458A_ATTR_MATH_REG_DEGREE            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 21L)
#define HP3458A_ATTR_MATH_REG_MAX               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 22L)
#define HP3458A_ATTR_MATH_REG_MIN               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 23L)
#define HP3458A_ATTR_MATH_REG_OFFSET            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 24L)
#define HP3458A_ATTR_MATH_REG_PERCENT           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 25L)
#define HP3458A_ATTR_MATH_REG_DB_REF            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 26L)
#define HP3458A_ATTR_MATH_REG_DBM_REF           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 27L)
#define HP3458A_ATTR_MATH_REG_SCALE             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 28L)
#define HP3458A_ATTR_SWEEP_COUNT                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 29L)
#define HP3458A_ATTR_SWEEP_INTERVAL             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 30L)
  
  
/**************************************************************************** 
 *------------------------ Attribute Value Defines -------------------------* 
 ****************************************************************************/

    /*- Defined values for attribute HP3458A_ATTR_FUNCTION -*/

#define HP3458A_VAL_DC_VOLTS                    IVIDMM_VAL_DC_VOLTS    
#define HP3458A_VAL_AC_VOLTS                    IVIDMM_VAL_AC_VOLTS    
#define HP3458A_VAL_DC_CURRENT                  IVIDMM_VAL_DC_CURRENT  
#define HP3458A_VAL_AC_CURRENT                  IVIDMM_VAL_AC_CURRENT  
#define HP3458A_VAL_2_WIRE_RES                  IVIDMM_VAL_2_WIRE_RES  
#define HP3458A_VAL_4_WIRE_RES                  IVIDMM_VAL_4_WIRE_RES           
#define HP3458A_VAL_FREQ                        IVIDMM_VAL_FREQ                 
#define HP3458A_VAL_PERIOD                      IVIDMM_VAL_PERIOD               
#define HP3458A_VAL_AC_PLUS_DC_VOLTS            IVIDMM_VAL_AC_PLUS_DC_VOLTS     
#define HP3458A_VAL_AC_PLUS_DC_CURRENT          IVIDMM_VAL_AC_PLUS_DC_CURRENT   
#define HP3458A_VAL_AC_VOLTS_RNDM               (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 1L)
#define HP3458A_VAL_AC_VOLTS_SYNC               (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 2L)
#define HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM       (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 3L)
#define HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC       (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 4L)
#define HP3458A_VAL_AC_CPL_DIRECT               (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 5L)
#define HP3458A_VAL_DC_CPL_DIRECT               (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 6L)
#define HP3458A_VAL_AC_CPL_SUB                  (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 7L)
#define HP3458A_VAL_DC_CPL_SUB                  (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 8L)
   
    /*- Defined values for attribute HP3458A_ATTR_RANGE -*/
        
#define HP3458A_VAL_AUTO_RANGE_ON               IVIDMM_VAL_AUTO_RANGE_ON            
#define HP3458A_VAL_AUTO_RANGE_OFF              IVIDMM_VAL_AUTO_RANGE_OFF           
#define HP3458A_VAL_AUTO_RANGE_ONCE             IVIDMM_VAL_AUTO_RANGE_ONCE          

    /*- Defined values for attribute HP3458A_ATTR_TRIGGER_SOURCE -*/

#define HP3458A_VAL_IMMEDIATE                   IVIDMM_VAL_IMMEDIATE
#define HP3458A_VAL_EXTERNAL                    IVIDMM_VAL_EXTERNAL 
#define HP3458A_VAL_LEVEL                       (IVIDMM_VAL_TRIGGER_SOURCE_SPECIFIC_EXT_BASE + 1L)
#define HP3458A_VAL_LINE                        (IVIDMM_VAL_TRIGGER_SOURCE_SPECIFIC_EXT_BASE + 2L)

    /*- Defined values for attribute HP3458A_ATTR_AUTO_ZER0 -*/
    
#define HP3458A_VAL_AUTO_ZERO_OFF               IVIDMM_VAL_AUTO_ZERO_OFF    
#define HP3458A_VAL_AUTO_ZERO_ON                IVIDMM_VAL_AUTO_ZERO_ON     
#define HP3458A_VAL_AUTO_ZERO_ONCE              IVIDMM_VAL_AUTO_ZERO_ONCE   

    /*- Defined values for attribute HP3458A_ATTR_POWERLINE_FREQ -*/
#define HP3458A_VAL_60_HERTZ                    60.0
#define HP3458A_VAL_LINE_FREQ                   -1      

    /*  Defined value for attribute HP3458A_ATTR_SAMPLE_TRIGGER -*/
    
#define HP3458A_VAL_INTERVAL                    IVIDMM_VAL_INTERVAL

    /*- Defined values for attribute HP3458A_ATTR_TRIGGER_SLOPE -*/
    
#define HP3458A_VAL_POSITIVE                         IVIDMM_VAL_POSITIVE  
#define HP3458A_VAL_NEGATIVE                         IVIDMM_VAL_NEGATIVE  

    /*- Defined values for attribute HP3458A_ATTR_SYNC_MODE -*/
    
#define HP3458A_VAL_SYNC_AUTO                   1
#define HP3458A_VAL_SYNC_HOLD                   4

    /*- Defined values for attribute HP3458A_ATTR_BEEP -*/
    
#define HP3458A_VAL_BEEP_OFF                    0
#define HP3458A_VAL_BEEP_ON                     1
#define HP3458A_VAL_BEEP_ONCE                   2
 
    /*- Defined values for attribute HP3458A_ATTR_APERTURE_TIME_UNITS -*/
    
#define HP3458A_VAL_POWER_LINE_CYCLES           IVIDMM_VAL_POWER_LINE_CYCLES

    /*- Defined values for attribute HP3458A_ATTR_MEAS_COMPLETE_DEST -*/
    
#define HP3458A_VAL_NONE                        IVIDMM_VAL_NONE

    /*- Defined values for attribute HP3458A_ATTR_EXTERNAL_OUT_EVENT -*/
    
#define HP3458A_VAL_INPUT_COMPLETE              101
#define HP3458A_VAL_PULSE_ONCE                  102  
#define HP3458A_VAL_APERTURE_WAVEFORM           103
#define HP3458A_VAL_BURST_COMPLETE              104
#define HP3458A_VAL_SRQ_OCCURRED                105
#define HP3458A_VAL_MEAS_COMPLETE               106

    /*- Defined values for attribute HP3458A_ATTR_LEVEL_TRIGGER_COUPLING -*/

#define HP3458A_VAL_DC                          1      
#define HP3458A_VAL_AC                          2    

    /*- Defined values for attribute HP3458A_ATTR_REAL_TIME_MATH_A,
                                     HP3458A_ATTR_REAL_TIME_MATH_B,
                                     HP3458A_ATTR_POST_PROCESS_MATH_A,
                                     HP3458A_ATTR_POST_PROCESS_MATH_B -*/
                                     
#define HP3458A_VAL_MATH_OFF                    0
#define HP3458A_VAL_MATH_CONT                   1
#define HP3458A_VAL_MATH_CTHRM                  2
#define HP3458A_VAL_MATH_DB                     3
#define HP3458A_VAL_MATH_DBM                    4
#define HP3458A_VAL_MATH_FILTER                 5
#define HP3458A_VAL_MATH_FTHRM                  6
#define HP3458A_VAL_MATH_NULL                   7
#define HP3458A_VAL_MATH_PERCENT                8
#define HP3458A_VAL_MATH_PFAIL                  9
#define HP3458A_VAL_MATH_RMS                    10
#define HP3458A_VAL_MATH_SCALE                  11
#define HP3458A_VAL_MATH_STAT                   12
#define HP3458A_VAL_MATH_CTHRM2K                13
#define HP3458A_VAL_MATH_CTHRM10K               14
#define HP3458A_VAL_MATH_FTHRM2K                15
#define HP3458A_VAL_MATH_FTHRM10K               16
#define HP3458A_VAL_MATH_CRTD85                 17
#define HP3458A_VAL_MATH_CRTD92                 18
#define HP3458A_VAL_MATH_FRTD85                 19
#define HP3458A_VAL_MATH_FRTD92                 20


/**************************************************************************** 
 *------------------------------ Useful Macros -----------------------------* 
 ****************************************************************************/

    /* Defined values for maxTime parameter to the Measure, Read, and Fetch functions */
#define HP3458A_VAL_MAX_TIME_INFINITE           IVIDMM_VAL_MAX_TIME_INFINITE
#define HP3458A_VAL_MAX_TIME_IMMEDIATE          IVIDMM_VAL_MAX_TIME_IMMEDIATE

/**************************************************************************** 
 *---------------- Instrument Driver Function Declarations -----------------* 
 ****************************************************************************/

    /*- Init and Close Functions -------------------------------------------*/
    
ViStatus _VI_FUNC  hp3458a_init (ViRsrc resourceName, ViBoolean IDQuery,
                                  ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC  hp3458a_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                             ViBoolean resetDevice, ViConstString optionString, 
                                             ViSession *newVi);
ViStatus _VI_FUNC  hp3458a_close (ViSession vi);   

    /*- Coercion Functions --------------------------------------------------*/
    
ViStatus _VI_FUNC  hp3458a_GetNextCoercionRecord (ViSession vi, ViInt32 bufferSize, ViChar record[]);

    /*- Interchangeability Checking Functions ------------------------------*/
ViStatus _VI_FUNC hp3458a_GetNextInterchangeWarning (ViSession vi, 
                                                      ViInt32 bufferSize, 
                                                      ViChar warnString[]);
ViStatus _VI_FUNC hp3458a_ResetInterchangeCheck (ViSession vi);
ViStatus _VI_FUNC hp3458a_ClearInterchangeWarnings (ViSession vi);

    /*- Locking Functions --------------------------------------------------*/
    
ViStatus _VI_FUNC  hp3458a_LockSession (ViSession vi, ViBoolean *callerHasLock);   
ViStatus _VI_FUNC  hp3458a_UnlockSession (ViSession vi, ViBoolean *callerHasLock);


    /*- Basic Instrument Operation -----------------------------------------*/
    
ViStatus _VI_FUNC  hp3458a_ConfigureMeasurement (ViSession vi, ViInt32 measFunction,
                                      ViReal64 range, ViReal64 resolution);
ViStatus _VI_FUNC  hp3458a_ConfigureACBandwidth (ViSession vi,
                                                ViReal64 acMinFreq, ViReal64 acMaxFreq);
ViStatus _VI_FUNC  hp3458a_ConfigureFrequencyVoltageRange (ViSession vi,
                                                ViReal64 freqVoltageRange);

ViStatus _VI_FUNC  hp3458a_ConfigureTrigger (ViSession vi, ViInt32 triggerSource,
                                              ViReal64 triggerDelay);
ViStatus _VI_FUNC  hp3458a_Read (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC  hp3458a_Fetch (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC  hp3458a_Abort (ViSession vi);
ViStatus _VI_FUNC  hp3458a_Initiate (ViSession vi);
ViStatus _VI_FUNC  hp3458a_IsOverRange (ViSession vi, ViReal64 measurementValue,
                                        ViBoolean *isOverRange);

ViStatus _VI_FUNC  hp3458a_RecallState (ViSession vi, ViConstString stateName);
ViStatus _VI_FUNC  hp3458a_SaveState (ViSession vi, ViConstString stateName);
ViStatus _VI_FUNC  hp3458a_DeleteState (ViSession vi, ViConstString stateName);
ViStatus _VI_FUNC  hp3458a_DeleteStateMemory (ViSession vi);
ViStatus _VI_FUNC  hp3458a_FetchStats (ViSession vi,
                                      ViReal64 *smallest,
                                      ViReal64 *largest,
                                      ViReal64 *average,
                                      ViReal64 *standardDeviation,
                                      ViReal64 *numberofReadings);
ViStatus _VI_FUNC  hp3458a_FetchPassFail (ViSession vi,
                                         ViReal64 *numberofReadings);

    /*- AutoRange Value ----------------------------------------------------*/

ViStatus _VI_FUNC  hp3458a_GetAutoRangeValue (ViSession vi, ViReal64 *autoRangeValue);


    /*- Device Information -------------------------------------------------*/

ViStatus _VI_FUNC  hp3458a_GetApertureTimeInfo (ViSession vi, ViReal64 *apertureTime, 
                                                 ViInt32 *apertureTimeUnits);

    
    /*- Trigger Slope  -----------------------------------------------------*/

ViStatus _VI_FUNC  hp3458a_ConfigureTriggerSlope (ViSession vi, ViInt32 polarity);


    /*- Auto Zero Mode -----------------------------------------------------*/

ViStatus _VI_FUNC  hp3458a_ConfigureAutoZeroMode (ViSession vi, ViInt32 autoZeroMode);

    
    /*- Powerline Frequency  -----------------------------------------------*/

ViStatus _VI_FUNC  hp3458a_ConfigurePowerLineFrequency (ViSession vi, ViReal64 powerLineFreq);

    /*- Advanced Triggering ------------------------------------------------*/
    
ViStatus _VI_FUNC  hp3458a_ConfigureMultiPoint (ViSession vi, ViInt32 triggerCount, 
                                                 ViInt32 sampleCount, ViInt32 sampleTrigger, 
                                                 ViReal64 sampleInterval);
ViStatus _VI_FUNC  hp3458a_ReadMultiPoint (ViSession vi, ViInt32 maxTime, 
                                             ViInt32 arraySize, ViReal64 readingArray[], 
                                             ViInt32 *actualPts);
ViStatus _VI_FUNC  hp3458a_FetchMultiPoint (ViSession vi, 
                                             ViInt32 maxTime, ViInt32 arraySize, 
                                             ViReal64 readingArray[], ViInt32 *actualPts);

ViStatus _VI_FUNC  hp3458a_ConfigureMeasCompleteDest (ViSession vi, ViInt32 measCompleteDest);

ViStatus _VI_FUNC  hp3458a_ConfigureSubSamplingTrigger (ViSession instrumentHandle,
                                                       ViInt32 syncSource,
                                                       ViInt32 sweepCount,
                                                       ViReal64 sweepIntervalsec);

    /*- Channel Info Functions ---------------------------------------------*/
ViStatus _VI_FUNC hp3458a_GetChannelName (ViSession vi, ViInt32 index, 
                                   ViInt32 bufferSize, ViChar name[]);

    /*- Error Functions ----------------------------------------------------*/
ViStatus _VI_FUNC  hp3458a_error_query (ViSession vi, ViInt32 *errorCode,
                                         ViChar errorMessage[]);
ViStatus _VI_FUNC  hp3458a_error_message (ViSession vi, ViStatus errorCode,
                                           ViChar errorMessage[256]);
ViStatus _VI_FUNC hp3458a_GetError (ViSession vi, ViStatus *errorCode, 
                                     ViInt32 bufferSize, ViChar description[]);  
ViStatus _VI_FUNC  hp3458a_ClearError (ViSession vi);                                           

    /*- Utility Functions --------------------------------------------------*/
ViStatus _VI_FUNC  hp3458a_reset (ViSession vi);
ViStatus _VI_FUNC  hp3458a_self_test (ViSession vi, ViInt16 *selfTestResult,
                                       ViChar selfTestMessage[]);
ViStatus _VI_FUNC  hp3458a_revision_query (ViSession vi, 
                                            ViChar instrumentDriverRevision[],
                                            ViChar firmwareRevision[]);
ViStatus _VI_FUNC  hp3458a_WriteInstrData (ViSession vi, ViConstString writeBuffer); 
ViStatus _VI_FUNC  hp3458a_ReadInstrData  (ViSession vi, ViInt32 numBytes, 
                                            ViChar rdBuf[], ViInt32 *bytesRead);
ViStatus _VI_FUNC hp3458a_InvalidateAllAttributes (ViSession vi);
ViStatus _VI_FUNC hp3458a_ResetWithDefaults (ViSession vi);
ViStatus _VI_FUNC hp3458a_Disable (ViSession vi);                                            

    /*- Set, Get, and Check Attribute Functions ----------------------------*/
ViStatus _VI_FUNC  hp3458a_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 *value);
ViStatus _VI_FUNC  hp3458a_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 *value);
ViStatus _VI_FUNC  hp3458a_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 bufSize, ViChar value[]); 
ViStatus _VI_FUNC  hp3458a_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession *value);
ViStatus _VI_FUNC  hp3458a_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean *value);

ViStatus _VI_FUNC  hp3458a_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  hp3458a_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  hp3458a_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  hp3458a_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  hp3458a_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

ViStatus _VI_FUNC  hp3458a_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  hp3458a_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  hp3458a_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  hp3458a_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  hp3458a_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);
                                    
    
    /*********************************************************
        Functions reserved for class driver use only.
        End-users should not call these functions.  
     *********************************************************/
ViStatus _VI_FUNC  hp3458a_IviInit (ViRsrc resourceName, ViBoolean IDQuery, 
                                     ViBoolean reset, ViSession vi);
ViStatus _VI_FUNC  hp3458a_IviClose (ViSession vi);   

/****************************************************************************
 *------------------------ Error And Completion Codes ----------------------*
 ****************************************************************************/

#define HP3458A_WARN_OVER_RANGE                           IVIDMM_WARN_OVER_RANGE
#define HP3458A_ERROR_MAX_TIME_EXCEEDED                   IVIDMM_ERROR_MAX_TIME_EXCEEDED                  

    /*- Obsolete Inherent Instrument Attributes and functions -*/
    /*- These attributes and functions have been deprecated and may not
        be supported in future versions of this driver. 
    -*/
        /*- Driver Information -*/
#define HP3458A_ATTR_SPECIFIC_DRIVER_MAJOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_MAJOR_VERSION  // ViInt32,  read-only  
#define HP3458A_ATTR_SPECIFIC_DRIVER_MINOR_VERSION IVI_ATTR_SPECIFIC_DRIVER_MINOR_VERSION  // ViInt32,  read-only  

        /*- Error Info -*/
#define HP3458A_ATTR_PRIMARY_ERROR                 IVI_ATTR_PRIMARY_ERROR                  // ViInt32 
#define HP3458A_ATTR_SECONDARY_ERROR               IVI_ATTR_SECONDARY_ERROR                // ViInt32
#define HP3458A_ATTR_ERROR_ELABORATION             IVI_ATTR_ERROR_ELABORATION              // ViString

        /*- Advanced Session Information -*/
#define HP3458A_ATTR_IO_SESSION_TYPE               IVI_ATTR_IO_SESSION_TYPE                // ViString, read-only  
#define HP3458A_ATTR_IO_SESSION                    IVI_ATTR_IO_SESSION                     // ViSession, read-only

        /*- Deprecated Attribute Identifiers for Renamed Attributes -*/
#define HP3458A_ATTR_NUM_CHANNELS                  HP3458A_ATTR_CHANNEL_COUNT
#define HP3458A_ATTR_QUERY_INSTR_STATUS            HP3458A_ATTR_QUERY_INSTRUMENT_STATUS            
#define HP3458A_ATTR_RESOURCE_DESCRIPTOR           HP3458A_ATTR_IO_RESOURCE_DESCRIPTOR

        /*- Deprecated Error Information functions -*/
ViStatus _VI_FUNC  hp3458a_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                          ViStatus *secondaryError, 
                                          ViChar errorElaboration[256]);
ViStatus _VI_FUNC  hp3458a_ClearErrorInfo (ViSession vi);

/**************************************************************************** 
 *---------------------------- End Include File ----------------------------* 
 ****************************************************************************/
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif
#endif /* __hp3458a_HEADER */
