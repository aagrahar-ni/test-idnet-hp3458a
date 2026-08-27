/***************************************************************************** 
 *  (c) 1998-2015, National Instruments, Corporation.  All Rights Reserved.  * 
 *****************************************************************************/
// This is to test
/*****************************************************************************
 *  hp3458a Instrument Driver                               
 *  LabWindows/CVI 5.0 Instrument Driver                                     
 *  Original Release: 7/21/98                                  
 *  By: TKN, National Instruments, Austin TX
 *      PH. (800)433-3488   Fax (512)794-5678                              
 *                                                                           
 *  Modification History:                                                    
 *                                                                           
 *       7/21/98 - Instrument Driver Created.    
 *      10/27/98 - [TKN] This driver only supports one type of trigger arming
 *                 event, the SGL. This means the that the driver cannot 
 *                 do software triggering.  SGL is also the only trigger
 *                 arming event that allows greater than 1 trigger counts.
 *      12/03/98 - [TKN] Removed the CalculateAccuracy function; there was too
 *                 many factors that cannot be taken account for.  The 
 *                 calculable results would not be very accurate.  It is 
 *                 better for the user to calculate his own accuracy.
 *      06/09/99 - [PP] Changed .fp file: In SetAttributeViString and 
 *                 CheckAttributeViString, Attribute Value control type from 
 *                 ViChar[] to ViConstString. In WriteInstrData, WriteBuffer 
 *                 control from ViChar[] to ViConstString. Made minor changes to
 *                 help text from "default" or "Default" to "Default Value:"
 *                 Updated minor version to 01.
 *      06/10/99 - [PP] Changed sub file: FL45_init, FL45_InitWithOptions -> 
 *                 hp3458a_init and hp3458a_InitWithOptions respectively.
 *      07/19/99 - [PP] Changed VALID_RESPONSE_STRING_START from "hp3458a" to "HP3458A"
 *      03/17/00 - [ZH] Updated to IviDmm 2.0 specifications and made 
 *                 inherent attribute changes.
 *      01/25/01 - [ZH] Added ATTR_RELATIVE_RESOLUTION hidden attribute to set 
 *                  resolution. Absolute resolution is set in terms of this attribute.
 *                  Removed the obsolete ATTR_RESOLUTION attribute
 *      03/30/01 - [KP] Driver updated to IVI-3.2 specification:
 *                      Added functions:
 *                         hp3458a_InvalidateAllAttributes
 *                         hp3458a_ResetWithDefaults
 *                         hp3458a_Disable
 *                         hp3458a_GetNextInterchangeWarning
 *                         hp3458a_ResetInterchangeCheck
 *                         hp3458a_ClearInterchangeWarning
 *                         hp3458a_GetError
 *                         hp3458a_ClearError
 *                      Added attributes:
 *                         HP3458A_ATTR_DRIVER_SETUP
 *                         HP3458A_ATTR_INTERCHANGE_CHECK
 *                      Renamed Attributes
 *                         HP3458A_ATTR_QUERY_INSTR_STATUS to HP3458A_ATTR_QUERY_INSTRUMENT_STATUS
 *                         HP3458A_ATTR_RESOURCE_DESCRIPTOR to HP3458A_ATTR_IO_RESOURCE_DESCRIPTOR
 *                         HP3458A_ATTR_NUM_CHANNELS to HP3458A_ATTR_CHANNEL_COUNT
 *                      Changed:
 *                         hp3458a_InitWithOptions changed type of optionsString
 *                                                parameter to ViConstString
 *      07/26/01 - [KP] Changed:
 *                         hp3458a__RecallState
 *                         hp3458a_SaveState
 *                         hp3458a_DeleteState
 *                            changed type of stateName parameters from ViChar[]
 *                                                to ViConstString
 *      5/28/2003 - [AL] Set attribute IVI_ATTR_IO_RESOURCE_DESCRIPTOR 
 *                        in initialize time.
 *      7/13/2007 - [NT] Changed hp3458a_ConfigureMultiPoint
 *      5/20/2013 - [YL] Port driver to 64-bits
 *      4/25/2014 - [ZSU] Fix CAR#372887. 
 *		12/2015   - [JP] Fix CAR#562863 - Fixed issue with error generated with
 *						 attribute HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION and 
 *						 increased VI_ATTR_TMO_VALUE to 10000
 // This is to test.
 *****************************************************************************/

#include <string.h>
#include <stdio.h>  
#include <math.h>
#include <formatio.h>
#include <stdlib.h>
#include "hp3458a.h"

#if defined(_MSC_VER)
#pragma comment(lib, "legacy_stdio_definitions.lib")
#endif

/*****************************************************************************
 *--------------------- Hidden Attribute Declarations -----------------------*
 *****************************************************************************/
#define HP3458A_ATTR_OPC_TIMEOUT            (IVI_SPECIFIC_PRIVATE_ATTR_BASE + 1L)
#define HP3458A_ATTR_MAX_NUM_READINGS       (IVI_SPECIFIC_PRIVATE_ATTR_BASE + 2L)
#define HP3458A_ATTR_RELATIVE_RESOLUTION    (IVI_SPECIFIC_PRIVATE_ATTR_BASE + 3L)
/*****************************************************************************
 *---------------------------- Useful Macros --------------------------------*
 *****************************************************************************/

    /*- I/O buffer size -----------------------------------------------------*/
#define BUFFER_SIZE                             100L        

    /*- 488.2 Event Status Register (ESR) Bits ------------------------------*/
#define IEEE_488_2_QUERY_ERROR_BIT              0x04
#define IEEE_488_2_DEVICE_DEPENDENT_ERROR_BIT   0x08
#define IEEE_488_2_EXECUTION_ERROR_BIT          0x10
#define IEEE_488_2_COMMAND_ERROR_BIT            0x20

    /*- List of channels passed to the Ivi_BuildChannelTable function -------*/ 
#define CHANNEL_LIST                            "1"

    /*- Minimum value for the Trigger Delay that the instrument supports-----*/
#define MIN_TRIGGER_DELAY_VALUE                 1.0e-7

/*****************************************************************************
 *-------------- Utility Function Declarations (Non-Exported) ---------------*
 *****************************************************************************/
static ViStatus hp3458a_InitAttributes (ViSession vi);
static ViStatus hp3458a_DefaultInstrSetup (ViSession openInstrSession);
static ViStatus hp3458a_CheckStatus (ViSession vi);
static ViStatus hp3458a_WaitForOPC (ViSession vi, ViInt32 maxTime);
static ViStatus hp3458a_GetActualRange (ViSession vi, ViSession io, ViReal64 *value);
static ViStatus hp3458a_GetActualResolution(ViSession vi, 
                                            ViReal64 relative, 
                                            ViReal64 *actual);
static ViStatus hp3458a_GetRelativeResolution(ViSession vi, 
                                                ViReal64 actual, 
                                                ViReal64 *relative);

/*****************************************************************************
 *----------------- Callback Declarations (Non-Exported) --------------------*
 *****************************************************************************/

    /*- Global Session Callbacks --------------------------------------------*/
    
static ViStatus _VI_FUNC hp3458a_CheckStatusCallback (ViSession vi, ViSession io);
static ViStatus _VI_FUNC hp3458a_WaitForOPCCallback (ViSession vi, ViSession io);

    /*- Attribute callbacks -------------------------------------------------*/

static ViStatus _VI_FUNC hp3458aAttrSpecificDriverRevision_ReadCallback (ViSession vi,
                                                                  ViSession io, 
                                                                  ViConstString channelName,
                                                                  ViAttr attributeId, 
                                                                  const ViConstString cacheValue);
static ViStatus _VI_FUNC hp3458aAttrIdQueryResponse_ReadCallback (ViSession vi,
                                                                   ViSession io, 
                                                                   ViConstString channelName, 
                                                                   ViAttr attributeId, 
                                                                   const ViConstString cacheValue);
static ViStatus _VI_FUNC hp3458aAttrFunction_ReadCallback (ViSession vi,
                                                            ViSession io, 
                                                            ViConstString channelName, 
                                                            ViAttr attributeId, 
                                                            ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrFunction_WriteCallback (ViSession vi,
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrRange_ReadCallback (ViSession vi, 
                                                         ViSession io, 
                                                         ViConstString channelName, 
                                                         ViAttr attributeId, 
                                                         ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrRange_WriteCallback (ViSession vi, 
                                                          ViSession io, 
                                                          ViConstString channelName, 
                                                          ViAttr attributeId, 
                                                          ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrRange_RangeTableCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               IviRangeTablePtr *rangeTablePtr);
static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_CoerceCallback (ViSession vi,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value,
                                                                     ViReal64 *coercedValue);
static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_CheckCallback (ViSession vi, 
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_WriteCallback (ViSession vi, 
                                                               ViSession io, 
                                                               ViConstString channelName, 
                                                               ViAttr attributeId, 
                                                               ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_ReadCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_RangeTableCallback (ViSession vi, 
                                                                           ViConstString channelName,
                                                                           ViAttr attributeId,
                                                                           IviRangeTablePtr *rangeTablePtr);
static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_WriteCallback (ViSession vi, 
                                                               ViSession io, 
                                                               ViConstString channelName, 
                                                               ViAttr attributeId, 
                                                               ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_ReadCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrTriggerSource_ReadCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrTriggerSource_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrTriggerSource_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrAcMinFreq_ReadCallback (ViSession vi, 
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrAcMinFreq_WriteCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrAcMaxFreq_ReadCallback (ViSession vi, 
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrAcMaxFreq_WriteCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrApertureTime_ReadCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrAutoRangeValue_ReadCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrAutoZero_ReadCallback (ViSession vi, 
                                                            ViSession io, 
                                                            ViConstString channelName, 
                                                            ViAttr attributeId, 
                                                            ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrAutoZero_WriteCallback (ViSession vi, 
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrPowerlineFreq_ReadCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrPowerlineFreq_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrSampleCount_ReadCallback (ViSession vi, 
                                                               ViSession io, 
                                                               ViConstString channelName, 
                                                               ViAttr attributeId, 
                                                               ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSampleCount_WriteCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_ReadCallback (ViSession vi, 
                                                                 ViSession io,
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSampleInterval_ReadCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrSampleInterval_WriteCallback (ViSession vi, 
                                                                   ViSession io, 
                                                                   ViConstString channelName, 
                                                                   ViAttr attributeId, 
                                                                   ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_ReadCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_WriteCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMeasCompleteDest_ReadCallback (ViSession vi, 
                                                                    ViSession io, 
                                                                    ViConstString channelName, 
                                                                    ViAttr attributeId, 
                                                                    ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrMeasCompleteDest_WriteCallback (ViSession vi, 
                                                                     ViSession io, 
                                                                     ViConstString channelName, 
                                                                     ViAttr attributeId, 
                                                                     ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrApertureTime_CoerceCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value,
                                                                 ViReal64 *coercedValue);
static ViStatus _VI_FUNC hp3458aAttrApertureTime_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrFixedInputZEnable_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrFixedInputZEnable_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrFreqSource_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrFreqSource_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrLevelFilterEnable_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrLevelFilterEnable_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerSlope_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerSlope_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrBeepMode_ReadCallback (ViSession vi,
                                                           ViSession io,
                                                           ViConstString channelName,
                                                           ViAttr attributeId,
                                                           ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrBeepMode_WriteCallback (ViSession vi,
                                                            ViSession io,
                                                            ViConstString channelName,
                                                            ViAttr attributeId,
                                                            ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrDisplayEnable_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrDisplayEnable_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrExternalOutEvent_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrExternalOutEvent_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrExternalOutPolarity_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrExternalOutPolarity_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerCoupling_ReadCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerCoupling_WriteCallback (ViSession vi,
                                                                        ViSession io,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_CoerceCallback (ViSession vi,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViReal64 value,
                                                                        ViReal64 *coercedValue);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_RangeTableCallback (ViSession vi,
                                                                            ViConstString channelName,
                                                                            ViAttr attributeId,
                                                                            IviRangeTablePtr *rangeTablePtr);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrOffsetCompOhmsEnable_ReadCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrOffsetCompOhmsEnable_WriteCallback (ViSession vi,
                                                                        ViSession io,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrPostProcessMathA_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrPostProcessMathA_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrPostProcessMathB_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrPostProcessMathB_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrRatioEnable_ReadCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrRatioEnable_WriteCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrRealTimeMathA_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrRealTimeMathA_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrRealTimeMathB_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrRealTimeMathB_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSyncMode_ReadCallback (ViSession vi,
                                                           ViSession io,
                                                           ViConstString channelName,
                                                           ViAttr attributeId,
                                                           ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSyncMode_WriteCallback (ViSession vi,
                                                            ViSession io,
                                                            ViConstString channelName,
                                                            ViAttr attributeId,
                                                            ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSyncSource_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSyncSource_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrTriggerBufferEnable_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViBoolean *value);
static ViStatus _VI_FUNC hp3458aAttrTriggerBufferEnable_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViBoolean value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDegree_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDegree_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegMax_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegMax_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegMin_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegMin_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegOffset_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegOffset_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegPercent_ReadCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegPercent_WriteCallback (ViSession vi,
                                                                  ViSession io,
                                                                  ViConstString channelName,
                                                                  ViAttr attributeId,
                                                                  ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDbRef_ReadCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDbRef_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDbmRef_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegDbmRef_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrMathRegScale_ReadCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrMathRegScale_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value);

static ViStatus _VI_FUNC hp3458aAttrMath_CheckCallback (ViSession vi,
                                                        ViConstString channelName,
                                                        ViAttr attributeId,
                                                        ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrMaxNumReadings_ReadCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSampleCount_CheckCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrTriggerCount_CheckCallback (ViSession vi,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrAcFreq_RangeTableCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               IviRangeTablePtr *rangeTablePtr);
static ViStatus _VI_FUNC hp3458aAttrSweepCount_CheckCallback (ViSession vi,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSweepCount_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value);
static ViStatus _VI_FUNC hp3458aAttrSweepCount_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value);
static ViStatus _VI_FUNC hp3458aAttrSweepInterval_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);
static ViStatus _VI_FUNC hp3458aAttrSweepInterval_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value);
static ViStatus _VI_FUNC hp3458aAttrSweepInterval_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value);

static ViStatus _VI_FUNC hp3458aAttrApertureTime_CheckCallback (ViSession vi,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value);
                                                                
static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_CoerceCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value,
                                                                 ViReal64 *coercedValue);

static ViStatus _VI_FUNC hp3458aAttrFreqVoltageRange_CoerceCallback (ViSession vi,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value,
                                                                     ViReal64 *coercedValue);

/*****************************************************************************
 *------------ User-Callable Functions (Exportable Functions) ---------------*
 *****************************************************************************/

/*****************************************************************************
 * Function: hp3458a_init   
 * Purpose:  VXIplug&play required function.  Calls the   
 *           hp3458a_InitWithOptions function.   
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_init (ViRsrc resourceName, ViBoolean IDQuery,
                                 ViBoolean resetDevice, ViSession *newVi)
{   
    ViStatus    error = VI_SUCCESS;

    if (newVi == VI_NULL)
        {
        Ivi_SetErrorInfo (VI_NULL, VI_FALSE, IVI_ERROR_INVALID_PARAMETER, 
                          VI_ERROR_PARAMETER4, "Null address for Instrument Handle");
        checkErr( IVI_ERROR_INVALID_PARAMETER);
        }

    checkErr( hp3458a_InitWithOptions (resourceName, IDQuery, resetDevice, 
                                        "", newVi));

Error:  
    return error;
}

/*****************************************************************************
 * Function: hp3458a_InitWithOptions                                       
 * Purpose:  This function creates a new IVI session and calls the 
 *           IviInit function.                                     
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                            ViBoolean resetDevice, ViConstString optionString, 
                                            ViSession *newVi)
{   
    ViStatus    error = VI_SUCCESS;
    ViSession   vi = VI_NULL;
    ViChar      newResourceName[IVI_MAX_MESSAGE_BUF_SIZE];
    ViChar      newOptionString[IVI_MAX_MESSAGE_BUF_SIZE];
    ViBoolean   isLogicalName;
    
    if (newVi == VI_NULL)
        {
        Ivi_SetErrorInfo (VI_NULL, VI_FALSE, IVI_ERROR_INVALID_PARAMETER, 
                          VI_ERROR_PARAMETER5, "Null address for Instrument Handle");
        checkErr( IVI_ERROR_INVALID_PARAMETER);
        }

    *newVi = VI_NULL;
    checkErr( Ivi_GetInfoFromResourceName (resourceName, (ViString) optionString, newResourceName,
                                           newOptionString, &isLogicalName));
    
        /* create a new interchangeable driver */
    checkErr( Ivi_SpecificDriverNew ("hp3458a", newOptionString, &vi));  
    if (!isLogicalName)
    {
        ViInt32 oldFlag = 0;
        
        checkErr (Ivi_GetAttributeFlags (vi, IVI_ATTR_IO_RESOURCE_DESCRIPTOR, &oldFlag));
        checkErr (Ivi_SetAttributeFlags (vi, IVI_ATTR_IO_RESOURCE_DESCRIPTOR, oldFlag & 0xfffb | 0x0010));
        checkErr (Ivi_SetAttributeViString (vi, "", IVI_ATTR_IO_RESOURCE_DESCRIPTOR, 0, newResourceName));
    }
        /* init the driver */
    checkErr( hp3458a_IviInit (newResourceName, IDQuery, resetDevice, vi)); 
    if (isLogicalName)
        checkErr( Ivi_ApplyDefaultSetup (vi));
    *newVi = vi;
    
Error:
    if (error < VI_SUCCESS) 
        Ivi_Dispose (vi);
        
    return error;
}

/*****************************************************************************
 * Function: hp3458a_IviInit                                                       
 * Purpose:  This function is called by hp3458a_InitWithOptions  
 *           or by an IVI class driver.  This function initializes the I/O 
 *           interface, optionally resets the device, optionally performs an
 *           ID query, and sends a default setup to the instrument.                
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_IviInit (ViRsrc resourceName, ViBoolean IDQuery,
                                    ViBoolean reset, ViSession vi)
{
    ViStatus    error = VI_SUCCESS;
    ViSession   io = VI_NULL;
    
    checkErr( Ivi_BuildChannelTable (vi, CHANNEL_LIST, VI_FALSE, VI_NULL));
    
     /* Add attributes */
    checkErr( hp3458a_InitAttributes (vi));

    if (!Ivi_Simulating(vi))
        {
        ViSession   rmSession = VI_NULL;

        /* Open instrument session */
        checkErr( Ivi_GetAttributeViSession (vi, VI_NULL, IVI_ATTR_VISA_RM_SESSION, 0,
                                             &rmSession)); 
        viCheckErr( viOpen (rmSession, resourceName, VI_NULL, VI_NULL, &io));
        /* io session owned by driver now */
        checkErr( Ivi_SetAttributeViSession (vi, VI_NULL, IVI_ATTR_IO_SESSION, 0, io));  

        /* Configure VISA Formatted I/O */
        /*viCheckErr( viSetAttribute (io, VI_ATTR_TMO_VALUE, 5000 ));
		*/
		viCheckErr( viSetAttribute (io, VI_ATTR_TMO_VALUE, 10000 ));
        viCheckErr( viSetBuf (io, VI_READ_BUF | VI_WRITE_BUF, 4000));
        viCheckErr( viSetAttribute (io, VI_ATTR_WR_BUF_OPER_MODE, VI_FLUSH_ON_ACCESS));
        viCheckErr( viSetAttribute (io, VI_ATTR_RD_BUF_OPER_MODE, VI_FLUSH_ON_ACCESS));
        
        viCheckErr( viSetAttribute (io, VI_ATTR_TERMCHAR, '\n'));
        viCheckErr( viSetAttribute (io, VI_ATTR_TERMCHAR_EN, VI_TRUE));
        }
        
    /*- Reset instrument ----------------------------------------------------*/
    if (reset) 
        checkErr( hp3458a_reset (vi));
    else  /*- Send Default Instrument Setup ---------------------------------*/
        checkErr( hp3458a_DefaultInstrSetup (vi));
    
    /*- Identification Query ------------------------------------------------*/
    if (IDQuery)                               
        {
        ViChar rdBuffer[BUFFER_SIZE];
    
        #define VALID_RESPONSE_STRING_START        "HP3458A"
    
        checkErr( Ivi_GetAttributeViString (vi, VI_NULL, HP3458A_ATTR_ID_QUERY_RESPONSE, 
                                            0, BUFFER_SIZE, rdBuffer));
        
        if (strncmp (rdBuffer, VALID_RESPONSE_STRING_START, 
                     strlen(VALID_RESPONSE_STRING_START)) != 0)
            {             
            viCheckErr( VI_ERROR_FAIL_ID_QUERY);
            }
        }

    checkErr( hp3458a_CheckStatus (vi));

Error:
    if (error < VI_SUCCESS)
        {
        if (!Ivi_Simulating (vi) && io)
            viClose (io);
        }
    return error;
}

/*****************************************************************************
 * Function: hp3458a_close                                                           
 * Purpose:  This function closes the instrument.                            
 *
 *           Note:  This function must unlock the session before calling
 *           Ivi_Dispose.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_close (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
    checkErr( hp3458a_IviClose (vi));

Error:    
    Ivi_UnlockSession (vi, VI_NULL);
    Ivi_Dispose (vi);  

    return error;
}

/*****************************************************************************
 * Function: hp3458a_IviClose                                                        
 * Purpose:  This function performs all of the drivers clean-up operations   
 *           except for closing the IVI session.  This function is called by 
 *           hp3458a_close or by an IVI class driver. 
 *
 *           Note:  This function must close the I/O session and set 
 *           IVI_ATTR_IO_SESSION to 0.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_IviClose (ViSession vi)
{
    ViStatus error = VI_SUCCESS;
    ViSession io = VI_NULL;

        /* Do not lock here.  The caller manages the lock. */

    checkErr( Ivi_GetAttributeViSession (vi, VI_NULL, IVI_ATTR_IO_SESSION, 0, &io));

Error:
    Ivi_SetAttributeViSession (vi, VI_NULL, IVI_ATTR_IO_SESSION, 0, VI_NULL);
    if (io)                                                      
        {
        viClose (io);
        }
    return error;   
}

/*****************************************************************************
 * Function: hp3458a_reset                                                         
 * Purpose:  This function resets the instrument.                          
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_reset (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */
        
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        viCheckErr( viPrintf (io, "RESET"));
        }
    
    checkErr( hp3458a_DefaultInstrSetup (vi));                                
    
    checkErr( hp3458a_CheckStatus (vi));                                      

Error:
    Ivi_UnlockSession (vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_self_test                                                       
 * Purpose:  This function executes the instrument self-hp3458a and returns the 
 *           result.                                                         
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_self_test (ViSession vi, ViInt16 *hp3458aResult, 
                                      ViChar hp3458aMessage[])
{
    ViStatus    error = VI_SUCCESS;
    ViBoolean   savedOldTime = VI_FALSE;
    ViUInt32    oldTime = 0;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (hp3458aResult == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Test Result");
    if (hp3458aMessage == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Test Message");

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */
        
        viCheckErr( viGetAttribute (io, VI_ATTR_TMO_VALUE, &oldTime));
        savedOldTime = VI_TRUE;
        viCheckErr( viSetAttribute (io, VI_ATTR_TMO_VALUE, 2000000));
        
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
        viCheckErr( viPrintf (io, "TEST;"));
        viCheckErr( viPrintf (io, "ERRSTR?"));    
        viCheckErr( viScanf (io, "%hd,\"%256[^\"]", hp3458aResult, hp3458aMessage));
        }
    else 
        {
            /* Simulate Self Test */
        *hp3458aResult = 0;
        strncpy (hp3458aMessage, "No Error", 256);
        hp3458aMessage[255] = '\0';
        }
    
    checkErr( Ivi_InvalidateAllAttributes (vi));    /* Invalidate all attributes */

    checkErr( hp3458a_CheckStatus (vi));

Error:
    if (savedOldTime)
        viSetAttribute (Ivi_IOSession(vi), VI_ATTR_TMO_VALUE, oldTime);
    
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_error_query                                                     
 * Purpose:  This function queries the instrument error queue and returns   
 *           the result.                                                     
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_error_query (ViSession vi, ViInt32 *errCode, 
                                        ViChar errMessage[])
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
    if (errCode == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Error Code");
    if (errMessage == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Error Message");

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */
    
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        viCheckErr( viPrintf (io, "ERRSTR?"));
    
        viCheckErr( viScanf (io, "%ld,\"%256[^\"]", errCode, errMessage));
    
        }
    else 
        {
            /* Simulate Error Query */
        *errCode = 0;
        strncpy (errMessage, "No Error", 256);
        errMessage[255] = '\0';
        }

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_error_message                                                  
 * Purpose:  This function translates the error codes returned by this       
 *           instrument driver into user-readable strings.  
 *
 *           Note:  The caller can pass VI_NULL for the vi parameter.  This 
 *           is useful if one of the init functions fail.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_error_message (ViSession vi, ViStatus errorCode,
                                          ViChar errorMessage[256])
{
    ViStatus    error = VI_SUCCESS;
    
    static      IviStringValueTable errorTable = 
        {
            IVIDMM_ERROR_CODES_AND_MSGS,            
            {VI_NULL,                               VI_NULL}
        };
        
        
    if (vi)
        Ivi_LockSession(vi, VI_NULL);

        /* all VISA and IVI error codes are handled as well as codes in the table */
    if (errorMessage == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Error Message");

    checkErr( Ivi_GetSpecificDriverStatusDesc(vi, errorCode, errorMessage, errorTable));

Error:
    if (vi)
        Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_revision_query                                                  
 * Purpose:  This function returns the driver and instrument revisions.      
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_revision_query (ViSession vi, ViChar driverRev[], 
                                           ViChar instrRev[])
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (driverRev == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Driver Revision");
    if (instrRev == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Instrument Revision");

    checkErr( Ivi_GetAttributeViString (vi, VI_NULL, HP3458A_ATTR_SPECIFIC_DRIVER_REVISION, 
                                        0, 256, driverRev));
    checkErr( Ivi_GetAttributeViString (vi, "", HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION, 
                                        0, 256, instrRev));


    checkErr( hp3458a_CheckStatus (vi));

Error:    
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureMeasurement                                                       
 * Purpose:  Configures the common attributes of the DMM.  These attributes 
 *           are HP3458A_ATTR_FUNCTION, 
 *               HP3458A_ATTR_RANGE, and
 *               HP3458A_ATTR_RESOLUTION_ABSOLUTE 
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureMeasurement (ViSession vi, ViInt32 measFunction,
                                      ViReal64 range, ViReal64 resolution)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION,   
                                          0, measFunction), 2, "Measurement Function");  
    viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE,      
                                           0, range), 3, "Range");  
    if (range != HP3458A_VAL_AUTO_RANGE_ON)
        viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_RESOLUTION_ABSOLUTE, 
                                               0, resolution), 4, "Resolution");  

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureACBandwidth                                                       
 * Purpose:  Configures additional attributes for AC Voltage or AC current
 *           measurements.  These attributes are
 *           HP3458A_ATTR_AC_MIN_FREQ and 
 *           HP3458A_ATTR_AC_MAX_FREQ
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureACBandwidth (ViSession vi,
                                                ViReal64 acMinFreq, ViReal64 acMaxFreq)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

        /* Set the AC min/max frequencies only if configuring an AC measurement */
    viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_AC_MIN_FREQ, 
                                           0, acMinFreq), 2, "AC Min Frequency");  
    viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_AC_MAX_FREQ, 
                                           0, acMaxFreq), 3, "AC Max Frequency");  

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureFrequencyVoltageRange                                                       
 * Purpose:  Configures additional attributes for frequency or period
 *           measurements.  This attribute is  
 *           HP3458A_ATTR_FREQ_VOLTAGE_RANGE 
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureFrequencyVoltageRange (ViSession vi,
                                                ViReal64 freqVoltageRange)
{
    return Ivi_SetAttributeViReal64 (vi, "", HP3458A_ATTR_FREQ_VOLTAGE_RANGE, 
                                    IVI_VAL_DIRECT_USER_CALL, freqVoltageRange);
}

/*****************************************************************************
 * Function: hp3458a_ConfigureTrigger
 * Purpose:  Configures the common DMM trigger attributes.  These attributes 
 *           are HP3458A_ATTR_TRIGGER_SOURCE and
 *               HP3458A_ATTR_TRIGGER_DELAY.                                             
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureTrigger (ViSession vi, ViInt32 triggerSource, 
                                             ViReal64 triggerDelay)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
        /* Set attributes: */
    viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_SOURCE, 
                                          0, triggerSource), 2, "Trigger Source");  
    viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_DELAY,  
                                           0, triggerDelay), 3, "Trigger Delay");  

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureTriggerSlope                                                      
 * Purpose:  Configures the HP3458A_ATTR_TRIGGER_SLOPE 
 *           attribute.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureTriggerSlope (ViSession vi, ViInt32 polarity) 

{
        /* Set attribute: */
    return Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_SLOPE, 
                                          IVI_VAL_DIRECT_USER_CALL, polarity);  
}

/*****************************************************************************
 * Function: hp3458a_ConfigureMultiPoint                                             
 * Purpose:  Configures the attributes for multi-point measurements.  These
 *           attributes are HP3458A_ATTR_TRIGGER_COUNT, 
 *                          HP3458A_ATTR_SAMPLE_COUNT, 
 *                          HP3458A_ATTR_SAMPLE_TRIGGER, and
 *                          HP3458A_ATTR_SAMPLE_INTERVAL
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureMultiPoint (ViSession vi, ViInt32 triggerCount, 
                                                ViInt32 sampleCount, 
                                                ViInt32 sampleTrigger, 
                                                ViReal64 sampleInterval)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SAMPLE_COUNT, 0, 1));

    viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_COUNT,
                                          0, triggerCount), 2, "Trigger Count");  
    if (sampleCount > 1)
        {
        viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_COUNT, 
                                                  0, sampleCount), 3, "Sample Count");  
        viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_TRIGGER,  
                                              0, sampleTrigger), 4, "Sample Trigger Source");  
        if (sampleTrigger == HP3458A_VAL_INTERVAL) 
            viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_INTERVAL, 
                                                    0, sampleInterval), 5, "Sample Interval");
        }
    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureMeasCompleteDest                                                      
 * Purpose:  Configures the HP3458A_ATTR_MEAS_COMPLETE_DEST 
 *           attribute.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureMeasCompleteDest (ViSession vi, ViInt32 measCompleteDest) 

{
        /* Set attribute: */
    return Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_MEAS_COMPLETE_DEST, 
                                          IVI_VAL_DIRECT_USER_CALL, measCompleteDest);  
}


/*****************************************************************************
 * Function: hp3458a_ConfigureAutoZeroMode                                                       
 * Purpose:  Configures the auto zero capability of the DMM. 
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureAutoZeroMode (ViSession vi, ViInt32 autoZeroMode) 

{
        /* Set attribute: */
    return Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_AUTO_ZERO, 
                                          IVI_VAL_DIRECT_USER_CALL, autoZeroMode);  
}

