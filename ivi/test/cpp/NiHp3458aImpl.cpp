//:NoHelp
#include <hp3458a.h>
#include "NiHp3458aImpl.h"

namespace NI {

//------------------------------------------------------------------------
//:> Static Constants
//------------------------------------------------------------------------
const Ivi::CFns CNiHp3458aImpl::inherentFns = {
    "hp3458a",
    HP3458A_ATTR_SPECIFIC_DRIVER_PREFIX,
    hp3458a_InitWithOptions, 
    hp3458a_close, 
    hp3458a_reset, 
    hp3458a_ResetWithDefaults, 
    hp3458a_self_test, 
    hp3458a_error_query, 
    hp3458a_error_message, 
    hp3458a_Disable, 
    hp3458a_LockSession, 
    hp3458a_UnlockSession, 
    hp3458a_GetNextInterchangeWarning, 
    hp3458a_ClearInterchangeWarnings, 
    hp3458a_ResetInterchangeCheck, 
    hp3458a_GetNextCoercionRecord, 
    hp3458a_SetAttributeViBoolean, 
    hp3458a_SetAttributeViInt32, 
    hp3458a_SetAttributeViReal64, 
    hp3458a_SetAttributeViString, 
    hp3458a_SetAttributeViSession, 
    hp3458a_GetAttributeViBoolean, 
    hp3458a_GetAttributeViInt32, 
    hp3458a_GetAttributeViReal64, 
    hp3458a_GetAttributeViString, 
    hp3458a_GetAttributeViSession, 
    hp3458a_InvalidateAllAttributes, 
    NULL, // IviDmm_GetSpecificDriverCHandle
    hp3458a_GetChannelName, 
};


const Ivi::Dmm::CFns CNiHp3458aImpl::classFns = {
    hp3458a_ConfigureMeasurement, 
    hp3458a_ConfigureTrigger, 
    hp3458a_Read, 
    hp3458a_Fetch, 
    hp3458a_Abort, 
    hp3458a_Initiate, 
    hp3458a_IsOverRange, 
    hp3458a_ConfigureACBandwidth, 
    NULL, //hp3458a_ConfigureThermocouple
    NULL, //hp3458a_ConfigureRTD
    hp3458a_ConfigureMultiPoint, 
    hp3458a_ReadMultiPoint, 
    hp3458a_FetchMultiPoint, 
    NULL, //hp3458a_SendSoftwareTrigger
};

const Ivi::Hp3458a::CFns CNiHp3458aImpl::specificFns = {
    hp3458a_RecallState,
hp3458a_SaveState,
hp3458a_DeleteState,
hp3458a_DeleteStateMemory,
hp3458a_FetchStats,
hp3458a_FetchPassFail,
hp3458a_ConfigureSubSamplingTrigger,

};

};