/*****************************************************************************
 * Function: hp3458a_ConfigurePowerLineFrequency                                                       
 * Purpose:  Configures the powerline frequency of the DMM. 
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigurePowerLineFrequency (ViSession vi, ViReal64 powerLineFreq) 

{
        /* Set attribute: */
    return Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_POWERLINE_FREQ, 
                                          IVI_VAL_DIRECT_USER_CALL, powerLineFreq);  
}



/*****************************************************************************
 * Function: hp3458a_GetApertureTimeInfo                                                       
 * Purpose:  Returns additional information about the state of the instrument.
 *           Returns the value of the HP3458A_ATTR_APERTURE_TIME and
 *               HP3458A_ATTR_APERTURE_TIME_UNITS attirbutes.                                             
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetApertureTimeInfo (ViSession vi, ViReal64 *apertureTime,
                                                ViInt32 *apertureTimeUnits)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
        /* Get attributes: */
    viCheckParm( Ivi_GetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_APERTURE_TIME,  
                                           0, apertureTime), 3, "Aperture Time");  
    viCheckParm( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_APERTURE_TIME_UNITS, 
                                          0, apertureTimeUnits), 2, "Aperture Time Units");  

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_GetAutoRangeValue                                                       
 * Purpose:  Returns the actual range the DMM is currently using.                                             
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetAutoRangeValue (ViSession vi, ViReal64 *autoRangeValue)
{
        /* Get attribute: */
    return Ivi_GetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_AUTO_RANGE_VALUE,  
                                    IVI_VAL_DIRECT_USER_CALL, autoRangeValue);  
}


/*****************************************************************************
 * Function: hp3458a_Read                                                            
 * Purpose:  Initiates a measurement and fetches the result.                 
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_Read (ViSession vi, ViInt32 maxTime, ViReal64 *reading)
{
    ViStatus    error = VI_SUCCESS;
    ViStatus    overRange = VI_SUCCESS;
    
    checkErr( Ivi_LockSession(vi, VI_NULL));
    
    IviDmm_InterchangeCheck(vi, "hp3458a_Read");

    if (reading == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Reading");
    
    checkErr( hp3458a_Initiate (vi));
    
    checkWarn (overRange = hp3458a_Fetch (vi, maxTime, reading));
        
    checkErr( hp3458a_CheckStatus (vi));
        
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    if (error < VI_SUCCESS)
        return error;
    else
        return overRange;
}
    
/*****************************************************************************
 * Function: hp3458a_ReadMultiPoint                                 
 * Purpose:  This reads multiple points from the instrument.                 
 *****************************************************************************/ 
ViStatus _VI_FUNC hp3458a_ReadMultiPoint (ViSession vi, ViInt32 maxTime, 
                                           ViInt32 arraySize, ViReal64 readingArray[], 
                                           ViInt32 *actualPts)
{
    ViStatus    error = VI_SUCCESS;
    ViStatus    overRange = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
    IviDmm_InterchangeCheck(vi, "hp3458a_ReadMultiPoint");
    
    if (readingArray == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 4, "Null address for Reading Array");
    if (actualPts == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 5, "Null address for Actual Number of Points");

    checkErr( hp3458a_Initiate (vi));     
    
    checkWarn (overRange = hp3458a_FetchMultiPoint (vi, maxTime, arraySize, 
                                                    readingArray, actualPts));

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    if (error < VI_SUCCESS)
        return error;
    else
        return overRange;
}

/*****************************************************************************
 * Function: hp3458a_Initiate                                                        
 * Purpose:  Initates a measurement.                                         
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_Initiate (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     trigCount, func;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    
    IviDmm_InterchangeCheck(vi, "hp3458a_Initiate");
    
    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */
    
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));
        checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_TRIGGER_COUNT, 0,
                                           &trigCount));
        
        if (func == HP3458A_VAL_AC_CPL_SUB || func == HP3458A_VAL_DC_CPL_SUB)
            {
            viCheckErr( viPrintf (io, "MFORMAT SINT;MEM FIFO;"));
            }
        else
            {
            /* clears the old readings */
            viCheckErr( viPrintf (io, "MFORMAT DREAL;MEM FIFO;"));    
            }
        
        viCheckErr( viPrintf (io, "TARM SGL,%ld;", trigCount));
        }

        /* 
            Do not invoke the hp3458a_CheckStatus function here.  It 
            is invoked by the high-level driver functions when this function is 
            used interally.  After the user calls this function, the end-
            user can check for errors by calling the hp3458a_error_query 
            function.
        */   

Error:
    Ivi_UnlockSession (vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_Abort                                                           
 * Purpose:  Aborts a measurement.                                           
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_Abort (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession(vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        viCheckErr( viClear (io));             
        }

        /* 
            Do not invoke the hp3458a_CheckStatus function here.  
            After the user calls this function, the user can check 
            for errors by calling the hp3458a_error_query function.
        */   

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_IsOverRange
 * Purpose:  This function takes a measurement value that you obtain from one
 *           of the Measure, Read, or Fetch functions and determines if the
 *           value is a valid measurement value or a value indicating an
 *           over-range condition occurred.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_IsOverRange (ViSession vi, ViReal64 measurementValue,
                                    ViBoolean *isOverRange)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     type;
    
    checkErr( Ivi_LockSession(vi, VI_NULL));
    
    if (isOverRange == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Is Over-Range.");

    viCheckErr( Ivi_GetViReal64Type (measurementValue, &type));
    
    if (type == IVI_VAL_TYPE_NAN)
        *isOverRange = VI_TRUE;
    else
        *isOverRange = VI_FALSE;

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_Fetch                                                           
 * Purpose:  This function returns the measured value from a previously 
 *           initiated measurement.  This function does not trigger the 
 *           instrument.
 *
 *           After this function executes, the value in *readingRef 
 *           is an actual reading or a value indicating that an over-range 
 *           condition occurred.  If an over-range condition occurs, the
 *           function sets *readingRef to IVI_VAL_NAN 
 *           and returns HP3458A_WARN_OVER_RANGE.  
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_Fetch (ViSession vi, ViInt32 maxTime, ViReal64 *readingRef)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    reading;
    ViBoolean   overRange = VI_FALSE;
    ViSession   io = VI_NULL;
    ViUInt32    oldTimeout = 0;
    ViBoolean   needToRestoreTimeout = VI_FALSE;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (readingRef == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Reading");
    
    if (!Ivi_Simulating(vi))    
        {
        ViChar  rdBuffer[BUFFER_SIZE];
        io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
        error = hp3458a_WaitForOPC (vi, maxTime);
        if (error == VI_ERROR_TMO)
            error = HP3458A_ERROR_MAX_TIME_EXCEEDED;
        viCheckErr(error);

        viCheckErr( viGetAttribute (io, VI_ATTR_TMO_VALUE, &oldTimeout));
        viCheckErr( viSetAttribute (io, VI_ATTR_TMO_VALUE, maxTime));
        needToRestoreTimeout = VI_TRUE;
        
        /* Return the lahp3458a reading. */
        viCheckErr( viPrintf (io, "RMEM 1,1,1;"));
        error = viScanf (io, "%[^\n]", rdBuffer);
        if (error == VI_ERROR_TMO)
            error = HP3458A_ERROR_MAX_TIME_EXCEEDED;
        viCheckErr(error);
        
        Scan (rdBuffer, "%f", &reading);
        
            /* Test for over range*/
        if (-1.0E38 >= reading || reading >= 1.0E38)
            {
            *readingRef = IVI_VAL_NAN;
            overRange = VI_TRUE;
            }
        else
            *readingRef = reading;
        }                                                                          
    else 
        {   /* Simulate measurement data */
        ViReal64 range; 

        checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, 0, &range));
        
        if (range <= 0)     /* If auto-ranging, just take the max range */
            checkErr( Ivi_GetAttrMinMaxViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, VI_NULL, &range, VI_NULL, VI_NULL));

        *readingRef = range * ((ViReal64)rand() / (ViReal64)RAND_MAX);
        }
    
        /* 
            Do not invoke hp3458a_CheckStatus here.  
            hp3458a_Read invokes hp3458a_CheckStatus after it calls 
            this function.  After the user calls this function, the 
            user can check for errors by calling hp3458a_error_query.
        */   
    
Error:
    if (needToRestoreTimeout)
        {
            /* Restore the original timeout */
        viSetAttribute (io, VI_ATTR_TMO_VALUE, oldTimeout);                    
        }
    
    Ivi_UnlockSession (vi, VI_NULL);

    if (overRange && (error >= VI_SUCCESS))
        return HP3458A_WARN_OVER_RANGE;
    else
        return error;
}       

/*****************************************************************************
 * Function: hp3458a_FetchMultiPoint                                                 
 * Purpose:  Fetches multiple readings from a previously triggered measurement.
 *           The number of measurements the DMM will take is determined by
 *           the values of the triggerCount and sampleCount
 *           parameters to hp3458a_ConfigureMultiPoint.
 *           This function does not trigger the instrument.
 *           
 *           After this function executes, each value in readingArray 
 *           is an actual reading or a value indicating that an over-range 
 *           condition occurred.  If an over-range condition occurs, the
 *           function sets the corresponding value in readingArray to 
 *           IVI_VAL_NAN and returns
 *           HP3458A_WARN_OVER_RANGE.  
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_FetchMultiPoint (ViSession vi, ViInt32 maxTime, 
                                              ViInt32 arraySize, ViReal64 readingArray[], 
                                              ViInt32 *actualPts)
{
    ViStatus    error = VI_SUCCESS;
    ViBoolean   overRange = VI_FALSE;
    ViSession   io = VI_NULL;
    ViUInt32    oldTimeout = 0;
    ViBoolean   needToRestoreTimeout = VI_FALSE;
    
    *actualPts=0;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (readingArray == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 4, "Null address for Reading Array");
    if (actualPts == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 5, "Null address for Actual Number of Points");

    if (!Ivi_Simulating(vi))                /* call only when locked */ 
        {
        ViChar      rdBuffer[BUFFER_SIZE];
        ViInt32     count, swapIdx, total;
        ViReal64    tempReading;
        io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
        error = hp3458a_WaitForOPC (vi, maxTime);
        if (error == VI_ERROR_TMO)
            error = HP3458A_ERROR_MAX_TIME_EXCEEDED;
        viCheckErr(error);

        viCheckErr( viGetAttribute (io, VI_ATTR_TMO_VALUE, &oldTimeout));
        viCheckErr( viSetAttribute (io, VI_ATTR_TMO_VALUE, maxTime));
        needToRestoreTimeout = VI_TRUE;

        viCheckErr( viPrintf (io, "MCOUNT?"));
        viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
        Scan (rdBuffer, "%d[b4]", &total);

        /* Find the smaller of the number of readings limit. */
        if (total > arraySize)
            total = arraySize;

        if (total > 0)
            {
            viCheckErr( viPrintf (io, "RMEM 1,%ld;", total));
            error = viScanf (io, "%,#Lf", &total, readingArray);
            if (error == VI_ERROR_TMO)
                error = HP3458A_ERROR_MAX_TIME_EXCEEDED;
            viCheckErr(error);
            
            *actualPts = total;

            /* Check for overrange */
            for (count = 0; count < total; count++)
                {
                if (-1.0E38 >= readingArray[count] || readingArray[count] >= 1.0E38)
                    {
                    readingArray[count] = IVI_VAL_NAN;
                    overRange = VI_TRUE;
                    }
                }

            /* 
                Notes: The DMM outputs the readings with the most recent reading first
                and the oldest reading last.  We need to put the readings in 
                the array in the opposite direction: older readings first, most
                recent reading last (as defined in the IviDmm spec).  
            */

            swapIdx = total - 1;
            total = (ViInt32)floor (total/2);
            
            for (count = 0; count < total; count++)
                {
                tempReading = readingArray[count];
                
                readingArray[count] = readingArray[swapIdx];
                
                readingArray[swapIdx] = tempReading;  
                
                swapIdx--;
                }
            }
        }
    else 
        {   /* Simulate measurement data */
        ViInt32     triggerCount, sampleCount, i;
        ViReal64    range;
        
        checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_COUNT, 0,
                                           &sampleCount));
        checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_COUNT, 0,
                                           &triggerCount));
        checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, 0, &range));
        
        *actualPts = sampleCount*triggerCount;
        if (*actualPts > arraySize)
            *actualPts = arraySize;
                  
        if (range <= 0.0)       /* If auto-ranging, use the max value. */
            checkErr( Ivi_GetAttrMinMaxViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, VI_NULL,
                                                 &range, VI_NULL, VI_NULL));

        for (i = 0; i < *actualPts; i++)
            readingArray[i] = range * ((ViReal64)rand() / (ViReal64)RAND_MAX);
        }
    
        /* 
            Do not invoke hp3458a_CheckStatus here.  
            hp3458a_ReadMultiPoint invokes hp3458a_CheckStatus after it 
            calls this function.  After the user calls this function, the 
            user can check for errors by calling hp3458a_error_query.
        */   
    
Error:
    if (needToRestoreTimeout)
        {
            /* Restore the original timeout */
        viSetAttribute (io, VI_ATTR_TMO_VALUE, oldTimeout);                    
        }

    Ivi_UnlockSession(vi, VI_NULL);

    if (overRange && (error >= VI_SUCCESS))
        return HP3458A_WARN_OVER_RANGE;
    else
        return error;
}
    
/*****************************************************************************
 * Function: hp3458a_FetchStats
 * Purpose:  This function recalls a stored state from memory and configures
 *           the multimeter to that state.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_FetchStats (ViSession vi, ViReal64 *smallestReading,
                                      ViReal64 *largestReading, ViReal64 *average,
                                      ViReal64 *standardDev, ViReal64 *numberofReadings)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (smallestReading == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Smallest Reading");
    if (largestReading == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 3, "Null address for Largest Reading");
    if (average == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 4, "Null address for Average");
    if (standardDev == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 5, "Null address for Standard Deviation");
    if (numberofReadings == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 6, "Null address for Number of Readings");
    
    if (!Ivi_Simulating(vi))    
        {
        ViChar    rdBuffer[BUFFER_SIZE];
        ViSession io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
        /* 
           Get each reading in separate I/O calls.  If we queried for all 5 readings
           in the same viPrintf, we can not be sure that the DMM puts all 5 response
           onto the output buffer at the same time.  Therefore the viScanf may have
           only some of the responses; another viScanf is needed to get the rest of 
           the responses.
        */
        
        viCheckErr( viPrintf (io, "RMATH LOWER;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", smallestReading);
        
        viCheckErr( viPrintf (io, "RMATH UPPER;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", largestReading);

        viCheckErr( viPrintf (io, "RMATH MEAN;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", average);

        viCheckErr( viPrintf (io, "RMATH SDEV;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", standardDev);

        viCheckErr( viPrintf (io, "RMATH NSAMP;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", numberofReadings);
        }                                                                          
    else 
        {   /* Simulate measurement data */
        ViReal64 range; 

        checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, 0, &range));
        
        if (range <= 0)     /* If auto-ranging, just take the max range */
            checkErr( Ivi_GetAttrMinMaxViReal64 (vi, VI_NULL, HP3458A_ATTR_RANGE, VI_NULL, &range, VI_NULL, VI_NULL));

        *smallestReading = range * ((ViReal64)rand() / (ViReal64)RAND_MAX);
        *largestReading = range * ((ViReal64)rand() / (ViReal64)RAND_MAX);
        *average = (*smallestReading + *largestReading) / 2.0; 
        *standardDev = *largestReading - *smallestReading;
        *numberofReadings = (ViInt32)rand();
        }
       
        /* 
            Do not invoke hp3458a_CheckStatus here. After the user calls this 
            function, the user can check for errors by calling hp3458a_error_query.
        */   
    
Error:
    Ivi_UnlockSession (vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_RecallState
 * Purpose:  This function recalls a stored state from memory and configures
 *           the multimeter to that state.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_RecallState (ViSession vi, ViConstString stateName)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession(vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        viCheckErr( viPrintf (io, "RSTATE %s;", stateName));             
        }

    checkErr( Ivi_InvalidateAllAttributes (vi));

    checkErr( hp3458a_CheckStatus (vi));

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_SaveState
 * Purpose:  This function stores the multimeter's present state and assigns
 *           it a name.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_SaveState (ViSession vi, ViConstString stateName)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession(vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        viCheckErr( viPrintf (io, "SSTATE %s;", stateName));             
        }

    checkErr( hp3458a_CheckStatus (vi));

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_DeleteState
 * Purpose:  This function removes a single stored state from instrument's memory.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_DeleteState (ViSession vi, ViConstString stateName)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession(vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        viCheckErr( viPrintf (io, "PURGE %s;", stateName));             
        }

    checkErr( hp3458a_CheckStatus (vi));

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_DeleteStateMemory
 * Purpose:  This function clears all stored states from the instrument's
 *           memory.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_DeleteStateMemory (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession(vi, VI_NULL));

    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));

        viCheckErr( viPrintf (io, "SCRATCH;"));             
        }

    checkErr( hp3458a_CheckStatus (vi));

Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ConfigureSubSamplingTrigger
 * Purpose:  Configures the sub-sampling trigger attributes of the DMM.  These attributes 
 *           are HP3458A_ATTR_SYNC_SOURCE, 
 *               HP3458A_ATTR_SWEEP_COUNT, and                                             
 *               HP3458A_ATTR_SWEEP_INTERVAL.                                             
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ConfigureSubSamplingTrigger (ViSession vi,
                                                       ViInt32 syncSource,
                                                       ViInt32 sweepCount,
                                                       ViReal64 sweepIntervalsec)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));

    viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SYNC_SOURCE,   
                                          0, syncSource), 2, "Sync Source");  
    viCheckParm( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SWEEP_COUNT,      
                                           0, sweepCount), 3, "Sweep Count");  
    viCheckParm( Ivi_SetAttributeViReal64 (vi, VI_NULL, HP3458A_ATTR_SWEEP_INTERVAL, 
                                           0, sweepIntervalsec), 4, "Sweep Interval");  

    checkErr( hp3458a_CheckStatus (vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_FetchPassFail
 * Purpose:  This function recalls a stored state from memory and configures
 *           the multimeter to that state.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_FetchPassFail (ViSession vi, ViReal64 *numberofReadings)
{
    ViStatus    error = VI_SUCCESS;

    checkErr( Ivi_LockSession (vi, VI_NULL));

    if (numberofReadings == VI_NULL)
        viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Number of Readings");
    
    if (!Ivi_Simulating(vi))    
        {
        ViChar    rdBuffer[BUFFER_SIZE];
        ViSession io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
        viCheckErr( viPrintf (io, "RMATH PFAILNUM;"));
        viCheckErr( viScanf (io, "%[^\n", rdBuffer));
        Scan (rdBuffer, "%f", numberofReadings);
        }                                                                          
    else 
        {   /* Simulate measurement data */
        *numberofReadings = (ViInt32)rand();
        }
       
        /* 
            Do not invoke hp3458a_CheckStatus here. After the user calls this 
            function, the user can check for errors by calling hp3458a_error_query.
        */   
    
Error:
    Ivi_UnlockSession (vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_GetAttribute<type> Functions                                    
 * Purpose:  These functions enable the instrument driver user to get 
 *           attribute values directly.  There are typesafe versions for 
 *           ViInt32, ViReal64, ViString, ViBoolean, and ViSession attributes.                                         
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetAttributeViInt32 (ViSession vi, ViConstString channelName, 
                                                ViAttr attributeId, ViInt32 *value)
{                                                                                                           
    return Ivi_GetAttributeViInt32 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                    value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_GetAttributeViReal64 (ViSession vi, ViConstString channelName, 
                                                 ViAttr attributeId, ViReal64 *value)
{                                                                                                           
    return Ivi_GetAttributeViReal64 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                     value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_GetAttributeViString (ViSession vi, ViConstString channelName, 
                                                 ViAttr attributeId, ViInt32 bufSize, 
                                                 ViChar value[]) 
{   
    return Ivi_GetAttributeViString (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                     bufSize, value);
}   
ViStatus _VI_FUNC hp3458a_GetAttributeViBoolean (ViSession vi, ViConstString channelName, 
                                                  ViAttr attributeId, ViBoolean *value)
{                                                                                                           
    return Ivi_GetAttributeViBoolean (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                      value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_GetAttributeViSession (ViSession vi, ViConstString channelName, 
                                                  ViAttr attributeId, ViSession *value)
{                                                                                                           
    return Ivi_GetAttributeViSession (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                      value);
}                                                                                                           

/*****************************************************************************
 * Function: hp3458a_SetAttribute<type> Functions                                    
 * Purpose:  These functions enable the instrument driver user to set 
 *           attribute values directly.  There are typesafe versions for 
 *           ViInt32, ViReal64, ViString, ViBoolean, and ViSession datatypes.                                         
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_SetAttributeViInt32 (ViSession vi, ViConstString channelName, 
                                                ViAttr attributeId, ViInt32 value)
{                                                                                                           
    return Ivi_SetAttributeViInt32 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                    value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_SetAttributeViReal64 (ViSession vi, ViConstString channelName, 
                                                 ViAttr attributeId, ViReal64 value)
{                                                                                                           
    return Ivi_SetAttributeViReal64 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                     value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_SetAttributeViString (ViSession vi, ViConstString channelName, 
                                                 ViAttr attributeId, ViConstString value) 
{   
    return Ivi_SetAttributeViString (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                     value);
}   
ViStatus _VI_FUNC hp3458a_SetAttributeViBoolean (ViSession vi, ViConstString channelName, 
                                                  ViAttr attributeId, ViBoolean value)
{                                                                                                           
    return Ivi_SetAttributeViBoolean (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                      value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_SetAttributeViSession (ViSession vi, ViConstString channelName, 
                                                  ViAttr attributeId, ViSession value)
{                                                                                                           
    return Ivi_SetAttributeViSession (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                      value);
}                                                                                                           

/*****************************************************************************
 * Function: hp3458a_CheckAttribute<type> Functions                                  
 * Purpose:  These functions enable the instrument driver user to check  
 *           attribute values directly.  These functions check the value you
 *           specify even if you set the HP3458A_ATTR_RANGE_CHECK 
 *           attribute to VI_FALSE.  There are typesafe versions for ViInt32, 
 *           ViReal64, ViString, ViBoolean, and ViSession datatypes.                         
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, 
                                                  ViAttr attributeId, ViInt32 value)
{                                                                                                           
    return Ivi_CheckAttributeViInt32 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                      value);
}
ViStatus _VI_FUNC hp3458a_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, 
                                                   ViAttr attributeId, ViReal64 value)
{                                                                                                           
    return Ivi_CheckAttributeViReal64 (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                       value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_CheckAttributeViString (ViSession vi, ViConstString channelName, 
                                                   ViAttr attributeId, ViConstString value)  
{   
    return Ivi_CheckAttributeViString (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                       value);
}   
ViStatus _VI_FUNC hp3458a_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, 
                                                    ViAttr attributeId, ViBoolean value)
{                                                                                                           
    return Ivi_CheckAttributeViBoolean (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                        value);
}                                                                                                           
ViStatus _VI_FUNC hp3458a_CheckAttributeViSession (ViSession vi, ViConstString channelName, 
                                                    ViAttr attributeId, ViSession value)
{                                                                                                           
    return Ivi_CheckAttributeViSession (vi, channelName, attributeId, IVI_VAL_DIRECT_USER_CALL, 
                                        value);
}                                                                                                           

/**************************************************************************** 
 *  Function: hp3458a_GetNextCoercionRecord                            
 *  Purpose:  Get the next coercion record from the queue.           
 ****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetNextCoercionRecord (ViSession vi, ViInt32 bufferSize, ViChar record[])
{
    return Ivi_GetNextCoercionString (vi, bufferSize, record);
}

/*****************************************************************************
 * Function: hp3458a_LockSession and hp3458a_UnlockSession Functions                        
 * Purpose:  These functions enable the instrument driver user to lock the 
 *           session around a sequence of driver calls during which other
 *           execution threads must not disturb the instrument state.
 *                                                                          
 *           NOTE:  The callerHasLock parameter must be a local variable 
 *           initialized to VI_FALSE and passed by reference, or you can pass 
 *           VI_NULL.                     
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_LockSession (ViSession vi, ViBoolean *callerHasLock)  
{                                              
    return Ivi_LockSession(vi,callerHasLock);      
}                                              
ViStatus _VI_FUNC hp3458a_UnlockSession (ViSession vi, ViBoolean *callerHasLock) 
{                                              
    return Ivi_UnlockSession(vi,callerHasLock);    
}   

/*****************************************************************************
 * Function: hp3458a_GetErrorInfo and hp3458a_ClearErrorInfo Functions                       
 * Purpose:  These functions enable the instrument driver user to  
 *           get or clear the error information the driver associates with the
 *           IVI session.                                                        
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                         ViStatus *secondaryError, ViChar errorElaboration[256])  
{                                                                                                           
    return Ivi_GetErrorInfo(vi, primaryError, secondaryError, errorElaboration);                                
}                                                                                                           
ViStatus _VI_FUNC hp3458a_ClearErrorInfo (ViSession vi)                                                        
{                                                                                                           
    return Ivi_ClearErrorInfo (vi);                                                                             
}

/*****************************************************************************
 * Function: WriteInstrData and ReadInstrData Functions                      
 * Purpose:  These functions enable the instrument driver user to  
 *           write and read commands directly to and from the instrument.            
 *                                                                           
 *           Note:  These functions bypass the IVI attribute state caching.  
 *                  WriteInstrData invalidates the cached values for all 
 *                  attributes.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_WriteInstrData (ViSession vi, ViConstString writeBuffer)   
{   
    return Ivi_WriteInstrData (vi, writeBuffer);    
}   
ViStatus _VI_FUNC hp3458a_ReadInstrData (ViSession vi, ViInt32 numBytes, 
                                          ViChar rdBuf[], ViInt32 *bytesRead)  
{   
    return Ivi_ReadInstrData (vi, numBytes, rdBuf, bytesRead);   
}

/*****************************************************************************
 * Function: hp3458a_GetError and hp3458a_ClearError Functions                       
 * Purpose:  These functions enable the instrument driver user to  
 *           get or clear the error information the driver associates with the
 *           IVI session.                                                        
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetError (ViSession vi, 
                                     ViStatus *errorCode, 
                                     ViInt32 bufferSize,
                                     ViChar description[])  
{
    ViStatus error = VI_SUCCESS;
    ViStatus primary = VI_SUCCESS,
             secondary = VI_SUCCESS;
    ViChar   elaboration[256] = "";
    ViChar   errorMessage[1024] = "";
    ViChar  *appendPoint = errorMessage;
    ViInt32  actualSize = 0;
    ViBoolean locked = VI_FALSE;

    /* Lock Session */
    if (vi != 0)
        {
        checkErr( Ivi_LockSession(vi, &locked));
        }

    /* Test for nulls and acquire error data */
    if (bufferSize != 0)
        {
        if (errorCode == VI_NULL)
            {
            viCheckParm( IVI_ERROR_INVALID_PARAMETER, 2, "Null address for Error");
            }
        if (description == VI_NULL)
            {
            viCheckParm( IVI_ERROR_INVALID_PARAMETER, 4, "Null address for Description");
            }
        checkErr( Ivi_GetErrorInfo (vi, &primary, &secondary, elaboration));
        }

    else
        {
        checkErr( Ivi_GetAttributeViString(vi, VI_NULL, IVI_ATTR_ERROR_ELABORATION, 0, 256, elaboration));
        checkErr( Ivi_GetAttributeViInt32(vi, VI_NULL, IVI_ATTR_SECONDARY_ERROR, 0, &secondary));
        checkErr( Ivi_GetAttributeViInt32(vi, VI_NULL, IVI_ATTR_PRIMARY_ERROR, 0, &primary));
        }
        
    /* Format data */
    if (primary != VI_SUCCESS)
        {
        ViChar msg[256] = "";
        ViInt32 remaining = (ViInt32)(sizeof(errorMessage) - (appendPoint - errorMessage));
        ViInt32 written;
        checkErr( hp3458a_error_message (vi, primary, msg));
        written = snprintf(appendPoint, remaining, "Primary Error: (Hex 0x%08X) %s\n", primary, msg);
        if (written < 0 || written >= remaining)
            written = remaining - 1;
        appendPoint += written;
        }
    
    if (secondary != VI_SUCCESS)
        {
        ViChar msg[256] = "";
        ViInt32 remaining = (ViInt32)(sizeof(errorMessage) - (appendPoint - errorMessage));
        ViInt32 written;
        checkErr( hp3458a_error_message (vi, secondary, msg));
        written = snprintf(appendPoint, remaining, "Secondary Error: (Hex 0x%08X) %s\n", secondary, msg);
        if (written < 0 || written >= remaining)
            written = remaining - 1;
        appendPoint += written;
        }
    
    if (elaboration[0])
        {
        ViInt32 remaining = (ViInt32)(sizeof(errorMessage) - (appendPoint - errorMessage));
        snprintf(appendPoint, remaining, "Elaboration: %s", elaboration);
        }
    
    actualSize = (ViInt32)(strlen(errorMessage) + 1);
    
    /* Prepare return values */
    if (bufferSize == 0)
        {
        error = actualSize;
        }
    else 
        {
        if (bufferSize > 0)
            {
            if (actualSize > bufferSize)
                {
                error = actualSize;
                actualSize = bufferSize;
                }
            }
        memcpy(description, errorMessage, actualSize-1);
        description[actualSize-1] = '\0';
        }
    
    if (errorCode) 
        {
        *errorCode = primary;
        }
    
Error:
    /* Unlock Session */
    Ivi_UnlockSession (vi, &locked);
    return error;
}   

ViStatus _VI_FUNC hp3458a_ClearError (ViSession vi)                                                        
{                                                                                                           
    return Ivi_ClearErrorInfo (vi);                                                                             
}

/**************************************************************************** 
 *  Function: hp3458a_GetNextInterchangeWarning,
 *            hp3458a_ResetInterchangeCheck, and
 *            hp3458a_ClearInterchangeWarnings
 *  Purpose:  These functions allow the user to retrieve interchangeability
 *            warnings, reset the driver's interchangeability checking 
 *            state, and clear all previously logged interchangeability warnings.
 ****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetNextInterchangeWarning (ViSession vi, 
                                                      ViInt32 bufferSize, 
                                                      ViChar warnString[])
{
    return Ivi_GetNextInterchangeCheckString (vi, bufferSize, warnString);
}

ViStatus _VI_FUNC hp3458a_ResetInterchangeCheck (ViSession vi)
{
    return Ivi_ResetInterchangeCheck (vi);
}

ViStatus _VI_FUNC hp3458a_ClearInterchangeWarnings (ViSession vi)
{
    return Ivi_ClearInterchangeWarnings (vi);
}

/*****************************************************************************
 * Function: hp3458a_InvalidateAllAttributes
 * Purpose:  This function invalidates the cached value of all attributes.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_InvalidateAllAttributes (ViSession vi)
{
    return Ivi_InvalidateAllAttributes(vi);
}

/**************************************************************************** 
 *  Function: hp3458a_GetChannelName
 *  Purpose:  This function returns the highest-level channel name that
 *            corresponds to the specific driver channel string that is in
 *            the channel table at an index you specify.
 ****************************************************************************/
ViStatus _VI_FUNC hp3458a_GetChannelName (ViSession vi, ViInt32 index,
                                           ViInt32 bufferSize,
                                           ViChar name[])
{
   ViStatus         error = VI_SUCCESS;
   ViConstString    channelName;
   ViInt32          actualSize = 0;

    checkErr( Ivi_LockSession (vi, VI_NULL));
    
    if (bufferSize != 0)
        {
        if (name == VI_NULL)
            {
            viCheckParm( IVI_ERROR_INVALID_PARAMETER, 4, "Null address for Channel Name");
            }
        }
    
    /* Get channel name */
    viCheckParm( Ivi_GetNthChannelString (vi, index, &channelName), 2, "Index");
    
    actualSize = (ViInt32)(strlen(channelName) + 1);
    
    /* Prepare return values */
    if (bufferSize == 0)
        {
        error = actualSize;
        }
    else 
        {
        if (bufferSize > 0)
            {
            if (actualSize > bufferSize)
                {
                error = actualSize;
                actualSize = bufferSize;
                }
            }
        memcpy(name, channelName, actualSize-1);
        name[actualSize-1] = '\0';
        }

Error:    
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/*****************************************************************************
 * Function: hp3458a_ResetWithDefaults
 * Purpose:  This function resets the instrument and applies default settings
 *           from the IVI Configuration Store based on the logical name
 *           from which the session was created.
 *****************************************************************************/
ViStatus _VI_FUNC hp3458a_ResetWithDefaults (ViSession vi)
{
    ViStatus error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    checkErr( hp3458a_reset(vi));
    checkErr( Ivi_ApplyDefaultSetup(vi));
    
Error:
    Ivi_UnlockSession(vi, VI_NULL);
    return error;
}

/**************************************************************************** 
 *  Function: hp3458a_Disable
 *  Purpose:  This function places the instrument in a quiescent state as 
 *            quickly as possible.
 ****************************************************************************/
ViStatus _VI_FUNC hp3458a_Disable (ViSession vi)
{
    ViStatus error = VI_SUCCESS;
    
    checkErr( Ivi_LockSession (vi, VI_NULL));
    if (!Ivi_Simulating(vi)) {
        /*Place appropriate code here to disable the instrument.
		*/
    }

Error:
    Ivi_UnlockSession (vi, VI_NULL);
    return error;
}

/*****************************************************************************
 *-------------------- Utility Functions (Not Exported) ---------------------*
 *****************************************************************************/
static ViStatus hp3458a_GetActualRange (ViSession vi, ViSession io, 
                                         ViReal64 *value)
{
    ViStatus error = VI_NULL;
    ViChar   rdBuffer[BUFFER_SIZE];

    viCheckErr( viPrintf (io, "RANGE?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
    
Error:
    return error;
}

/*****************************************************************************
 * Function: hp3458a_CheckStatus                                                 
 * Purpose:  This function checks the status of the instrument to detect 
 *           whether the instrument has encountered an error.  This function  
 *           is called at the end of most exported driver functions.  If the    
 *           instrument reports an error, this function returns      
 *           IVI_ERROR_INSTR_SPECIFIC.  The user can set the 
 *           IVI_ATTR_QUERY_INSTR_STATUS attribute to VI_FALSE to disable this 
 *           check and increase execution speed.                                   
 *
 *           Note:  Call this function only when the session is locked.
 *****************************************************************************/
static ViStatus hp3458a_CheckStatus (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;

    if (Ivi_QueryInstrStatus (vi) && Ivi_NeedToCheckStatus (vi) && !Ivi_Simulating (vi))
        {
        checkErr( hp3458a_CheckStatusCallback (vi, Ivi_IOSession(vi)));
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_FALSE));
        }
        
Error:
    return error;
}

/*****************************************************************************
 * Function: hp3458a_WaitForOPC                                                  
 * Purpose:  This function waits for the instrument to complete the      
 *           execution of all pending operations.  This function is a        
 *           wrapper for the WaitForOPCCallback.  It can be called from 
 *           other instrument driver functions. 
 *
 *           The maxTime parameter specifies the maximum time to wait for
 *           operation complete in milliseconds.
 *
 *           Note:  Call this function only when the session is locked.
 *****************************************************************************/
static ViStatus hp3458a_WaitForOPC (ViSession vi, ViInt32 maxTime) 
{
    ViStatus    error = VI_SUCCESS;

    if (!Ivi_Simulating(vi))
        {
        ViInt32  oldOPCTimeout; 
        
        checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_OPC_TIMEOUT, 
                                           0, &oldOPCTimeout));
        Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_OPC_TIMEOUT,
                                 IVI_VAL_DONT_MARK_AS_SET_BY_USER, maxTime);

        error = hp3458a_WaitForOPCCallback (vi, Ivi_IOSession (vi));

        Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_OPC_TIMEOUT,
                                 IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                 oldOPCTimeout);
        viCheckErr( error);
        }
Error:
    return error;
}

/*****************************************************************************
 * Function: hp3458a_DefaultInstrSetup                                               
 * Purpose:  This function sends a default setup to the instrument.  The    
 *           hp3458a_reset function calls this function.  The 
 *           hp3458a_IviInit function calls this function when the
 *           user passes VI_FALSE for the reset parameter.  This function is 
 *           useful for configuring settings that other instrument driver 
 *           functions require.    
 *
 *           Note:  Call this function only when the session is locked.
 *****************************************************************************/
static ViStatus hp3458a_DefaultInstrSetup (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;
        
    /* Invalidate all attributes */
    checkErr( Ivi_InvalidateAllAttributes (vi));
    

    if (!Ivi_Simulating(vi))
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */

        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        
         /*  
            "END" always assert EOI
            "CSB" clears the status byte
            "EMASK" sets the error mask
            "RQS 255" sets the STB mask
            Sets MEM to FIFO mode, no other modes seem useful.
        */

        viCheckErr( viPrintf (io, "END ON;OFORMAT ASCII;QFORMAT NORM;CSB;"
                              "EMASK 32767;RQS 0;MEM FIFO;TARM HOLD;MFORMAT DREAL;"
                              "DEFEAT OFF;INBUF ON;"));
        }
        
    /* Make sure the instrument is not in a trigger source not supported by this driver. */        
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_TRIGGER_SOURCE,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_IMMEDIATE));
    
    /* Make sure the instrument is not in a sample trigger not supported by this driver. */        
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SAMPLE_TRIGGER,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_IMMEDIATE));
                                       
    /* Disable unused extensions */        
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_TRIGGER_COUNT,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER, 1));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SAMPLE_COUNT,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER, 1));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_AUTO_ZERO,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_AUTO_ZERO_OFF));

    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_REAL_TIME_MATH_A,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_A,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_B,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));

Error:
    return error;
}

/*****************************************************************************
 *------------------------ Global Session Callbacks -------------------------*
 *****************************************************************************/

/*****************************************************************************
 * Function: hp3458a_CheckStatusCallback                                               
 * Purpose:  This function queries the instrument to determine if it has 
 *           encountered an error.  If the instrument has encountered an 
 *           error, this function returns the IVI_ERROR_INSTRUMENT_SPECIFIC 
 *           error code.  This function is called by the 
 *           hp3458a_CheckStatus utility function.  The 
 *           Ivi_SetAttribute and Ivi_GetAttribute functions invoke this 
 *           function when the optionFlags parameter includes the
 *           IVI_VAL_DIRECT_USER_CALL flag.
 *           
 *           The user can disable calls to this function by setting the 
 *           IVI_ATTR_QUERY_INSTR_STATUS attribute to VI_FALSE.  The driver can 
 *           disable the check status callback for a particular attribute by 
 *           setting the IVI_VAL_DONT_CHECK_STATUS flag.
 *****************************************************************************/
static ViStatus _VI_FUNC hp3458a_CheckStatusCallback (ViSession vi, ViSession io)
{
    ViStatus    error = VI_SUCCESS;
    ViUInt16    esr = 0;
    ViChar      buf[BUFFER_SIZE];
    
    /* Query instrument status */
    viCheckErr( viPrintf (io, "STB?"));
    viCheckErr( viScanf (io, "%[^\n]", buf));
    if (sscanf(buf,"%hd", &esr) != 1)
        esr = 0;
   
    /* Convert status information into a message */
    if (esr & 32)
        viCheckErr( IVI_ERROR_INSTR_SPECIFIC);
            
Error:
    return error;
}

/*****************************************************************************
 * Function: hp3458a_WaitForOPCCallback                                               
 * Purpose:  This function waits until the instrument has finished processing 
 *           all pending operations.  This function is called by the 
 *           hp3458a_WaitForOPC utility function.  The IVI engine invokes
 *           this function in the following two cases:
 *           - Before invoking the read callback for attributes for which the 
 *             IVI_VAL_WAIT_FOR_OPC_BEFORE_READS flag is set.
 *           - After invoking the write callback for attributes for which the 
 *             IVI_VAL_WAIT_FOR_OPC_AFTER_WRITES flag is set.
 *****************************************************************************/
static ViStatus _VI_FUNC hp3458a_WaitForOPCCallback (ViSession vi, ViSession io)
{
    ViEvent     eventHandle;
    ViEventType outEventType;
    ViStatus    error = VI_SUCCESS;
    ViInt32     timeout;
    viCheckErr( viEnableEvent (io, VI_EVENT_SERVICE_REQ, VI_QUEUE, VI_NULL));

    viCheckErr( viPrintf (io, "CSB;"));
    viCheckErr( viPrintf (io, "RQS 16;"));

    /* wait for SRQ */
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_OPC_TIMEOUT, 
                                           0, &timeout));
        
    viCheckErr( viWaitOnEvent (io, VI_EVENT_SERVICE_REQ, timeout, &outEventType, &eventHandle));
    
    viCheckErr( viDisableEvent (io, VI_EVENT_SERVICE_REQ, VI_QUEUE));

    /* clean up after SRQ */
    viCheckErr( viClose (eventHandle));
    viCheckErr( viPrintf (io, "RQS 0;"));
    viCheckErr( viPrintf (io, "CSB;"));
    
Error:

    viDiscardEvents (io, VI_EVENT_SERVICE_REQ, VI_QUEUE);
    return error;
}


/*****************************************************************************
 * Function: hp3458a_GetActualResolution                                               
 * Purpose:  This function converts relative resolution to absolute resolution  
 *           precision based on the current manual range of the instrument. 
 *
 *           Note: Do not call this function if your instrument is set to the 
 *           value HP3458A_VAL_AUTO_RANGE_ON.
 *****************************************************************************/
static ViStatus hp3458a_GetActualResolution(ViSession vi, 
                                            ViReal64 relative, 
                                            ViReal64 *actual)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    range;

    checkErr (Ivi_GetAttributeViReal64 (vi, "", HP3458A_ATTR_RANGE, 0, &range));

    *actual = (relative*range) / 100;

Error:
    return error;
}

/*****************************************************************************
 * Function: hp3458a_GetRelativeResolution                                               
 * Purpose:  This function converts absoluter resolution to elative resolution  
 *
 *           Note: Do not call this function if your instrument is set to the 
 *           value HP3458A_VAL_AUTO_RANGE_ON.
 *****************************************************************************/
static ViStatus hp3458a_GetRelativeResolution(ViSession vi, 
                                                ViReal64 actual, 
                                                ViReal64 *relative)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    range;

    checkErr (Ivi_GetAttributeViReal64 (vi, "", HP3458A_ATTR_RANGE, 0, &range));

    *relative = (actual/range) * 100;

Error:
    return error;
}

/*****************************************************************************
 *----------------- Attribute Range Tables and Callbacks --------------------*
 *****************************************************************************/

/*- HP3458A_ATTR_ID_QUERY_RESPONSE -*/

static ViStatus _VI_FUNC hp3458aAttrIdQueryResponse_ReadCallback (ViSession vi, 
                                                                   ViSession io,
                                                                   ViConstString channelName, 
                                                                   ViAttr attributeId,
                                                                   const ViConstString cacheValue)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "ID?;"));
    viCheckErr( viScanf (io, "%[^\r]", rdBuffer));
    checkErr( Ivi_SetValInStringCallback (vi, attributeId, rdBuffer));
    
Error:
    return error;
}
    
/*- HP3458A_ATTR_SPECIFIC_DRIVER_REVISION -*/

static ViStatus _VI_FUNC hp3458aAttrSpecificDriverRevision_ReadCallback (ViSession vi, 
                                                                  ViSession io,
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId,
                                                                  const ViConstString cacheValue)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      driverRevision[256];
    
    snprintf (driverRevision, sizeof(driverRevision), 
             "Driver: hp3458a %d.%d, Compiler: %s %3.2f, "
             "Components: IVIEngine %.2f, VISA-Spec %.2f",
             HP3458A_MAJOR_VERSION , HP3458A_MINOR_VERSION, 
             IVI_COMPILER_NAME, IVI_COMPILER_VER_NUM, 
             IVI_ENGINE_MAJOR_VERSION + IVI_ENGINE_MINOR_VERSION/1000.0, 
             Ivi_ConvertVISAVer(VI_SPEC_VERSION));

    checkErr( Ivi_SetValInStringCallback (vi, attributeId, driverRevision));    
    
Error:
    return error;
}

/*- HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION -*/

static ViStatus _VI_FUNC hp3458aAttrFirmwareRevision_ReadCallback (ViSession vi, 
                                                                    ViSession io,
                                                                    ViConstString channelName, 
                                                                    ViAttr attributeId,
                                                                    const ViConstString cacheValue)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      instrRev[BUFFER_SIZE];
	
    
    if (!Ivi_Simulating(vi))                /* call only when locked */
        {
        ViSession   io = Ivi_IOSession(vi); /* call only when locked */
    
        checkErr( Ivi_SetNeedToCheckStatus (vi, VI_TRUE));
        viCheckErr( viPrintf (io, "REV?;"));
        /*viCheckErr( viScanf (io, "%#s", BUFFER_SIZE, instrRev));
		*/
		 viCheckErr( viScanf (io, "%[^\r]", instrRev)); 
		
        }
    else 
        {
            /* Simulate Instrument Revision Query */
        strncpy (instrRev, "No revision information available while simulating.", BUFFER_SIZE);
        instrRev[BUFFER_SIZE-1] = '\0';
        }

    checkErr( Ivi_SetValInStringCallback (vi, attributeId, instrRev));
    
Error:
    return error;
}
    
/*- HP3458A_ATTR_INSTRUMENT_MANUFACTURER -*/

static ViStatus _VI_FUNC hp3458aAttrInstrumentManufacturer_ReadCallback (ViSession vi, 
                                                                          ViSession io,
                                                                          ViConstString channelName, 
                                                                          ViAttr attributeId,
                                                                          const ViConstString cacheValue)
{
    ViStatus    error = VI_SUCCESS;

    /* The instrument cannot return the manufacturer name */
    checkErr( Ivi_SetValInStringCallback (vi, attributeId, "Hewlett-Packard"));
    
Error:
    return error;
}
    
/*- HP3458A_ATTR_INSTRUMENT_MODEL -*/

static ViStatus _VI_FUNC hp3458aAttrInstrumentModel_ReadCallback (ViSession vi, 
                                                                   ViSession io,
                                                                   ViConstString channelName, 
                                                                   ViAttr attributeId,
                                                                   const ViConstString cacheValue)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      idQ[BUFFER_SIZE];
    
    checkErr( Ivi_GetAttributeViString (vi, "", HP3458A_ATTR_ID_QUERY_RESPONSE,
                                        0, BUFFER_SIZE, idQ));

    checkErr( Ivi_SetValInStringCallback (vi, attributeId, idQ));
    
Error:
    return error;
}

/*- HP3458A_ATTR_FUNCTION -*/

static IviRangeTableEntry attrFunctionRangeTableEntries[] =
    {
        {HP3458A_VAL_DC_VOLTS, 0, 0, "DCV", 1},
        {HP3458A_VAL_AC_VOLTS, 0, 0, "ACV", 2},
        {HP3458A_VAL_DC_CURRENT, 0, 0, "DCI", 6},
        {HP3458A_VAL_AC_CURRENT, 0, 0, "ACI", 7},
        {HP3458A_VAL_2_WIRE_RES, 0, 0, "OHM", 4},
        {HP3458A_VAL_4_WIRE_RES, 0, 0, "OHMF", 5},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS, 0, 0, "ACDCV", 3},
        {HP3458A_VAL_AC_PLUS_DC_CURRENT, 0, 0, "ACDCI", 8},
        {HP3458A_VAL_FREQ, 0, 0, "FREQ", 9},
        {HP3458A_VAL_PERIOD, 0, 0, "PER", 10},
        {HP3458A_VAL_AC_VOLTS_RNDM, 0, 0, "ACV", 2},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM, 0, 0, "ACDCV", 3},
        {HP3458A_VAL_AC_VOLTS_SYNC, 0, 0, "ACV", 2},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC, 0, 0, "ACDCV", 3},
        {HP3458A_VAL_AC_CPL_DIRECT, 0, 0, "DSAC", 11},
        {HP3458A_VAL_DC_CPL_DIRECT, 0, 0, "DSDC", 12},
        {HP3458A_VAL_AC_CPL_SUB, 0, 0, "SSAC", 13},
        {HP3458A_VAL_DC_CPL_SUB, 0, 0, "SSDC", 14},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrFunctionRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrFunctionRangeTableEntries,
    };

static IviRangeTableEntry attr_ACV_FunctionRangeTableEntries[] =
    {
        {HP3458A_VAL_AC_VOLTS, 0, 0, "ANA", 1},
        {HP3458A_VAL_AC_VOLTS_RNDM, 0, 0, "RNDM", 2},
        {HP3458A_VAL_AC_VOLTS_SYNC, 0, 0, "SYNC", 3},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attr_ACV_FunctionRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attr_ACV_FunctionRangeTableEntries,
    };

static IviRangeTableEntry attr_ACDCV_FunctionRangeTableEntries[] =
    {
        {HP3458A_VAL_AC_PLUS_DC_VOLTS, 0, 0, "ANA", 1},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM, 0, 0, "RNDM", 2},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC, 0, 0, "SYNC", 3},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attr_ACDCV_FunctionRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attr_ACDCV_FunctionRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrFunction_WriteCallback (ViSession vi, 
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViInt32 value)
{
    ViStatus error = VI_SUCCESS;
    ViString mainCmd, secondCmd;             
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrFunctionRangeTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &mainCmd,
                                              VI_NULL));
    
    switch (value)
        {
        case HP3458A_VAL_AC_VOLTS:
        case HP3458A_VAL_AC_VOLTS_RNDM:
        case HP3458A_VAL_AC_VOLTS_SYNC:
            viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attr_ACV_FunctionRangeTable,
                                                      VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                                      &secondCmd, VI_NULL));
            viCheckErr( viPrintf (io, "%s;SETACV %s;", mainCmd, secondCmd));
            break;
        case HP3458A_VAL_AC_PLUS_DC_VOLTS:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
            viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attr_ACDCV_FunctionRangeTable,
                                                      VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                                      &secondCmd, VI_NULL));
            viCheckErr( viPrintf (io, "%s;SETACV %s;", mainCmd, secondCmd));
            break;
        default:
            viCheckErr( viPrintf (io, "%s;", mainCmd));
            break;
        }
        
    /* 
        For the sub-sampling measurement functions, the following attributes
        are invalidated:
        1) Trigger source is restricted to immediate.
        2) Trigger count is restricted to 1
        3) Sample trigger is restricted to interval
    */
    if (value == HP3458A_VAL_AC_CPL_SUB || value == HP3458A_VAL_DC_CPL_SUB)
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_TRIGGER_SOURCE));
        checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_TRIGGER_COUNT, IVI_VAL_SET_CACHE_ONLY, 1));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_TRIGGER_COUNT));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_SAMPLE_TRIGGER));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_SAMPLE_COUNT));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_SAMPLE_INTERVAL));
        }
    else
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_SWEEP_INTERVAL));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_SWEEP_COUNT));
        }

    /* 
        We want the math operations to be disable whenever the measurement function is changed. To 
        make sure that an inappropriate math operation is not enabled for the new measurement function.
        The DMM doe not automatically disable inappropriate math operations. 
    */
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_REAL_TIME_MATH_A,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_A,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_B,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER,
                                       HP3458A_VAL_MATH_OFF));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrFunction_ReadCallback (ViSession vi, 
                                                            ViSession io, 
                                                            ViConstString channelName, 
                                                            ViAttr attributeId, 
                                                            ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  returnValue;              
       
    viCheckErr( viPrintf (io, "FUNC?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnValue);
    
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnValue, &attrFunctionRangeTable,
                                                 value, VI_NULL, VI_NULL,
                                                 VI_NULL, VI_NULL));
                                                 
    if (*value == HP3458A_VAL_AC_VOLTS || *value == HP3458A_VAL_AC_PLUS_DC_VOLTS)
        {
        viCheckErr( viPrintf (io, "SETACV?;"));
        viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
        Scan (rdBuffer, "%d[b4]", &returnValue);

        if (*value == HP3458A_VAL_AC_VOLTS)
            viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnValue,
                                                         &attr_ACV_FunctionRangeTable,
                                                         value, VI_NULL, VI_NULL, VI_NULL,
                                                         VI_NULL));
        else 
            viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnValue,
                                                         &attr_ACDCV_FunctionRangeTable,
                                                         value, VI_NULL, VI_NULL, VI_NULL,
                                                         VI_NULL));
        }        

Error:
    return error;
}

/*- HP3458A_ATTR_FREQ_SOURCE -*/

static IviRangeTableEntry attrFsourceTableEntries[] =
    {
        {HP3458A_VAL_AC_VOLTS, 0, 0, "ACV", 2},
        {HP3458A_VAL_AC_PLUS_DC_VOLTS, 0, 0, "ACDCV", 3},
        {HP3458A_VAL_AC_CURRENT, 0, 0, "ACI", 7},
        {HP3458A_VAL_AC_PLUS_DC_CURRENT, 0, 0, "ACDCI", 8},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrFsourceTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrFsourceTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrFreqSource_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     funcValue;
    
    viCheckErr( viPrintf (io, "FSOURCE?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &funcValue);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (funcValue, &attrFsourceTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrFreqSource_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string;

    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrFsourceTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &string,
                                              VI_NULL));
    viCheckErr( viPrintf (io, "FSOURCE %s;", string));

Error:
    return error;
}

/*- HP3458A_ATTR_RANGE -*/

static IviRangeTableEntry attrDCVoltageRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {0.0, 0.1, 0.1, "", -1},
        {0.1, 1.0, 1.0, "", -1},
        {1.0, 10.0, 10.0, "", -1},
        {10.0, 100.0, 100.0, "", -1},
        {100.0, 1000.0, 1000.0, "", -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrDCVoltageRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrDCVoltageRangeTableEntries,
    };

static IviRangeTableEntry attrACVoltageRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {0.0, 0.01, 0.01, "", -1},
        {0.01, 0.1, 0.1, "", -1},
        {0.1, 1.0, 1.0, "", -1},
        {1.0, 10.0, 10.0, "", -1},
        {10.0, 100.0, 100.0, "", -1},
        {100.0, 1000.0, 1000.0, "", -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrACVoltageRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrACVoltageRangeTableEntries,
    };

static IviRangeTableEntry attrDCCurrentRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {0.0, 1.0E-7, 1.0E-7, "", -1},
        {1.0E-7, 1.0E-6, 1.0E-6, "", -1},
        {1.0E-6, 1.0E-5, 1.0E-5, "", -1},
        {1.0E-5, 1.0E-4, 1.0E-4, "", -1},
        {1.0E-4, 1.0E-3, 1.0E-3, "", -1},
        {1.0E-3, 0.01, 0.01, "", -1},
        {0.01, 0.1, 0.1, "", -1},
        {0.1, 1.0, 1.0, "", -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrDCCurrentRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrDCCurrentRangeTableEntries,
    };

static IviRangeTableEntry attrACCurrentRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {0.0, 1.0E-4, 1.0E-4, "", -1},
        {1.0E-4, 1.0E-3, 1.0E-3, "", -1},
        {1.0E-3, 0.01, 0.01, "", -1},
        {0.01, 0.1, 0.1, "", -1},
        {0.1, 1.0, 1.0, "", -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrACCurrentRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrACCurrentRangeTableEntries,
    };

static IviRangeTableEntry attrResistanceRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {0.0, 10.0, 10.0, "", -1},
        {10.0, 100.0, 100.0, "", -1},
        {100.0, 1000.0, 1000.0, "", -1},
        {1000.0, 1.0E4, 1.0E4, "", -1},
        {1.0E4, 1.0E5, 1.0E5, "", -1},
        {1.0E5, 1.0E6, 1.0E6, "", -1},
        {1.0E6, 1.0E7, 1.0E7, "", -1},
        {1.0E7, 1.0E8, 1.0E8, "", -1},
        {1.0E8, 1.0E9, 1.0E9, "", -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrResistanceRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrResistanceRangeTableEntries,
    };

static IviRangeTableEntry attrDSSSRangeTableEntries[] =
    {
        {0.0,               0.01,               0.01,               "",    -1},
        {0.01,              0.1,                0.1,                "",    -1},
        {0.1,               1.0,                1.0,                "",    -1},
        {1.0,               10.0,               10.0,               "",    -1},
        {10.0,              100.0,              100.0,              "",    -1},
        {100.0,             1000.0,             1000.0,             "",    -1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
        
    };
static IviRangeTable attrDSSSRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrDSSSRangeTableEntries,
    };

static IviRangeTableEntry attrAutoRangeTableEntries[] =
    {
        {HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, HP3458A_VAL_AUTO_RANGE_ON, "ON", 1},
        {HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, HP3458A_VAL_AUTO_RANGE_OFF, "OFF", 0},
        {HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, HP3458A_VAL_AUTO_RANGE_ONCE, "ONCE", 2},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
static IviRangeTable attrAutoRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        "",
        attrAutoRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrRange_ReadCallback (ViSession vi, 
                                                         ViSession io, 
                                                         ViConstString channelName, 
                                                         ViAttr attributeId, 
                                                         ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  returnValue, func;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));
    
    switch (func)
        {       
        case HP3458A_VAL_AC_CPL_DIRECT:     /* Auto-range does not operate on these functions. */
        case HP3458A_VAL_DC_CPL_DIRECT:
        case HP3458A_VAL_AC_CPL_SUB:
        case HP3458A_VAL_DC_CPL_SUB:
            checkErr (hp3458a_GetActualRange (vi, io, value));
            break;
        default:
            /* Determine if the DMM is auto ranging */
            viCheckErr( viPrintf (io, "ARANGE?;"));
            viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
            Scan (rdBuffer, "%d[b4]", &returnValue);
            viCheckErr( Ivi_GetViReal64EntryFromCmdValue (returnValue, &attrAutoRangeTable,
                                                         value, VI_NULL, VI_NULL, VI_NULL,
                                                         VI_NULL));

            /* Once is an unstable value, therefore must keep invalidating until it goes to off. */
            if (*value == HP3458A_VAL_AUTO_RANGE_ONCE)
                checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_RANGE));
            else if (*value == HP3458A_VAL_AUTO_RANGE_OFF)
                checkErr (hp3458a_GetActualRange (vi, io, value));
            break;                
        }
        
Error:
    return error;
}
    
static ViStatus _VI_FUNC hp3458aAttrRange_WriteCallback (ViSession vi, 
                                                          ViSession io, 
                                                          ViConstString channelName, 
                                                          ViAttr attributeId, 
                                                          ViReal64 value)
{
    ViStatus error = VI_SUCCESS;
    ViString string;

    if (value < 0.0)
        {
        viCheckErr( Ivi_GetViReal64EntryFromValue (value, &attrAutoRangeTable, VI_NULL,
                                                   VI_NULL, VI_NULL, VI_NULL, &string,
                                                   VI_NULL));
        viCheckErr( viPrintf (io, "ARANGE %s;", string));
                                                   
        if (value == HP3458A_VAL_AUTO_RANGE_ONCE || value == HP3458A_VAL_AUTO_RANGE_OFF)                                                   
            checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_RANGE));
        }
    else
        {
        viCheckErr( viPrintf (io, "RANGE %lf;", value));
        }

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrRange_RangeTableCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               IviRangeTablePtr *rangeTablePtr)
{
    ViStatus         error = VI_SUCCESS;
    IviRangeTablePtr tblPtr = VI_NULL;
    ViInt32 funcAttr, fsourceAttr;

    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &funcAttr));
                                
    switch (funcAttr) 
        {
        case HP3458A_VAL_DC_VOLTS:
            tblPtr = &attrDCVoltageRangeTable;
            break;
        case HP3458A_VAL_AC_VOLTS:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS:                     
        case HP3458A_VAL_AC_VOLTS_RNDM:
        case HP3458A_VAL_AC_VOLTS_SYNC:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
            tblPtr = &attrACVoltageRangeTable;
            break;
        case HP3458A_VAL_DC_CPL_DIRECT:
        case HP3458A_VAL_AC_CPL_DIRECT:
        case HP3458A_VAL_DC_CPL_SUB:
        case HP3458A_VAL_AC_CPL_SUB:
            tblPtr = &attrDSSSRangeTable;
            break;
        case HP3458A_VAL_DC_CURRENT:
            tblPtr = &attrDCCurrentRangeTable;
            break;
        case HP3458A_VAL_AC_CURRENT:
        case HP3458A_VAL_AC_PLUS_DC_CURRENT:
            tblPtr = &attrACCurrentRangeTable;      
            break;
        case HP3458A_VAL_2_WIRE_RES:
        case HP3458A_VAL_4_WIRE_RES:
            tblPtr = &attrResistanceRangeTable;           
            break;
        case HP3458A_VAL_FREQ:
        case HP3458A_VAL_PERIOD:
            /* get FSOURCE attribute, and set to corresponding table */
            checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FREQ_SOURCE, 0, &fsourceAttr));
            switch (fsourceAttr) 
                {
                case HP3458A_VAL_AC_VOLTS:
                case HP3458A_VAL_AC_PLUS_DC_VOLTS:
                    tblPtr = &attrACVoltageRangeTable;                  
                    break;
                case HP3458A_VAL_AC_CURRENT:
                case HP3458A_VAL_AC_PLUS_DC_CURRENT:
                    tblPtr = &attrACCurrentRangeTable;
                    break;
                }   
            break;
        }
      
Error:
    *rangeTablePtr = tblPtr;
    return error;
}

/*- HP3458A_ATTR_AUTO_RANGE_VALUE -*/

static ViStatus _VI_FUNC hp3458aAttrAutoRangeValue_ReadCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 *value)
{
    return hp3458a_GetActualRange (vi, io, value);
}


/*- HP3458A_ATTR_RESOLUTION_ABSOLUTE -*/

static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_CheckCallback (ViSession vi,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    range,relativeRes;
    
    
    checkErr (Ivi_GetAttributeViReal64 (vi, "", HP3458A_ATTR_RANGE, 0, &range));
    if (range == HP3458A_VAL_AUTO_RANGE_ON)
        viCheckErrElab (IVI_ERROR_INVALID_VALUE, "Cannot set absolute resolution while auto-ranging.");
    
    checkErr (hp3458a_GetRelativeResolution (vi, value, &relativeRes));
                                    
    error = Ivi_DefaultCheckCallbackViReal64 (vi, "", HP3458A_ATTR_RELATIVE_RESOLUTION, relativeRes);
    
    if (error == 0xBFFA0010)   /* invalid value */
        viCheckErrElab(error,"Invalid resolution value based on current range setting.");
    else viCheckErr(error);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_CoerceCallback (ViSession vi,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value,
                                                                     ViReal64 *coercedValue)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    relativeRes, relativeCoerced, actualCoerced = 0.0;
    
    /* Get the relative resolution corresponding to the actual resolution the user passes */
    checkErr(hp3458a_GetRelativeResolution (vi, value, &relativeRes));

    /* Coerce the relative resolution */
    checkErr (Ivi_DefaultCoerceCallbackViReal64 (vi, "", HP3458A_ATTR_RELATIVE_RESOLUTION, 
                                                    relativeRes, &relativeCoerced));

    /* Convert back to the actual resolution to get the coerced actual resolution */
    checkErr(hp3458a_GetActualResolution (vi, relativeCoerced, &actualCoerced));
    

Error:
    *coercedValue = actualCoerced;
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    relativeRes;
    
    checkErr(hp3458a_GetRelativeResolution (vi, value, &relativeRes));
    checkErr(Ivi_SetAttributeViReal64 (vi,"", HP3458A_ATTR_RELATIVE_RESOLUTION, 0, relativeRes));

Error:
    return error;
}


static ViStatus _VI_FUNC hp3458aAttrResolutionAbsolute_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    relativeRes, actualRes= 0.0;
    
    checkErr(Ivi_GetAttributeViReal64 (vi,"", HP3458A_ATTR_RELATIVE_RESOLUTION, 0, &relativeRes));
    checkErr(hp3458a_GetActualResolution (vi, relativeRes, &actualRes));

Error:
    *value  = actualRes;
    return error;
}


/*- HP3458A_ATTR_RELATIVE_RESOLUTION =*/

static IviRangeTableEntry attrRelativeResolutionRangeTableEntries[] =
    {
        {0.1, 1, 0.1, "", 0},
        {0.01, 0.1, 0.01, "", 0},
        {0.001, 0.01, 0.001, "", 0},
        {0.0001, 0.001, 0.0001, "", 0},
        {0.00001, 0.0001, 0.00001, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrRelativeResolutionRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrRelativeResolutionRangeTableEntries,
    };

static IviRangeTableEntry attrSyncRelativeResolutionRangeTableEntries[] =
    {
        {1, 1, 1, "", 0},
        {0.1, 1, 0.1, "", 0},
        {0.01, 0.1, 0.01, "", 0},
        {0.001, 0.01, 0.001, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrSyncRelativeResolutionRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrSyncRelativeResolutionRangeTableEntries,
    };

static IviRangeTableEntry attrRandomRelativeResolutionRangeTableEntries[] =
    {
        {0.01, 1, 0.01, "", 0},     /* Fixed 4.5 digits corresponds to relative resolution of .01 */
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrRandomRelativeResolutionRangeTable =
    {
        IVI_VAL_COERCED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrRandomRelativeResolutionRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_RangeTableCallback (ViSession vi,
                                                                           ViConstString channelName,
                                                                           ViAttr attributeId,
                                                                           IviRangeTablePtr *rangeTablePtr)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     function;
    IviRangeTablePtr tblPtr = VI_NULL;    
    
    checkErr (Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &function));

    switch (function) 
    {
        case HP3458A_VAL_DC_VOLTS:                                         
        case HP3458A_VAL_AC_VOLTS:                        
        case HP3458A_VAL_DC_CURRENT:                    
        case HP3458A_VAL_AC_CURRENT:                    
        case HP3458A_VAL_2_WIRE_RES:                    
        case HP3458A_VAL_4_WIRE_RES:                             
        case HP3458A_VAL_FREQ:                                         
        case HP3458A_VAL_PERIOD:                                     
        case HP3458A_VAL_AC_PLUS_DC_VOLTS:                 
        case HP3458A_VAL_AC_PLUS_DC_CURRENT:  

            tblPtr = &attrRelativeResolutionRangeTable;
            break;
            
        case HP3458A_VAL_AC_VOLTS_SYNC:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
        
            tblPtr = &attrSyncRelativeResolutionRangeTable;
            break;

        case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:         /* fixed resolution of 4.5 digits */
        case HP3458A_VAL_AC_VOLTS_RNDM:    
        case HP3458A_VAL_AC_CPL_DIRECT:
        case HP3458A_VAL_DC_CPL_DIRECT:             
        case HP3458A_VAL_AC_CPL_SUB:                
        case HP3458A_VAL_DC_CPL_SUB:                
        
            tblPtr = &attrRandomRelativeResolutionRangeTable;
            break;
        
        default:
            viCheckErr (IVI_ERROR_INVALID_CONFIGURATION);
    }
    
Error:
    *rangeTablePtr = tblPtr;
    return error;
}


static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf( io, "RES %Lf;", value));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrRelativeResolution_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    tmp = 0.0;
    ViChar      rdBuffer[BUFFER_SIZE]; 
    
    viCheckErr( viPrintf( io, "RES?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", &tmp);

Error:
    *value = tmp;
    return error;
}


/*- HP3458A_ATTR_TRIGGER_SOURCE -*/

static IviRangeTableEntry attrTriggerSourceRangeTableEntries[] =
    {
        {HP3458A_VAL_IMMEDIATE, 0, 0, "AUTO", 1},
        {HP3458A_VAL_EXTERNAL, 0, 0, "EXT", 2},
        {HP3458A_VAL_LEVEL, 0, 0, "LEVEL", 7},
        {HP3458A_VAL_LINE, 0, 0, "LINE", 8},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrTriggerSourceRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrTriggerSourceRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrTriggerSource_ReadCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  trig, function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));
    
    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_TRIGGER_SOURCE "
                        "attribute with sub-sampling measurement functions.");

    viCheckErr( viPrintf (io, "TRIG?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &trig);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (trig, &attrTriggerSourceRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrTriggerSource_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    cmd;

    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrTriggerSourceRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &cmd, VI_NULL));
    viCheckErr( viPrintf (io, "TRIG %s;", cmd));
 
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrTriggerSource_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value)
{
    ViStatus error = VI_NULL;
    ViInt32  function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));
    
    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_TRIGGER_SOURCE "
                        "attribute with sub-sampling measurement functions.");

    checkErr( Ivi_DefaultCheckCallbackViInt32 (vi, VI_NULL, HP3458A_ATTR_TRIGGER_SOURCE, value));

    if (value == HP3458A_VAL_LEVEL)
        {
        switch (function)
            {
            case HP3458A_VAL_DC_VOLTS:
            case HP3458A_VAL_AC_CPL_DIRECT:
            case HP3458A_VAL_DC_CPL_DIRECT:
                break;
            default:
                viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot set "
                                "trigger source to Level with current measurement function.");
                break;
            }
        }
    
    else if (value == HP3458A_VAL_LINE)
        {
        switch (function)
            {
            case HP3458A_VAL_AC_VOLTS_RNDM:
            case HP3458A_VAL_AC_VOLTS_SYNC:
            case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:
            case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
            case HP3458A_VAL_FREQ:
            case HP3458A_VAL_PERIOD:
                viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot set "
                                "trigger source to Line with current measurement function.");
                break;                                
            }
        }
    
Error:
    return error;
}

/*- HP3458A_ATTR_AC_MIN_FREQ -*/
  
static IviRangeTableEntry attrAcFreq_Analog_RangeTableEntries[] =
    { 
        {10.0,   2.0E6,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_Analog_RangeTable =       
    {
        IVI_VAL_RANGED,                 
        VI_TRUE,                       
        VI_TRUE,                       
        VI_NULL,                        
        attrAcFreq_Analog_RangeTableEntries,      
    };

static IviRangeTableEntry attrAcFreq_Sync_RangeTableEntries[] =
    { 
        {1.0,   10.0E6,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_Sync_RangeTable =       
    {
        IVI_VAL_RANGED,                 
        VI_TRUE,                       
        VI_TRUE,                       
        VI_NULL,                        
        attrAcFreq_Sync_RangeTableEntries,      
    };

static IviRangeTableEntry attrAcFreq_Random_RangeTableEntries[] =
    { 
        {20.0,   10.0E6,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_Random_RangeTable =       
    {
        IVI_VAL_RANGED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrAcFreq_Random_RangeTableEntries,      
    };

static IviRangeTableEntry attrAcFreq_ACI_ACDCI_RangeTableEntries[] =
    { 
        {10.0,   100.0E3,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_ACI_ACDCI_RangeTable =       
    {
        IVI_VAL_RANGED,                 
        VI_TRUE,                       
        VI_TRUE,                       
        VI_NULL,                        
        attrAcFreq_ACI_ACDCI_RangeTableEntries,      
    };

static IviRangeTableEntry attrAcFreq_FREQ_PERIOD_1_RangeTableEntries[] =
    { 
        {1.0,   10.0E6,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_FREQ_PERIOD_1_RangeTable =       
    {
        IVI_VAL_RANGED,                 
        VI_TRUE,                       
        VI_TRUE,                       
        VI_NULL,
        attrAcFreq_FREQ_PERIOD_1_RangeTableEntries,      
    };

static IviRangeTableEntry attrAcFreq_FREQ_PERIOD_2_RangeTableEntries[] =
    { 
        {1.0,   100.0E3,    0,      "",     0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAcFreq_FREQ_PERIOD_2_RangeTable =       
    {
        IVI_VAL_RANGED,                 
        VI_TRUE,                       
        VI_TRUE,                       
        VI_NULL,                        
        attrAcFreq_FREQ_PERIOD_2_RangeTableEntries,      
    };

static ViStatus _VI_FUNC hp3458aAttrAcMinFreq_WriteCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 value)
{
    ViStatus error = VI_SUCCESS;
    ViReal64 maxFreq;
    
    checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL, IVIDMM_ATTR_AC_MAX_FREQ, 0,
                                        &maxFreq));
    viCheckErr( viPrintf (io, "ACBAND %Lf,%Lf;", value, maxFreq));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrAcMinFreq_ReadCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];

    viCheckErr( viPrintf (io, "ACBAND?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrAcFreq_RangeTableCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               IviRangeTablePtr *rangeTablePtr)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     func, fSource;
    IviRangeTablePtr    tblPtr = VI_NULL;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));
    
    switch (func)
        {
        case HP3458A_VAL_AC_VOLTS:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS:
            tblPtr = &attrAcFreq_Analog_RangeTable;
            break;
        case HP3458A_VAL_AC_VOLTS_RNDM:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:
            tblPtr = &attrAcFreq_Random_RangeTable;
            break;
        case HP3458A_VAL_AC_VOLTS_SYNC:
        case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
            tblPtr = &attrAcFreq_Sync_RangeTable;
            break;
        case HP3458A_VAL_AC_CURRENT:
        case HP3458A_VAL_AC_PLUS_DC_CURRENT:
            tblPtr = &attrAcFreq_ACI_ACDCI_RangeTable;
            break;
        case HP3458A_VAL_FREQ:
        case HP3458A_VAL_PERIOD:
            checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FREQ_SOURCE, 0, &fSource));
            
            if (fSource == HP3458A_VAL_AC_VOLTS || fSource == HP3458A_VAL_AC_PLUS_DC_VOLTS)
                tblPtr = &attrAcFreq_FREQ_PERIOD_1_RangeTable;
            else
                tblPtr = &attrAcFreq_FREQ_PERIOD_2_RangeTable;
            break;
        default:
            viCheckErrElab (IVI_ERROR_INVALID_CONFIGURATION, "Cannot access AC "
                            "Min or AC Max Frequency during non-AC measurement functions");
            break;
        }

Error:
    *rangeTablePtr = tblPtr;
    return error;
}

/*- HP3458A_ATTR_AC_MAX_FREQ -*/

static ViStatus _VI_FUNC hp3458aAttrAcMaxFreq_WriteCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 value)
{
    ViStatus error = VI_SUCCESS;
    ViReal64 minFreq;
    
    checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL, IVIDMM_ATTR_AC_MIN_FREQ, 0,
                                        &minFreq));
    viCheckErr( viPrintf (io, "ACBAND %Lf,%Lf;", minFreq, value));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrAcMaxFreq_ReadCallback (ViSession vi, 
                                                              ViSession io, 
                                                              ViConstString channelName, 
                                                              ViAttr attributeId, 
                                                              ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];

    viCheckErr( viPrintf (io, "ACBAND?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f[dx]%f", value);
    
Error:
    return error;
}

/*- HP3458A_ATTR_APERTURE_TIME -*/

static IviRangeTableEntry attrApertureTimeRangeTableEntries[] =         /* In NPLCs */
    { 
        {0.0,   1000.0,    0,          "",         0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrApertureTimeRangeTable =       
    {
        IVI_VAL_RANGED,                     
        VI_TRUE,                           
        VI_TRUE,                           
        VI_NULL,                            
        attrApertureTimeRangeTableEntries,      
    };
    
static ViStatus _VI_FUNC hp3458aAttrApertureTime_CoerceCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value,
                                                                 ViReal64 *coercedValue)
{
    if (1.0 <= value && value <= 10.0)          /* Round to the next higher 1 PLC step */
        *coercedValue = ceil (value);
    else if (10.0 < value && value <= 1000.0)   /* Round to the next higher 10 PLC step */
        {
        ViInt32 remainder;        
        
        value = ceil (value);
        
        if ((remainder = ((ViInt32)value) % 10) != 0)        /* If there is a remainder value */
            *coercedValue = value + (10.0 - (ViReal64)remainder);
        else
            *coercedValue = value;
        }
    else
        *coercedValue = value;

    return VI_SUCCESS;
}

static ViStatus _VI_FUNC hp3458aAttrApertureTime_CheckCallback (ViSession vi,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    checkErr( Ivi_DefaultCheckCallbackViReal64 (vi, VI_NULL,
                                                HP3458A_ATTR_APERTURE_TIME,
                                                value));
    
Error:
    return error;
}
static ViStatus _VI_FUNC hp3458aAttrApertureTime_ReadCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "NPLC?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrApertureTime_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "NPLC %Lf;", value));

Error:
    return error;
}

/*- HP3458A_ATTR_AUTO_ZERO -*/

static IviRangeTableEntry attrAutoZeroRangeTableEntries[] =
    { 
        {HP3458A_VAL_AUTO_ZERO_OFF,   0,   0,   "OFF",  0},
        {HP3458A_VAL_AUTO_ZERO_ON,    0,   0,   "ON",   1},
        {HP3458A_VAL_AUTO_ZERO_ONCE,  0,   0,   "ONCE", 2},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrAutoZeroRangeTable =
    {
        IVI_VAL_DISCRETE,                   
        VI_FALSE,                           
        VI_FALSE,                           
        VI_NULL,                            
        attrAutoZeroRangeTableEntries,      
    };
    
static ViStatus _VI_FUNC hp3458aAttrAutoZero_WriteCallback (ViSession vi, 
                                                             ViSession io, 
                                                             ViConstString channelName, 
                                                             ViAttr attributeId, 
                                                             ViInt32 value)
{
    ViStatus error = VI_SUCCESS;
    ViString string;
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrAutoZeroRangeTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &string,
                                              VI_NULL));
    viCheckErr( viPrintf (io, "AZERO %s;", string));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrAutoZero_ReadCallback (ViSession vi, 
                                                            ViSession io, 
                                                            ViConstString channelName, 
                                                            ViAttr attributeId, 
                                                            ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  autoZero;
    
    viCheckErr( viPrintf (io, "AZERO?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &autoZero);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (autoZero, &attrAutoZeroRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));
  
Error:
    return error;
}

/*- HP3458A_ATTR_POWERLINE_FREQ -*/

static IviRangeTableEntry attrPowerlineFreqRangeTableEntries[] =
    { 
        {45.0,                  65.0,                  0,   "",    0},
        {360.0,                 440.0,                 0,   "",    0},
        {HP3458A_VAL_LINE_FREQ, HP3458A_VAL_LINE_FREQ, 0, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrPowerlineFreqRangeTable =       
    {
        IVI_VAL_RANGED,                   
        VI_FALSE,                           
        VI_FALSE,                           
        VI_NULL,                            
        attrPowerlineFreqRangeTableEntries, 
    };

static ViStatus _VI_FUNC hp3458aAttrPowerlineFreq_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 value)
{
    ViStatus error = VI_SUCCESS;

    if (value == HP3458A_VAL_LINE_FREQ)
        viCheckErr( viPrintf (io, "LFREQ LINE;")); 
    else
        viCheckErr( viPrintf (io, "LFREQ %lf;", value)); 
        
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrPowerlineFreq_ReadCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io,"LFREQ?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
    
Error:
    return error;
}

/*- HP3458A_ATTR_SAMPLE_TRIGGER -*/

static IviRangeTableEntry attrSampleTriggerRangeTableEntries[] =
    {
        {HP3458A_VAL_IMMEDIATE, 0, 0, "AUTO", 1},
        {HP3458A_VAL_EXTERNAL, 0, 0, "EXT", 2},
        {HP3458A_VAL_INTERVAL, 0, 0, "TIMER", 6},
        {HP3458A_VAL_LEVEL, 0, 0, "LEVEL", 7},
        {HP3458A_VAL_LINE, 0, 0, "LINE", 8},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrSampleTriggerRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrSampleTriggerRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_ReadCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     trig, function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));

    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_SAMPLE_TRIGGER "
                        "attribute with sub-sampling measurement functions.");

    viCheckErr( viPrintf (io, "NRDGS?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[xdb4]%d[b4]", &trig);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (trig, &attrSampleTriggerRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_WriteCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViInt32 value)
{
    ViStatus      error = VI_SUCCESS;
    ViString      cmd;
    ViInt32       sampleCount;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_SAMPLE_COUNT, 0, &sampleCount));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrSampleTriggerRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &cmd, VI_NULL));

    viCheckErr( viPrintf (io, "NRDGS %ld,%s;", sampleCount, cmd));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSampleTrigger_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value)
{
    ViStatus error = VI_NULL;
    ViInt32  function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));

    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_SAMPLE_TRIGGER "
                        "attribute with sub-sampling measurement functions.");

    checkErr( Ivi_DefaultCheckCallbackViInt32 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_TRIGGER, value));
    
    /* The level sample event can only be used for DC voltoage and direct-sampled measurements. */
    if (value == HP3458A_VAL_LEVEL)
        {
        switch (function)
            {
            case HP3458A_VAL_DC_VOLTS:
            case HP3458A_VAL_AC_CPL_DIRECT:
            case HP3458A_VAL_DC_CPL_DIRECT:
                break;
            default:
                viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot set "
                                "trigger source to Level with current measurement function.");
                break;
            }
        }

    /* The TIMER or LINE event cannot be used for sampled AC or AC+DC voltage measurments. */
    else if (value == HP3458A_VAL_LINE || value == HP3458A_VAL_INTERVAL)
        {
        switch (function)
            {
            case HP3458A_VAL_AC_VOLTS_RNDM:
            case HP3458A_VAL_AC_VOLTS_SYNC:
            case HP3458A_VAL_AC_PLUS_DC_VOLTS_RNDM:
            case HP3458A_VAL_AC_PLUS_DC_VOLTS_SYNC:
            case HP3458A_VAL_FREQ:
            case HP3458A_VAL_PERIOD:
                viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot set "
                                "sample trigger to Line or Interval with current measurement function.");
                break;                                
            }
        }
        
Error:
    return error;
}

/*- HP3458A_ATTR_SAMPLE_COUNT -*/

static ViStatus _VI_FUNC hp3458aAttrSampleCount_ReadCallback (ViSession vi, 
                                                               ViSession io, 
                                                               ViConstString channelName, 
                                                               ViAttr attributeId, 
                                                               ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));

    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_SAMPLE_COUNT "
                        "attribute with sub-sampling measurement functions.");

    viCheckErr( viPrintf (io, "NRDGS?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSampleCount_WriteCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViInt32 value)
{
    ViStatus error = VI_SUCCESS;           
    ViInt32  sampTrig;
    ViString trigCmd;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SAMPLE_TRIGGER, 0, &sampTrig));
    viCheckErr( Ivi_GetViInt32EntryFromValue (sampTrig, &attrSampleTriggerRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &trigCmd, VI_NULL));
                                              
    viCheckErr( viPrintf (io, "NRDGS %ld,%s;", value, trigCmd));
  
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSampleCount_CheckCallback (ViSession vi,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     maxReadings, triggerCnt, function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));

    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_SAMPLE_COUNT "
                        "attribute with sub-sampling measurement functions.");
                        
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_MAX_NUM_READINGS, 0, &maxReadings));
    if (1 > value || value > maxReadings)
        viCheckErr (IVI_ERROR_INVALID_VALUE);

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_TRIGGER_COUNT, 0, &triggerCnt));

    if ((value*triggerCnt) > maxReadings)
        {
        ViChar wrBuffer[256];
    
        Fmt (wrBuffer, "Cannot set sample count such that sample count times "
                       "trigger count is greater than the maximum "
                       "storage of %d[b4] readings.", maxReadings);
        viCheckErrElab (IVI_ERROR_INVALID_VALUE, wrBuffer);
        }

Error:
    return error;
}

/*- HP3458A_ATTR_SAMPLE_INTERVAL -*/

static IviRangeTableEntry attrSampleIntervalRangeTableEntries[] =
    { 
        {0.00000001,  6000.0,   0,          "",         0},                  
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrSampleIntervalRangeTable =       
    {
        IVI_VAL_RANGED,                   
        VI_TRUE,                           
        VI_TRUE,                           
        VI_NULL,                            
        attrSampleIntervalRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrSampleInterval_WriteCallback (ViSession vi, 
                                                                   ViSession io, 
                                                                   ViConstString channelName, 
                                                                   ViAttr attributeId, 
                                                                   ViReal64 value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   wrBuffer[BUFFER_SIZE];
   
    Fmt (wrBuffer, "TIMER %f;", value);
    viCheckErr( viPrintf (io, wrBuffer));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSampleInterval_ReadCallback (ViSession vi, 
                                                                  ViSession io, 
                                                                  ViConstString channelName, 
                                                                  ViAttr attributeId, 
                                                                  ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));

    if (function == HP3458A_VAL_AC_CPL_SUB || function == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_SAMPLE_INTERVAL "
                        "attribute with sub-sampling measurement functions.");

    viCheckErr( viPrintf (io, "TIMER?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
   
Error:
    return error;
}

/*- HP3458A_ATTR_TRIGGER_COUNT -*/

static ViStatus _VI_FUNC hp3458aAttrTriggerCount_CheckCallback (ViSession vi,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     maxReadings, sampleCnt, func;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));

    if (func == HP3458A_VAL_AC_CPL_SUB || func == HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_VALUE, "Cannot access HP3458A_ATTR_TRIGGER_COUNT "
                        "attribute with sub-sampling measurement functions.");

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_MAX_NUM_READINGS, 0, &maxReadings));
    
    if (1 > value || value > maxReadings)
        viCheckErr( IVI_ERROR_INVALID_VALUE);

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_SAMPLE_COUNT, 0, &sampleCnt));

    if ((value*sampleCnt) > maxReadings)
        {
        ViChar wrBuffer[256];
    
        Fmt (wrBuffer, "Cannot set trigger count such that sample count times "
                       "trigger count is greater than the maximum "
                       "storage of %d[b4] readings.", maxReadings);
        viCheckErrElab (IVI_ERROR_INVALID_VALUE, wrBuffer);
        }
        
Error:
    return error;
}

/*- HP3458A_ATTR_TRIGGER_DELAY -*/

static IviRangeTableEntry attrTriggerDelayRangeTableEntries[] =
    { 
        { 0,                         6000.0,                 0, "",    0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrTriggerDelayRangeTable =       
    {
        IVI_VAL_RANGED,                   
        VI_TRUE,  
        VI_TRUE,                           
        VI_NULL,                            
        attrTriggerDelayRangeTableEntries,  
    };

static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_CoerceCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value,
                                                                 ViReal64 *coercedValue)
{
    if ((value >= 0.0) && (value < MIN_TRIGGER_DELAY_VALUE))
        *coercedValue = MIN_TRIGGER_DELAY_VALUE;
    else
        *coercedValue = value;
    return VI_SUCCESS;
}

static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_WriteCallback (ViSession vi, 
                                                                 ViSession io, 
                                                                 ViConstString channelName, 
                                                                 ViAttr attributeId, 
                                                                 ViReal64 value)
{
    ViStatus  error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "DELAY %Lf;", value));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrTriggerDelay_ReadCallback (ViSession vi, 
                                                                ViSession io, 
                                                                ViConstString channelName, 
                                                                ViAttr attributeId, 
                                                                ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];

    viCheckErr( viPrintf (io, "DELAY?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);
    
Error:
    return error;
}

/*- HP3458A_ATTR_TRIGGER_SLOPE -*/

static IviRangeTableEntry attrTriggerSlopeRangeTableEntries[] =
    { 
        {HP3458A_VAL_NEGATIVE,    0,    0,    "NEG",    0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrTriggerSlopeRangeTable =       
    {
        IVI_VAL_DISCRETE,                   
        VI_FALSE,                           
        VI_FALSE,                           
        VI_NULL,                            
        attrTriggerSlopeRangeTableEntries,
    };

/*- HP3458A_ATTR_MEAS_COMPLETE_DEST -*/

static IviRangeTableEntry attrMeasCompleteDestRangeTableEntries[] =
    { 
        {HP3458A_VAL_NONE,       0, 0, "",  0},
        {HP3458A_VAL_EXTERNAL,   0, 0, "",  0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrMeasCompleteDestRangeTable =       
    {
        IVI_VAL_DISCRETE,                   
        VI_FALSE,                           
        VI_FALSE,                           
        VI_NULL,                            
        attrMeasCompleteDestRangeTableEntries,  
    };

static ViStatus _VI_FUNC hp3458aAttrMeasCompleteDest_WriteCallback (ViSession vi, 
                                                                     ViSession io, 
                                                                     ViConstString channelName, 
                                                                     ViAttr attributeId, 
                                                                     ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     extout = 0;
    
    if (value == HP3458A_VAL_EXTERNAL)
        extout = HP3458A_VAL_MEAS_COMPLETE;
    else if (value == HP3458A_VAL_NONE)
        {
        checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_EXTERNAL_OUT_EVENT,
                                           0, &extout));
        
        if (extout == HP3458A_VAL_MEAS_COMPLETE)     /* Disable only if set to HP3458A_VAL_MEAS_COMPLETE */
            extout = HP3458A_VAL_NONE;
        }

    checkErr( Ivi_SetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_EXTERNAL_OUT_EVENT,
                                       IVI_VAL_DONT_MARK_AS_SET_BY_USER, extout));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMeasCompleteDest_ReadCallback (ViSession vi, 
                                                                    ViSession io, 
                                                                    ViConstString channelName, 
                                                                    ViAttr attributeId, 
                                                                    ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViInt32  extout;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_EXTERNAL_OUT_EVENT,
                                       0, &extout));
    
    if (extout == HP3458A_VAL_MEAS_COMPLETE)
        *value = HP3458A_VAL_EXTERNAL;
    else
        *value = HP3458A_VAL_NONE;
Error:
    return error;
}

/*- HP3458A_ATTR_EXTERNAL_OUT_EVENT -*/

static IviRangeTableEntry attrExternalOutputTableEntries[] =
    {
        {HP3458A_VAL_NONE, 0, 0, "OFF", 0},
        {HP3458A_VAL_INPUT_COMPLETE, 0, 0, "ICOMP", 1},
        {HP3458A_VAL_PULSE_ONCE, 0, 0, "ONCE", 2},
        {HP3458A_VAL_APERTURE_WAVEFORM, 0, 0, "APER", 3},
        {HP3458A_VAL_BURST_COMPLETE, 0, 0, "BCOMP", 4},
        {HP3458A_VAL_SRQ_OCCURRED, 0, 0, "SRQ", 5},
        {HP3458A_VAL_MEAS_COMPLETE, 0, 0, "RCOMP", 6},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrExternalOutputTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrExternalOutputTableEntries,
    };

static IviRangeTableEntry attrExtoutPolarityTableEntries[] =
    {
        {HP3458A_VAL_NEGATIVE, 0, 0, "NEG", 0},
        {HP3458A_VAL_POSITIVE, 0, 0, "POS", 1},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrExtoutPolarityTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrExtoutPolarityTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrExternalOutEvent_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     temp;
    
    viCheckErr( viPrintf (io, "EXTOUT?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &temp);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (temp, &attrExternalOutputTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));
    
    /* Pulse once is not a stable value, must invalidate until it goes to off state. */
    if (*value == HP3458A_VAL_PULSE_ONCE)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_EXTERNAL_OUT_EVENT));
 
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrExternalOutEvent_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string, polarityString;
    ViInt32     polarity;
     
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_EXTERNAL_OUT_POLARITY,
                                       0, &polarity));
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrExternalOutputTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (polarity, &attrExtoutPolarityTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &polarityString, VI_NULL));

    viCheckErr( viPrintf (io, "EXTOUT %s,%s;", string, polarityString));

    /* Pulse once is not a stable value, must invalidate until it goes to off state. */
    if (value == HP3458A_VAL_PULSE_ONCE)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_EXTERNAL_OUT_EVENT));

Error:
    return error;
}

/*- HP3458A_ATTR_EXTERNAL_OUT_POLARITY -*/

static ViStatus _VI_FUNC hp3458aAttrExternalOutPolarity_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     slope;
    
    viCheckErr( viPrintf (io, "EXTOUT?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[xdb4]%d", &slope);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (slope, &attrExtoutPolarityTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));
 
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrExternalOutPolarity_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string, modeString;        
    ViInt32     externalOutput;    
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_EXTERNAL_OUT_EVENT,
                                       0, &externalOutput));
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (externalOutput,
                                              &attrExternalOutputTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &modeString,
                                              VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrExtoutPolarityTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
                                              
    viCheckErr( viPrintf (io, "EXTOUT %s,%s;", modeString, string));

Error:
    return error;
}

/*- HP3458A_ATTR_FIXED_INPUT_Z_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrFixedInputZEnable_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnVal;
    
    viCheckErr( viPrintf (io, "FIXEDZ?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnVal);
    *value = returnVal ? VI_TRUE : VI_FALSE;

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrFixedInputZEnable_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;

    viCheckErr( viPrintf (io, "FIXEDZ %s;", value ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_LEVEL_FILTER_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrLevelFilterEnable_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnValue;
    
    viCheckErr( viPrintf (io, "LFILTER?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnValue);
    *value = returnValue ? VI_TRUE : VI_FALSE;
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelFilterEnable_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "LFILTER %s;", value ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_LEVEL_SLOPE -*/

static IviRangeTableEntry attrLevelTriggerSlopeRangeTableEntries[] =
    {
        {HP3458A_VAL_NEGATIVE,        0,      0,          "NEG",          0},
        {HP3458A_VAL_POSITIVE,        0,      0,          "POS",          1},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrLevelTriggerSlopeRangeTable =       
    {
        IVI_VAL_DISCRETE,                   
        VI_FALSE,                           
        VI_FALSE,                           
        VI_NULL,                            
        attrLevelTriggerSlopeRangeTableEntries,                                
    };

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerSlope_ReadCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    ViInt32  slope;
    
    viCheckErr( viPrintf (io, "SLOPE?;" ));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &slope);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (slope,
                                                 &attrLevelTriggerSlopeRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerSlope_WriteCallback (ViSession vi,
                                                                     ViSession io,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string;
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrLevelTriggerSlopeRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
    viCheckErr( viPrintf (io, "SLOPE %s;", string));

Error:
    return error;
}

/*- HP3458A_ATTR_BEEP_MODE -*/

static IviRangeTableEntry attrBeepAttributesTableEntries[] =
    {
        {HP3458A_VAL_BEEP_OFF, 0, 0, "OFF", 0},
        {HP3458A_VAL_BEEP_ON, 0, 0, "ON", 1},
        {HP3458A_VAL_BEEP_ONCE, 0, 0, "ONCE", 2},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrBeepAttributesTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrBeepAttributesTableEntries,
    };
 
static ViStatus _VI_FUNC hp3458aAttrBeepMode_ReadCallback (ViSession vi,
                                                           ViSession io,
                                                           ViConstString channelName,
                                                           ViAttr attributeId,
                                                           ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     beep;
    
    viCheckErr( viPrintf (io, "BEEP?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &beep);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (beep, &attrBeepAttributesTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));

    /* Once is an unstable value, so keep on invalidating until value turns to off */                                                 
    if (*value == HP3458A_VAL_BEEP_ONCE)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_BEEP_MODE));
  
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrBeepMode_WriteCallback (ViSession vi,
                                                            ViSession io,
                                                            ViConstString channelName,
                                                            ViAttr attributeId,
                                                            ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string;
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrBeepAttributesTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
    viCheckErr( viPrintf (io, "BEEP %s;", string));
    
    if (value == HP3458A_VAL_BEEP_ONCE)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_BEEP_MODE));

Error:
    return error;
}

/*- HP3458A_ATTR_DISPLAY_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrDisplayEnable_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnValue;
  
    viCheckErr( viPrintf (io, "DISP?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnValue);
    
    *value = returnValue ? VI_TRUE : VI_FALSE;
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrDisplayEnable_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "DISP %s;", value ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_LEVEL_TRIGGER_COUPLING -*/

static IviRangeTableEntry attrTrigLevelCouplingTableEntries[] =
    {
        {HP3458A_VAL_DC, 0, 0, "DC", 1},
        {HP3458A_VAL_AC, 0, 0, "AC", 2},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrTrigLevelCouplingTable =
    {
        IVI_VAL_DISCRETE,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrTrigLevelCouplingTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerCoupling_ReadCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     coupling;
    
    viCheckErr( viPrintf (io, "LEVEL?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f[xd]%d[b4]", &coupling);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (coupling,
                                                 &attrTrigLevelCouplingTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerCoupling_WriteCallback (ViSession vi,
                                                                        ViSession io,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    string;
    ViReal64    level;
    
    checkErr( Ivi_GetAttributeViReal64 (vi, VI_NULL,
                                        HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE, 0,
                                        &level));
                                        
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrTrigLevelCouplingTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
                  
    viCheckErr( viPrintf (io, "LEVEL %Lf,%s;", level, string));

Error:
    return error;
}

/*- HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE -*/

static IviRangeTableEntry attrTrigLevelValRangeTable1Entries[] =
    {
        {-500,          500,        0,          "",         0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrTrigLevelValRangeTable1 =       
    {
        IVI_VAL_RANGED,                         
        VI_TRUE,                               
        VI_TRUE,                               
        VI_NULL,                                
        attrTrigLevelValRangeTable1Entries,   
    };
    
static IviRangeTableEntry attrTrigLevelValRangeTable2Entries[] =
    {
        {-120,          120,        0,          "",         0},
        {IVI_RANGE_TABLE_LAST_ENTRY}  
    };   
static IviRangeTable  attrTrigLevelValRangeTable2 =       
    {
        IVI_VAL_RANGED,                         
        VI_TRUE,                               
        VI_TRUE,                               
        VI_NULL,                                
        attrTrigLevelValRangeTable2Entries,   
    };

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_CoerceCallback (ViSession vi,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViReal64 value,
                                                                        ViReal64 *coercedValue)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     remainder, function;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));
    
    /* For these measurement function, we need to round up to the closest multiple of 5 value*/
    switch (function)
        {
        case HP3458A_VAL_DC_CPL_DIRECT:
        case HP3458A_VAL_AC_CPL_DIRECT:
        case HP3458A_VAL_DC_CPL_SUB:
        case HP3458A_VAL_AC_CPL_SUB:
            if ((remainder = ((ViInt32)value) % 5) != 0)        /* If there is a remainder value */
                *coercedValue = value + (5 - remainder);
            break;
        }

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_RangeTableCallback (ViSession vi,
                                                                            ViConstString channelName,
                                                                            ViAttr attributeId,
                                                                            IviRangeTablePtr *rangeTablePtr)
{
    ViStatus            error = VI_SUCCESS;
    ViInt32             function;
    IviRangeTablePtr    tblPtr = VI_NULL;

    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_FUNCTION, 0, &function));
    
    switch (function)
        {
        case HP3458A_VAL_DC_CPL_DIRECT:
        case HP3458A_VAL_AC_CPL_DIRECT:
        case HP3458A_VAL_DC_CPL_SUB:
        case HP3458A_VAL_AC_CPL_SUB:
            tblPtr = &attrTrigLevelValRangeTable1;
            break;
        default:
            tblPtr = &attrTrigLevelValRangeTable2;
            break;
        }

Error:
    *rangeTablePtr = tblPtr;
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "LEVEL?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrLevelTriggerVoltage_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     levelcouple;
    ViString    couplestring;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_LEVEL_TRIGGER_COUPLING,
                                      0, &levelcouple));
                                      
    viCheckErr( Ivi_GetViInt32EntryFromValue (levelcouple, &attrTrigLevelCouplingTable,
                                             VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                             &couplestring, VI_NULL));
    
    viCheckErr( viPrintf (io, "LEVEL %Lf,%s;", value, couplestring));
 
Error:
    return error;
}

/*- HP3458A_ATTR_OFFSET_COMP_OHMS_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrOffsetCompOhmsEnable_ReadCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnVal;
    
    viCheckErr( viPrintf (io, "OCOMP?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnVal);
    
    *value = (returnVal) ? VI_TRUE : VI_FALSE;

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrOffsetCompOhmsEnable_WriteCallback (ViSession vi,
                                                                        ViSession io,
                                                                        ViConstString channelName,
                                                                        ViAttr attributeId,
                                                                        ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "OCOMP %s;", value ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_REAL_TIME_MATH_A -*/

static IviRangeTableEntry attrMathTableEntries[] =
    {
        {HP3458A_VAL_MATH_OFF, 0, 0, "OFF", 0},
        {HP3458A_VAL_MATH_CONT, 0, 0, "CONT", 1},
        {HP3458A_VAL_MATH_CTHRM, 0, 0, "CTHRM", 3},
        {HP3458A_VAL_MATH_DB, 0, 0, "DB", 4},
        {HP3458A_VAL_MATH_DBM, 0, 0, "DBM", 5},
        {HP3458A_VAL_MATH_FILTER, 0, 0, "FILTER", 6},
        {HP3458A_VAL_MATH_FTHRM, 0, 0, "FTHRM", 8},
        {HP3458A_VAL_MATH_NULL, 0, 0, "NULL", 9},
        {HP3458A_VAL_MATH_PERCENT, 0, 0, "PERC", 10},
        {HP3458A_VAL_MATH_PFAIL, 0, 0, "PFAIL", 11},
        {HP3458A_VAL_MATH_RMS, 0, 0, "RMS", 12},
        {HP3458A_VAL_MATH_SCALE, 0, 0, "SCALE", 13},
        {HP3458A_VAL_MATH_STAT, 0, 0, "STAT", 14},
        {HP3458A_VAL_MATH_CTHRM2K, 0, 0, "CTHRM2K", 16},
        {HP3458A_VAL_MATH_CTHRM10K, 0, 0, "CTHRM10K", 17},
        {HP3458A_VAL_MATH_FTHRM2K, 0, 0, "FTHRM2K", 18},
        {HP3458A_VAL_MATH_FTHRM10K, 0, 0, "FTHRM10K", 19},
        {HP3458A_VAL_MATH_CRTD85, 0, 0, "CRTD85", 20},
        {HP3458A_VAL_MATH_CRTD92, 0, 0, "CRTD92", 21},
        {HP3458A_VAL_MATH_FRTD85, 0, 0, "FRTD85", 22},
        {HP3458A_VAL_MATH_FRTD92, 0, 0, "FRTD92", 23},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrMathTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrMathTableEntries,
    };
 
static ViStatus _VI_FUNC hp3458aAttrRealTimeMathA_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnOne;
    
    viCheckErr( viPrintf (io, "MATH?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnOne);

    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnOne, &attrMathTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrRealTimeMathA_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    mathOneCmd, mathTwoCmd;
    ViInt32     mathTwo;    

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B, 0,
                                       &mathTwo));

    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrMathTable, VI_NULL, VI_NULL,
                                              VI_NULL, VI_NULL, &mathOneCmd, VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (mathTwo, &attrMathTable, VI_NULL, VI_NULL,
                                              VI_NULL, VI_NULL, &mathTwoCmd, VI_NULL));

    viCheckErr( viPrintf (io, "MATH %s,%s;", mathOneCmd, mathTwoCmd));
    
    if (value == HP3458A_VAL_MATH_CONT)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_A));

    /* Enabling a math operation may cause the post-process math operations to be disabled. */
    if (value != HP3458A_VAL_MATH_OFF)
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_A));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_B));
        }

Error:
    return error;
}

/*- HP3458A_ATTR_REAL_TIME_MATH_B -*/

static ViStatus _VI_FUNC hp3458aAttrRealTimeMathB_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnTwo;
    
    viCheckErr( viPrintf (io, "MATH?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[xdb4]%d[b4]", &returnTwo);

    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnTwo, &attrMathTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrRealTimeMathB_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    mathOneCmd, mathTwoCmd;
    ViInt32     mathOne;

    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_REAL_TIME_MATH_A,
                                       0, &mathOne));
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (mathOne, &attrMathTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &mathOneCmd,
                                              VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrMathTable, VI_NULL, VI_NULL,
                                              VI_NULL, VI_NULL, &mathTwoCmd, VI_NULL));
    
    viCheckErr( viPrintf (io, "MATH %s,%s;", mathOneCmd, mathTwoCmd));

    if (value == HP3458A_VAL_MATH_CONT)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B));

    /* Enabling a math operation may cause the post-process math operations to be disabled. */
    if (value != HP3458A_VAL_MATH_OFF)
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_A));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_B));
        }

Error:
    return error;
}

/*- HP3458A_ATTR_POST_PROCESS_MATH_A -*/
    
static ViStatus _VI_FUNC hp3458aAttrPostProcessMathA_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnOne;
    
    viCheckErr( viPrintf (io, "MMATH?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnOne);

    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnOne, &attrMathTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrPostProcessMathA_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    mathOneCmd, mathTwoCmd;
    ViInt32     mathTwo;

    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_POST_PROCESS_MATH_B, 0, &mathTwo));
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrMathTable, VI_NULL, VI_NULL,
                                              VI_NULL, VI_NULL, &mathOneCmd, VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (mathTwo, &attrMathTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &mathTwoCmd,
                                              VI_NULL));
    
    viCheckErr( viPrintf (io, "MMATH %s,%s;", mathOneCmd, mathTwoCmd));

    if (value == HP3458A_VAL_MATH_CONT)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_A));

    /* Enabling a math operation may cause the post-process math operations to be disabled. */
    if (value != HP3458A_VAL_MATH_OFF)
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_A));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B));
        }

Error:
    return error;
}

/*- HP3458A_ATTR_POST_PROCESS_MATH_B -*/

static ViStatus _VI_FUNC hp3458aAttrPostProcessMathB_ReadCallback (ViSession vi,
                                                                   ViSession io,
                                                                   ViConstString channelName,
                                                                   ViAttr attributeId,
                                                                   ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnTwo;
    
    viCheckErr( viPrintf (io, "MMATH?;", 6, VI_NULL));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[xdb4]%d[b4]", &returnTwo);

    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (returnTwo, &attrMathTable, value,
                                                 VI_NULL, VI_NULL, VI_NULL, VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrPostProcessMathB_WriteCallback (ViSession vi,
                                                                    ViSession io,
                                                                    ViConstString channelName,
                                                                    ViAttr attributeId,
                                                                    ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    mathOneCmd, mathTwoCmd;
    ViInt32     mathOne;

    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_POST_PROCESS_MATH_A, 0, &mathOne));
    
    viCheckErr( Ivi_GetViInt32EntryFromValue (mathOne, &attrMathTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &mathOneCmd,
                                              VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrMathTable, VI_NULL, VI_NULL,
                                              VI_NULL, VI_NULL, &mathTwoCmd, VI_NULL));
    
    viCheckErr( viPrintf (io, "MMATH %s,%s;", mathOneCmd, mathTwoCmd));

    if (value == HP3458A_VAL_MATH_CONT)
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_POST_PROCESS_MATH_B));

    /* Enabling a math operation may cause the post-process math operations to be disabled. */
    if (value != HP3458A_VAL_MATH_OFF)
        {
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_A));
        checkErr( Ivi_InvalidateAttribute (vi, "", HP3458A_ATTR_REAL_TIME_MATH_B));
        }

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMath_CheckCallback (ViSession vi,
                                                        ViConstString channelName,
                                                        ViAttr attributeId,
                                                        ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     func;
    
    checkErr( Ivi_DefaultCheckCallbackViInt32 (vi, VI_NULL,
                                                HP3458A_ATTR_POST_PROCESS_MATH_A,
                                                value));
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));
    
    switch (value)
        {
        case HP3458A_VAL_MATH_DBM:
            if (func != HP3458A_VAL_AC_VOLTS && 
                func != HP3458A_VAL_DC_VOLTS && 
                func != HP3458A_VAL_AC_PLUS_DC_VOLTS)
                viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "The dBm math "
                                "function can only be used with AC volts, DC "
                                "volts, or AC plus DC volts measurements");
            break;
        case HP3458A_VAL_MATH_CTHRM:
        case HP3458A_VAL_MATH_FTHRM:
        case HP3458A_VAL_MATH_CTHRM2K:
        case HP3458A_VAL_MATH_CTHRM10K:
        case HP3458A_VAL_MATH_FTHRM2K:
        case HP3458A_VAL_MATH_FTHRM10K:
        case HP3458A_VAL_MATH_CRTD85:
        case HP3458A_VAL_MATH_CRTD92:
        case HP3458A_VAL_MATH_FRTD85:
        case HP3458A_VAL_MATH_FRTD92:
            if (func != HP3458A_VAL_2_WIRE_RES && func != HP3458A_VAL_4_WIRE_RES)
                viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "Specified math "
                                "function requires a resistance measurement function");
            break;
        }            

Error:
    return error;
}

/*- HP3458A_ATTR_RATIO_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrRatioEnable_ReadCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnVal;
    
    viCheckErr( viPrintf (io, "RATIO?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnVal);
    
    *value = returnVal ? VI_TRUE : VI_FALSE;

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrRatioEnable_WriteCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "RATIO %s;", value ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_SYNC_MODE -*/

static IviRangeTableEntry attrSyncModeRangeTableEntries[] =
    {
        {HP3458A_VAL_SYNC_AUTO, 0, 0, "AUTO", 1},
        {HP3458A_VAL_SYNC_HOLD, 0, 0, "HOLD", 4},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrSyncModeRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrSyncModeRangeTableEntries,
    };
    
static IviRangeTableEntry attrSyncSourceRangeTableEntries[] =
    {
        {HP3458A_VAL_EXTERNAL, 0, 0, "EXT", 2},
        {HP3458A_VAL_LEVEL, 0, 0, "LEVEL", 7},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };
   
static IviRangeTable attrSyncSourceRangeTable =
    {
        IVI_VAL_DISCRETE,
        VI_FALSE,
        VI_FALSE,
        VI_NULL,
        attrSyncSourceRangeTableEntries,
    };
    
static ViStatus _VI_FUNC hp3458aAttrSyncMode_ReadCallback (ViSession vi,
                                                           ViSession io,
                                                           ViConstString channelName,
                                                           ViAttr attributeId,
                                                           ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     syncmode;
    ViChar      rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "SSRC?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[xdb4]%d[b4]", &syncmode);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (syncmode, &attrSyncModeRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSyncMode_WriteCallback (ViSession vi,
                                                            ViSession io,
                                                            ViConstString channelName,
                                                            ViAttr attributeId,
                                                            ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     syncSource;
    ViString    string, source;       
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SYNC_SOURCE, 0,
                                       &syncSource));
                                       
    viCheckErr( Ivi_GetViInt32EntryFromValue (syncSource, &attrSyncSourceRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &source, VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrSyncModeRangeTable, VI_NULL,
                                              VI_NULL, VI_NULL, VI_NULL, &string,
                                              VI_NULL));

    viCheckErr( viPrintf (io, "SSRC %s,%s;", source, string));

Error:
    return error;
}

/*- HP3458A_ATTR_SYNC_SOURCE -*/

static ViStatus _VI_FUNC hp3458aAttrSyncSource_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     source;
    ViChar      rdBuffer[BUFFER_SIZE];
   
    viCheckErr( viPrintf (io, "SSRC?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &source);
    viCheckErr( Ivi_GetViInt32EntryFromCmdValue (source, &attrSyncSourceRangeTable,
                                                 value, VI_NULL, VI_NULL, VI_NULL,
                                                 VI_NULL));

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSyncSource_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViString    syncmodestring,string;
    ViInt32     syncmode;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, VI_NULL, HP3458A_ATTR_SYNC_MODE, 0,
                                       &syncmode));
                                       
    viCheckErr( Ivi_GetViInt32EntryFromValue (syncmode, &attrSyncModeRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &syncmodestring, VI_NULL));
    viCheckErr( Ivi_GetViInt32EntryFromValue (value, &attrSyncSourceRangeTable,
                                              VI_NULL, VI_NULL, VI_NULL, VI_NULL,
                                              &string, VI_NULL));
  
    viCheckErr( viPrintf (io, "SSRC %s,%s;", string,syncmodestring));              
    
Error:
    return error;
}

/*- HP3458A_ATTR_TRIGGER_BUFFER_ENABLE -*/

static ViStatus _VI_FUNC hp3458aAttrTriggerBufferEnable_ReadCallback (ViSession vi,
                                                                      ViSession io,
                                                                      ViConstString channelName,
                                                                      ViAttr attributeId,
                                                                      ViBoolean *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    ViInt32     returnVal;
    
    viCheckErr( viPrintf (io, "TBUFF?;"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", &returnVal);
    
    *value = (returnVal) ? VI_TRUE : VI_FALSE;    

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrTriggerBufferEnable_WriteCallback (ViSession vi,
                                                                       ViSession io,
                                                                       ViConstString channelName,
                                                                       ViAttr attributeId,
                                                                       ViBoolean value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "TBUFF %s;", (value) ? "ON" : "OFF"));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_DEGREE -*/

static IviRangeTableEntry attrMathDegreeRegisterRangeTableEntries[] =
    {
        {0, 2147483644, 0, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrMathDegreeRegisterRangeTable =
    {
        IVI_VAL_RANGED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrMathDegreeRegisterRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrMathRegDegree_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH DEGREE"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegDegree_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH DEGREE,%Lf", value));
    
Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_MAX -*/ 

static IviRangeTableEntry attrMathRegisterRangeTableEntries[] =
    {
        {-1e9, 1E9, 0, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrMathRegisterRangeTable =
    {
        IVI_VAL_RANGED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrMathRegisterRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrMathRegMax_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH MAX"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegMax_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH MAX,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_MIN -*/

static ViStatus _VI_FUNC hp3458aAttrMathRegMin_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH MIN"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegMin_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH MIN,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_OFFSET -*/ 

static ViStatus _VI_FUNC hp3458aAttrMathRegOffset_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH OFFSET"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegOffset_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH OFFSET,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_PERCENT -*/ 

static ViStatus _VI_FUNC hp3458aAttrMathRegPercent_ReadCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH PERC"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegPercent_WriteCallback (ViSession vi,
                                                                  ViSession io,
                                                                  ViConstString channelName,
                                                                  ViAttr attributeId,
                                                                  ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH PERC,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_DB_REF -*/ 

static ViStatus _VI_FUNC hp3458aAttrMathRegDbRef_ReadCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH REF"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegDbRef_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH REF,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_DBM_REF -*/ 

static ViStatus _VI_FUNC hp3458aAttrMathRegDbmRef_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH RES"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegDbmRef_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH RES,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MATH_REG_SCALE -*/ 

static ViStatus _VI_FUNC hp3458aAttrMathRegScale_ReadCallback (ViSession vi,
                                                               ViSession io,
                                                               ViConstString channelName,
                                                               ViAttr attributeId,
                                                               ViReal64 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE];
    
    viCheckErr( viPrintf (io, "RMATH SCALE"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrMathRegScale_WriteCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    
    viCheckErr( viPrintf (io, "SMATH SCALE,%Lf", value));

Error:
    return error;
}

/*- HP3458A_ATTR_MAX_NUM_READINGS -*/

static ViStatus _VI_FUNC hp3458aAttrMaxNumReadings_ReadCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViInt32 *value)
{
    ViStatus error = VI_SUCCESS;
    ViChar   rdBuffer[BUFFER_SIZE]; 
    
    viCheckErr( viPrintf (io, "MSIZE?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%d[b4]", value);
    
    /* This is the max number of bytes available for storing readings.
       Since we are storing them as double reals, we need to divide by 
       8 to find the maximum number of readings.  This is necessary since
       extra memory for holding more readings is an option that can be 
       installed.
    */
       
    *value = (*value) / 8;

Error:
    return error;
}

/*- HP3458A_ATTR_SWEEP_COUNT -*/

static ViStatus _VI_FUNC hp3458aAttrSweepCount_CheckCallback (ViSession vi,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     maxReadings, func;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));

    if (func != HP3458A_VAL_AC_CPL_SUB && func != HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "Cannot access HP3458A_ATTR_SWEEP_COUNT "
                        "attribute without sub-sampling measurement functions.");

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_MAX_NUM_READINGS, 0, &maxReadings));
    
    if (1 > value || value > maxReadings)
        {
        ViChar wrBuffer[256];
    
        Fmt (wrBuffer, "Cannot set sweep count such that it "
                       "is greater than the maximum storage of %d[b4] readings.", maxReadings);
        viCheckErrElab (IVI_ERROR_INVALID_VALUE, wrBuffer);
        }
        
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSweepCount_ReadCallback (ViSession vi,
                                                             ViSession io,
                                                             ViConstString channelName,
                                                             ViAttr attributeId,
                                                             ViInt32 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     func;
    ViChar      rdBuffer[BUFFER_SIZE];

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));

    if (func != HP3458A_VAL_AC_CPL_SUB && func != HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "Cannot access HP3458A_ATTR_SWEEP_COUNT "
                        "attribute without sub-sampling measurement functions.");

    viCheckErr( viPrintf (io, "SWEEP?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f[xd],%d[b4]", value);
    
Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSweepCount_WriteCallback (ViSession vi,
                                                              ViSession io,
                                                              ViConstString channelName,
                                                              ViAttr attributeId,
                                                              ViInt32 value)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    sweepInterval;
    ViChar      wrBuffer[BUFFER_SIZE];

    checkErr( Ivi_GetAttributeViReal64 (vi, "", HP3458A_ATTR_SWEEP_INTERVAL, 0, &sweepInterval));
        
    Fmt (wrBuffer, "SWEEP %f,%d[b4];", sweepInterval, value);
    viCheckErr( viPrintf (io, wrBuffer));

Error:
    return error;
}

/*- HP3458A_ATTR_SWEEP_INTERVAL -*/

static ViStatus _VI_FUNC hp3458aAttrSweepInterval_CheckCallback (ViSession vi,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     func;

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));

    if (func != HP3458A_VAL_AC_CPL_SUB && func != HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "Cannot access HP3458A_ATTR_SWEEP_INTERVAL "
                        "attribute without sub-sampling measurement functions.");
                        
    checkErr( Ivi_DefaultCheckCallbackViReal64 (vi, "", HP3458A_ATTR_SWEEP_INTERVAL, value));                        

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSweepInterval_ReadCallback (ViSession vi,
                                                                ViSession io,
                                                                ViConstString channelName,
                                                                ViAttr attributeId,
                                                                ViReal64 *value)
{
    ViStatus    error = VI_SUCCESS;
    ViInt32     func;
    ViChar      rdBuffer[BUFFER_SIZE];

    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_FUNCTION, 0, &func));

    if (func != HP3458A_VAL_AC_CPL_SUB && func != HP3458A_VAL_DC_CPL_SUB)
        viCheckErrElab( IVI_ERROR_INVALID_CONFIGURATION, "Cannot access HP3458A_ATTR_SWEEP_INTERVAL "
                        "attribute without sub-sampling measurement functions.");
                        
    viCheckErr( viPrintf (io, "SWEEP?"));
    viCheckErr( viScanf (io, "%[^\n]", rdBuffer));
    Scan (rdBuffer, "%f", value);

Error:
    return error;
}

static ViStatus _VI_FUNC hp3458aAttrSweepInterval_WriteCallback (ViSession vi,
                                                                 ViSession io,
                                                                 ViConstString channelName,
                                                                 ViAttr attributeId,
                                                                 ViReal64 value)
{
    ViStatus    error = VI_SUCCESS;
    ViChar      wrBuffer[BUFFER_SIZE];
    ViInt32     sweepCount;
    
    checkErr( Ivi_GetAttributeViInt32 (vi, "", HP3458A_ATTR_SWEEP_COUNT, 0, &sweepCount));
        
    Fmt (wrBuffer, "SWEEP %f,%d[b4];", value, sweepCount);
    viCheckErr( viPrintf (io, wrBuffer));
    
Error:
    return error;
}

/*- HP3458A_ATTR_FREQ_VOLTAGE_RANGE -*/ 

static IviRangeTableEntry attrFreqVoltageRangeRangeTableEntries[] =
    {
        {1.0e-3, 700.0, 0, "", 0},
        {IVI_RANGE_TABLE_LAST_ENTRY}
    };

static IviRangeTable attrFreqVoltageRangeRangeTable =
    {
        IVI_VAL_RANGED,
        VI_TRUE,
        VI_TRUE,
        VI_NULL,
        attrFreqVoltageRangeRangeTableEntries,
    };

static ViStatus _VI_FUNC hp3458aAttrFreqVoltageRange_CoerceCallback (ViSession vi,
                                                                     ViConstString channelName,
                                                                     ViAttr attributeId,
                                                                     ViReal64 value,
                                                                     ViReal64 *coercedValue)
{
    ViStatus    error = VI_SUCCESS;
    ViReal64    minVal;
    
    viCheckErr (Ivi_GetViReal64EntryFromIndex (0, &attrFreqVoltageRangeRangeTable , &minVal,
                                            VI_NULL, VI_NULL, VI_NULL, VI_NULL));
    if (value < minVal)
        value = minVal;

Error:
    return error;
}


/*****************************************************************************
 * Function: hp3458a_InitAttributes                                                  
 * Purpose:  This function adds attributes to the IVI session, initializes   
 *           instrument attributes, and sets attribute invalidation          
 *           dependencies.                                                   
 *****************************************************************************/
static ViStatus hp3458a_InitAttributes (ViSession vi)
{
    ViStatus    error = VI_SUCCESS;
           
        /*- Initialize instrument attributes --------------------------------*/            

    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_MAJOR_VERSION,
                                       0, HP3458A_MAJOR_VERSION));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_MINOR_VERSION,
                                       0, HP3458A_MINOR_VERSION));
    checkErr( Ivi_SetAttrReadCallbackViString (vi, HP3458A_ATTR_SPECIFIC_DRIVER_REVISION,
                                               hp3458aAttrSpecificDriverRevision_ReadCallback));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MAJOR_VERSION,
                                       0, HP3458A_CLASS_SPEC_MAJOR_VERSION));
    checkErr( Ivi_SetAttributeViInt32 (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_CLASS_SPEC_MINOR_VERSION,
                                       0, HP3458A_CLASS_SPEC_MINOR_VERSION));
    checkErr( Ivi_SetAttributeViString (vi, "", HP3458A_ATTR_IO_SESSION_TYPE,
                                        0, HP3458A_IO_SESSION_TYPE));
    checkErr( Ivi_SetAttributeViString (vi, "", HP3458A_ATTR_SUPPORTED_INSTRUMENT_MODELS,
                                        0, HP3458A_SUPPORTED_INSTRUMENT_MODELS));
    checkErr( Ivi_SetAttributeFlags (vi, HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION,
                                     IVI_VAL_USE_CALLBACKS_FOR_SIMULATION));
    checkErr( Ivi_SetAttributeFlags (vi, HP3458A_ATTR_INSTRUMENT_MANUFACTURER,
                                     IVI_VAL_USE_CALLBACKS_FOR_SIMULATION));
    checkErr( Ivi_SetAttributeFlags (vi, HP3458A_ATTR_INSTRUMENT_MODEL,
                                     IVI_VAL_USE_CALLBACKS_FOR_SIMULATION));
    checkErr( Ivi_SetAttrReadCallbackViString (vi, HP3458A_ATTR_INSTRUMENT_FIRMWARE_REVISION,
                                               hp3458aAttrFirmwareRevision_ReadCallback));
    checkErr( Ivi_SetAttrReadCallbackViString (vi, HP3458A_ATTR_INSTRUMENT_MANUFACTURER,
                                               hp3458aAttrInstrumentManufacturer_ReadCallback));
    checkErr( Ivi_SetAttrReadCallbackViString (vi, HP3458A_ATTR_INSTRUMENT_MODEL,
                                               hp3458aAttrInstrumentModel_ReadCallback));
    checkErr( Ivi_SetAttributeViString (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_VENDOR,
                                        0, HP3458A_DRIVER_VENDOR));
    checkErr( Ivi_SetAttributeViString (vi, "", HP3458A_ATTR_SPECIFIC_DRIVER_DESCRIPTION,
                                        0, HP3458A_DRIVER_DESCRIPTION));

    checkErr( Ivi_SetAttributeViAddr (vi, VI_NULL, IVI_ATTR_OPC_CALLBACK, 0,
                                      hp3458a_WaitForOPCCallback));
    checkErr( Ivi_SetAttributeViAddr (vi, VI_NULL, IVI_ATTR_CHECK_STATUS_CALLBACK, 0,
                                      hp3458a_CheckStatusCallback));
    checkErr( Ivi_SetAttributeViBoolean (vi, VI_NULL, IVI_ATTR_SUPPORTS_WR_BUF_OPER_MODE, 
                                         0, VI_TRUE));

    checkErr( Ivi_SetAttributeViString (vi, "", HP3458A_ATTR_GROUP_CAPABILITIES, 0,
                                        "IviDmmBase,"
                                        "IviDmmACMeasurement,"
                                        "IviDmmFrequencyMeasurement,"
                                        "IviDmmMultiPoint,"
                                        "IviDmmTriggerSlope,"
                                        "IviDmmDeviceInfo,"
                                        "IviDmmAutoRangeValue,"
                                        "IviDmmAutoZero,"
                                        "IviDmmPowerLineFrequency"));
        /*- Add instrument-specific attributes ------------------------------*/            

    checkErr( Ivi_AddAttributeViInt32  (vi, HP3458A_ATTR_FUNCTION,
                                        "HP3458A_ATTR_FUNCTION",
                                        HP3458A_VAL_DC_VOLTS, 0,
                                        hp3458aAttrFunction_ReadCallback,
                                        hp3458aAttrFunction_WriteCallback,
                                        &attrFunctionRangeTable));
                                        
    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_RANGE,
                                        "HP3458A_ATTR_RANGE",
                                        HP3458A_VAL_AUTO_RANGE_ON, 0,
                                        hp3458aAttrRange_ReadCallback,
                                        hp3458aAttrRange_WriteCallback,
                                        VI_NULL, 0));
    checkErr( Ivi_SetAttrRangeTableCallback (vi, HP3458A_ATTR_RANGE,
                                             hp3458aAttrRange_RangeTableCallback));
                                             
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_RESOLUTION_ABSOLUTE,
                                        "HP3458A_ATTR_RESOLUTION_ABSOLUTE", 0.0001,
                                        IVI_VAL_USE_CALLBACKS_FOR_SIMULATION,
                                        hp3458aAttrResolutionAbsolute_ReadCallback,
                                        hp3458aAttrResolutionAbsolute_WriteCallback,
                                        VI_NULL, 0));
    checkErr (Ivi_SetAttrCoerceCallbackViReal64 (vi, HP3458A_ATTR_RESOLUTION_ABSOLUTE,
                                                hp3458aAttrResolutionAbsolute_CoerceCallback));
    checkErr (Ivi_SetAttrCheckCallbackViReal64 (vi, HP3458A_ATTR_RESOLUTION_ABSOLUTE,
                                             hp3458aAttrResolutionAbsolute_CheckCallback));

    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_RELATIVE_RESOLUTION,
                                        "HP3458A_ATTR_RELATIVE_RESOLUTION", 0.1, 
                                        IVI_VAL_NEVER_CACHE | IVI_VAL_HIDDEN,
                                        hp3458aAttrRelativeResolution_ReadCallback,
                                        hp3458aAttrRelativeResolution_WriteCallback, 
                                        &attrRelativeResolutionRangeTable, 0));
    checkErr (Ivi_SetAttrRangeTableCallback (vi, HP3458A_ATTR_RELATIVE_RESOLUTION,
                                             hp3458aAttrRelativeResolution_RangeTableCallback));

                                                
    checkErr( Ivi_AddAttributeViInt32  (vi, HP3458A_ATTR_TRIGGER_SOURCE,
                                        "HP3458A_ATTR_TRIGGER_SOURCE",
                                        HP3458A_VAL_IMMEDIATE, 0,
                                        hp3458aAttrTriggerSource_ReadCallback,
                                        hp3458aAttrTriggerSource_WriteCallback,
                                        &attrTriggerSourceRangeTable));
    checkErr( Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_TRIGGER_SOURCE, 
                                               hp3458aAttrTriggerSource_CheckCallback));

    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_TRIGGER_DELAY,
                                        "HP3458A_ATTR_TRIGGER_DELAY", 10.0, 0,
                                        hp3458aAttrTriggerDelay_ReadCallback,
                                        hp3458aAttrTriggerDelay_WriteCallback,
                                        &attrTriggerDelayRangeTable, 0));
    checkErr( Ivi_SetAttrCoerceCallbackViReal64 (vi, 
                                                HP3458A_ATTR_TRIGGER_DELAY,
                                                hp3458aAttrTriggerDelay_CoerceCallback));

    checkErr( Ivi_AddAttributeViInt32  (vi, HP3458A_ATTR_TRIGGER_SLOPE,
                                        "HP3458A_ATTR_TRIGGER_SLOPE",
                                        HP3458A_VAL_NEGATIVE, 0,
                                        VI_NULL,
                                        VI_NULL,
                                        &attrTriggerSlopeRangeTable));
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_LEVEL_TRIGGER_SLOPE,
                                       "HP3458A_ATTR_LEVEL_TRIGGER_SLOPE",
                                       HP3458A_VAL_POSITIVE, 0,
                                       hp3458aAttrLevelTriggerSlope_ReadCallback,
                                       hp3458aAttrLevelTriggerSlope_WriteCallback,
                                       &attrLevelTriggerSlopeRangeTable));
                                        
    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE,
                                        "HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE", 0, 0,
                                        hp3458aAttrLevelTriggerVoltage_ReadCallback,
                                        hp3458aAttrLevelTriggerVoltage_WriteCallback,
                                        VI_NULL, 0));
    checkErr( Ivi_SetAttrRangeTableCallback (vi, HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE,
                                             hp3458aAttrLevelTriggerVoltage_RangeTableCallback));
    checkErr( Ivi_SetAttrCoerceCallbackViReal64 (vi,
                                                 HP3458A_ATTR_LEVEL_TRIGGER_VOLTAGE,
                                                 hp3458aAttrLevelTriggerVoltage_CoerceCallback));
                                                 
    checkErr( Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_LEVEL_TRIGGER_COUPLING,
                                       "HP3458A_ATTR_LEVEL_TRIGGER_COUPLING", 0, 0,
                                       hp3458aAttrLevelTriggerCoupling_ReadCallback,
                                       hp3458aAttrLevelTriggerCoupling_WriteCallback,
                                       &attrTrigLevelCouplingTable));

    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_AC_MIN_FREQ,
                                        "HP3458A_ATTR_AC_MIN_FREQ", 20.0,
                                        0, hp3458aAttrAcMinFreq_ReadCallback,
                                        hp3458aAttrAcMinFreq_WriteCallback, 
                                        VI_NULL, 0));
    checkErr (Ivi_SetAttrRangeTableCallback (vi, HP3458A_ATTR_AC_MIN_FREQ,
                                             hp3458aAttrAcFreq_RangeTableCallback));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_AC_MAX_FREQ,
                                        "HP3458A_ATTR_AC_MAX_FREQ", 2000000.0, 0,
                                        hp3458aAttrAcMaxFreq_ReadCallback,
                                        hp3458aAttrAcMaxFreq_WriteCallback,
                                        VI_NULL, 0));
    checkErr (Ivi_SetAttrRangeTableCallback (vi, HP3458A_ATTR_AC_MAX_FREQ,
                                             hp3458aAttrAcFreq_RangeTableCallback));
                                                
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_FREQ_VOLTAGE_RANGE,
                                        "HP3458A_ATTR_FREQ_VOLTAGE_RANGE", 700.0, 0,
                                        VI_NULL,
                                        VI_NULL,
                                        &attrFreqVoltageRangeRangeTable, 0));
    checkErr (Ivi_SetAttrCoerceCallbackViReal64 (vi, HP3458A_ATTR_FREQ_VOLTAGE_RANGE,
                                                 hp3458aAttrFreqVoltageRange_CoerceCallback));

    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_APERTURE_TIME,
                                        "HP3458A_ATTR_APERTURE_TIME", 0.0167,
                                        0,
                                        hp3458aAttrApertureTime_ReadCallback,
                                        hp3458aAttrApertureTime_WriteCallback,
                                        &attrApertureTimeRangeTable, 0));
                                        
    checkErr( Ivi_SetAttrCheckCallbackViReal64 (vi, HP3458A_ATTR_APERTURE_TIME,
                                                hp3458aAttrApertureTime_CheckCallback));
                                                
    checkErr( Ivi_SetAttrCoerceCallbackViReal64 (vi, HP3458A_ATTR_APERTURE_TIME,
                                                 hp3458aAttrApertureTime_CoerceCallback));
                                                 
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_APERTURE_TIME_UNITS,
                                       "HP3458A_ATTR_APERTURE_TIME_UNITS",
                                       HP3458A_VAL_POWER_LINE_CYCLES,
                                       IVI_VAL_NOT_USER_WRITABLE | IVI_VAL_DONT_CHECK_STATUS,
                                       VI_NULL, VI_NULL, VI_NULL));
                                       
    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_AUTO_RANGE_VALUE,
                                        "HP3458A_ATTR_AUTO_RANGE_VALUE", 10.0,
                                        IVI_VAL_NOT_USER_WRITABLE | IVI_VAL_NEVER_CACHE,
                                        hp3458aAttrAutoRangeValue_ReadCallback,
                                        VI_NULL, VI_NULL, 0)); /* read only */
                                        
    checkErr( Ivi_AddAttributeViInt32  (vi, HP3458A_ATTR_AUTO_ZERO,
                                        "HP3458A_ATTR_AUTO_ZERO",
                                        HP3458A_VAL_AUTO_ZERO_OFF, 0,
                                        hp3458aAttrAutoZero_ReadCallback,
                                        hp3458aAttrAutoZero_WriteCallback,
                                        &attrAutoZeroRangeTable));
                                               
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_POWERLINE_FREQ,
                                        "HP3458A_ATTR_POWERLINE_FREQ",
                                        HP3458A_VAL_60_HERTZ,
                                        IVI_VAL_COERCEABLE_ONLY_BY_INSTR,
                                        hp3458aAttrPowerlineFreq_ReadCallback,
                                        hp3458aAttrPowerlineFreq_WriteCallback,
                                        &attrPowerlineFreqRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_SAMPLE_COUNT,
                                       "HP3458A_ATTR_SAMPLE_COUNT", 0, 0,
                                       hp3458aAttrSampleCount_ReadCallback,
                                       hp3458aAttrSampleCount_WriteCallback, VI_NULL));
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_SAMPLE_COUNT,
                                               hp3458aAttrSampleCount_CheckCallback));
                                        
    checkErr( Ivi_AddAttributeViInt32  (vi, HP3458A_ATTR_SAMPLE_TRIGGER,
                                        "HP3458A_ATTR_SAMPLE_TRIGGER",
                                        HP3458A_VAL_IMMEDIATE, 0,
                                        hp3458aAttrSampleTrigger_ReadCallback,
                                        hp3458aAttrSampleTrigger_WriteCallback,
                                        &attrSampleTriggerRangeTable));
    checkErr( Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_SAMPLE_TRIGGER, 
                                               hp3458aAttrSampleTrigger_CheckCallback));
  
    checkErr( Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_SAMPLE_INTERVAL,
                                        "HP3458A_ATTR_SAMPLE_INTERVAL", 
                                        0.0, 0,
                                        hp3458aAttrSampleInterval_ReadCallback,
                                        hp3458aAttrSampleInterval_WriteCallback,
                                        &attrSampleIntervalRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_TRIGGER_COUNT,
                                       "HP3458A_ATTR_TRIGGER_COUNT", 1,
                                       IVI_VAL_DONT_CHECK_STATUS, VI_NULL, VI_NULL,
                                       VI_NULL));
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_TRIGGER_COUNT,
                                               hp3458aAttrTriggerCount_CheckCallback));

    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_MEAS_COMPLETE_DEST,
                                       "HP3458A_ATTR_MEAS_COMPLETE_DEST",
                                       HP3458A_VAL_EXTERNAL,
                                       IVI_VAL_NEVER_CACHE | IVI_VAL_USE_CALLBACKS_FOR_SIMULATION,
                                       hp3458aAttrMeasCompleteDest_ReadCallback,
                                       hp3458aAttrMeasCompleteDest_WriteCallback,
                                       &attrMeasCompleteDestRangeTable));
    
    checkErr( Ivi_AddAttributeViString (vi, HP3458A_ATTR_ID_QUERY_RESPONSE,
                                        "HP3458A_ATTR_ID_QUERY_RESPONSE", "HP3458A",
                                        IVI_VAL_NOT_USER_WRITABLE,
                                        hp3458aAttrIdQueryResponse_ReadCallback,
                                        VI_NULL));
                                       
    checkErr( Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_FREQ_SOURCE,
                                       "HP3458A_ATTR_FREQ_SOURCE",
                                       HP3458A_VAL_AC_VOLTS, 0,
                                       hp3458aAttrFreqSource_ReadCallback,
                                       hp3458aAttrFreqSource_WriteCallback,
                                       &attrFsourceTable));
                                       
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_FIXED_INPUT_Z_ENABLE,
                                         "HP3458A_ATTR_FIXED_INPUT_Z_ENABLE",
                                         VI_FALSE, 0,
                                         hp3458aAttrFixedInputZEnable_ReadCallback,
                                         hp3458aAttrFixedInputZEnable_WriteCallback));
                                                 
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_LEVEL_FILTER_ENABLE,
                                         "HP3458A_ATTR_LEVEL_FILTER_ENABLE", VI_TRUE,
                                         0,
                                         hp3458aAttrLevelFilterEnable_ReadCallback,
                                         hp3458aAttrLevelFilterEnable_WriteCallback));
                                         
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_OFFSET_COMP_OHMS_ENABLE,
                                         "HP3458A_ATTR_OFFSET_COMP_OHMS_ENABLE",
                                         VI_TRUE, 0,
                                         hp3458aAttrOffsetCompOhmsEnable_ReadCallback,
                                         hp3458aAttrOffsetCompOhmsEnable_WriteCallback));
                                         
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_RATIO_ENABLE,
                                         "HP3458A_ATTR_RATIO_ENABLE", VI_FALSE, 0,
                                         hp3458aAttrRatioEnable_ReadCallback,
                                         hp3458aAttrRatioEnable_WriteCallback));
                                         
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_BEEP_MODE,
                                       "HP3458A_ATTR_BEEP_MODE", HP3458A_VAL_BEEP_ON,
                                       0, hp3458aAttrBeepMode_ReadCallback,
                                       hp3458aAttrBeepMode_WriteCallback,
                                       &attrBeepAttributesTable));
                                         
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_TRIGGER_BUFFER_ENABLE,
                                         "HP3458A_ATTR_TRIGGER_BUFFER_ENABLE",
                                         VI_FALSE, 0,
                                         hp3458aAttrTriggerBufferEnable_ReadCallback,
                                         hp3458aAttrTriggerBufferEnable_WriteCallback));
                                         
    checkErr (Ivi_AddAttributeViBoolean (vi, HP3458A_ATTR_DISPLAY_ENABLE,
                                         "HP3458A_ATTR_DISPLAY_ENABLE", VI_TRUE, 0,
                                         hp3458aAttrDisplayEnable_ReadCallback,
                                         hp3458aAttrDisplayEnable_WriteCallback));
                                         
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_EXTERNAL_OUT_EVENT,
                                       "HP3458A_ATTR_EXTERNAL_OUT_EVENT",
                                       HP3458A_VAL_INPUT_COMPLETE, 0,
                                       hp3458aAttrExternalOutEvent_ReadCallback,
                                       hp3458aAttrExternalOutEvent_WriteCallback,
                                       &attrExternalOutputTable));
                                       
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_EXTERNAL_OUT_POLARITY,
                                       "HP3458A_ATTR_EXTERNAL_OUT_POLARITY",
                                       HP3458A_VAL_NEGATIVE, 0,
                                       hp3458aAttrExternalOutPolarity_ReadCallback,
                                       hp3458aAttrExternalOutPolarity_WriteCallback,
                                       &attrExtoutPolarityTable));
                                       
    checkErr( Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_SYNC_SOURCE,
                                       "HP3458A_ATTR_SYNC_SOURCE", HP3458A_VAL_LEVEL,
                                       0, hp3458aAttrSyncSource_ReadCallback,
                                       hp3458aAttrSyncSource_WriteCallback,
                                       &attrSyncSourceRangeTable));
                                       
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_SYNC_MODE,
                                       "HP3458A_ATTR_SYNC_MODE",
                                       HP3458A_VAL_SYNC_AUTO, 0,
                                       hp3458aAttrSyncMode_ReadCallback,
                                       hp3458aAttrSyncMode_WriteCallback,
                                       &attrSyncModeRangeTable));
                                       
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_REAL_TIME_MATH_A,
                                       "HP3458A_ATTR_REAL_TIME_MATH_A",
                                       HP3458A_VAL_MATH_OFF, 0,
                                       hp3458aAttrRealTimeMathA_ReadCallback,
                                       hp3458aAttrRealTimeMathA_WriteCallback,
                                       &attrMathTable));
                                       
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_REAL_TIME_MATH_A,
                                               hp3458aAttrMath_CheckCallback));
                                               
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_REAL_TIME_MATH_B,
                                       "HP3458A_ATTR_REAL_TIME_MATH_B",
                                       HP3458A_VAL_MATH_OFF, 0,
                                       hp3458aAttrRealTimeMathB_ReadCallback,
                                       hp3458aAttrRealTimeMathB_WriteCallback,
                                       &attrMathTable));
                                       
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_REAL_TIME_MATH_B,
                                               hp3458aAttrMath_CheckCallback));
                                               
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_POST_PROCESS_MATH_A,
                                       "HP3458A_ATTR_POST_PROCESS_MATH_A",
                                       HP3458A_VAL_MATH_OFF, 0,
                                       hp3458aAttrPostProcessMathA_ReadCallback,
                                       hp3458aAttrPostProcessMathA_WriteCallback,
                                       &attrMathTable));
                                       
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_POST_PROCESS_MATH_A,
                                               hp3458aAttrMath_CheckCallback));
                                               
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_POST_PROCESS_MATH_B,
                                       "HP3458A_ATTR_POST_PROCESS_MATH_B",
                                       HP3458A_VAL_MATH_OFF, 0,
                                       hp3458aAttrPostProcessMathB_ReadCallback,
                                       hp3458aAttrPostProcessMathB_WriteCallback,
                                       &attrMathTable));
                                       
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_POST_PROCESS_MATH_B,
                                               hp3458aAttrMath_CheckCallback));
                                               
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_DEGREE,
                                        "HP3458A_ATTR_MATH_REG_DEGREE", 20.0, 0,
                                        hp3458aAttrMathRegDegree_ReadCallback,
                                        hp3458aAttrMathRegDegree_WriteCallback,
                                        &attrMathDegreeRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_MAX,
                                        "HP3458A_ATTR_MATH_REG_MAX", 0, 0,
                                        hp3458aAttrMathRegMax_ReadCallback,
                                        hp3458aAttrMathRegMax_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_MIN,
                                        "HP3458A_ATTR_MATH_REG_MIN", 0, 0,
                                        hp3458aAttrMathRegMin_ReadCallback,
                                        hp3458aAttrMathRegMin_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_OFFSET,
                                        "HP3458A_ATTR_MATH_REG_OFFSET", 0,
                                        IVI_VAL_NEVER_CACHE,
                                        hp3458aAttrMathRegOffset_ReadCallback,
                                        hp3458aAttrMathRegOffset_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_PERCENT,
                                        "HP3458A_ATTR_MATH_REG_PERCENT", 0, 0,
                                        hp3458aAttrMathRegPercent_ReadCallback,
                                        hp3458aAttrMathRegPercent_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_DB_REF,
                                        "HP3458A_ATTR_MATH_REG_DB_REF", 0, 0,
                                        hp3458aAttrMathRegDbRef_ReadCallback,
                                        hp3458aAttrMathRegDbRef_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_DBM_REF,
                                        "HP3458A_ATTR_MATH_REG_DBM_REF", 50.0, 0,
                                        hp3458aAttrMathRegDbmRef_ReadCallback,
                                        hp3458aAttrMathRegDbmRef_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_MATH_REG_SCALE,
                                        "HP3458A_ATTR_MATH_REG_SCALE", 0, 0,
                                        hp3458aAttrMathRegScale_ReadCallback,
                                        hp3458aAttrMathRegScale_WriteCallback,
                                        &attrMathRegisterRangeTable, 0));
                                        
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_OPC_TIMEOUT,
                                       "HP3458A_ATTR_OPC_TIMEOUT", 5000,
                                       IVI_VAL_DONT_CHECK_STATUS | IVI_VAL_HIDDEN,
                                       VI_NULL, VI_NULL, VI_NULL));
                                       
    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_MAX_NUM_READINGS,
                                       "HP3458A_ATTR_MAX_NUM_READINGS", 2560,
                                       IVI_VAL_HIDDEN,
                                       hp3458aAttrMaxNumReadings_ReadCallback,
                                       VI_NULL, VI_NULL));

    checkErr (Ivi_AddAttributeViInt32 (vi, HP3458A_ATTR_SWEEP_COUNT,
                                       "HP3458A_ATTR_SWEEP_COUNT", 1024, 0,
                                       hp3458aAttrSweepCount_ReadCallback,
                                       hp3458aAttrSweepCount_WriteCallback, VI_NULL));
    checkErr (Ivi_SetAttrCheckCallbackViInt32 (vi, HP3458A_ATTR_SWEEP_COUNT,
                                               hp3458aAttrSweepCount_CheckCallback));

    checkErr (Ivi_AddAttributeViReal64 (vi, HP3458A_ATTR_SWEEP_INTERVAL,
                                        "HP3458A_ATTR_SWEEP_INTERVAL", 0.00002, 0,
                                        hp3458aAttrSweepInterval_ReadCallback,
                                        hp3458aAttrSweepInterval_WriteCallback,
                                        &attrSampleIntervalRangeTable, 0));
    checkErr (Ivi_SetAttrCheckCallbackViReal64 (vi, HP3458A_ATTR_SWEEP_INTERVAL,
                                                hp3458aAttrSweepInterval_CheckCallback));
                                       
        /*- Setup attribute invalidations -----------------------------------*/            
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_FUNCTION,
                                            HP3458A_ATTR_RANGE, VI_TRUE));
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_FUNCTION,
                                            HP3458A_ATTR_TRIGGER_DELAY, VI_TRUE));
                                            
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_RANGE,
                                            HP3458A_ATTR_RESOLUTION_ABSOLUTE, VI_TRUE));
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_RANGE,
                                            HP3458A_ATTR_APERTURE_TIME, VI_TRUE));
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_RANGE,
                                            HP3458A_ATTR_TRIGGER_DELAY, VI_TRUE));
                                            
    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_APERTURE_TIME,
                                            HP3458A_ATTR_TRIGGER_DELAY, VI_TRUE));
    

    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_AC_MIN_FREQ,
                                            HP3458A_ATTR_TRIGGER_DELAY, VI_TRUE));

    checkErr( Ivi_AddAttributeInvalidation (vi, HP3458A_ATTR_AC_MAX_FREQ,
                                            HP3458A_ATTR_TRIGGER_DELAY, VI_TRUE));

Error:
    return error;
}

/*****************************************************************************
 *------------------- End Instrument Driver Source Code ---------------------*
 *****************************************************************************/
