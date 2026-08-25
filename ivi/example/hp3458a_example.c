/***************************************************************************** 
 *  (c) 1999 - 2015 National Instruments Corporation.  All Rights Reserved.  * 
 *****************************************************************************/

/*****************************************************************************
 *  hp3458a Instrument Driver Sample Program                              
 *  Developed with LabWindows/CVI 5.1                                     
 *  Original Release: 3/1/99                                  
 *
 *  Purpose:  This sample program initializes the DMM, configures it for a 
 *            basic measurement, acquires a measurement, and displays the 
 *            measured value in a message pop-up.
 *
 *            To run this sample program, do the following:
 *            1) Create a new project in LabWindows/CVI.
 *            2) Add this file to the project.  To add files to the project,
 *               select the Add Files To Project from the Edit menu of the 
 *               Project window.
 *            3) Add one of the following files to the project:
 *               hp3458a.fp, hp3458a.c, or hp3458a.lib.
 *            4) Check that the resource name used in hp3458a_InitWithOptions()
 *               is correct. If simulating, change flag to simulate.
 *            5) Run the project.
 *
 *            VCC or Borland Users:
 *            This example uses CVI's MessagePopup() to display the
 *            measured value.  You will need to replace this function with a 
 *            printf() or similar display function.  You will then need to 
 *            remove the #include <userint.h> statement.  You can then follow 
 *            the above directions for CVI users.
*****************************************************************************/

#include <stdio.h>
#include <userint.h>
#include "hp3458a.h"

main ()

{
    ViSession hp3458a;
    ViStatus  error = VI_SUCCESS;
    ViReal64  reading;
    ViChar    msgStr[256];  


        /* 
            If you want to run this sample program and the instrument is not
            present, set the Simulate flag to 1.  (Example:  "Simulate = 1")
        */
    checkErr( hp3458a_InitWithOptions ("GPIB::22::INSTR", VI_TRUE, VI_TRUE,
                                    "Simulate=0,RangeCheck=1,QueryInstrStatus=0,Cache=1",
                                    &hp3458a));
                                 
    checkErr( hp3458a_ConfigureMeasurement (hp3458a, HP3458A_VAL_DC_VOLTS, 10.0, 0.0001));

    checkErr( hp3458a_ConfigureTrigger (hp3458a, HP3458A_VAL_IMMEDIATE, 0.001));

    checkErr( hp3458a_Read (hp3458a, 5000, &reading));
    
    sprintf (msgStr, "Reading = %f", reading);
    MessagePopup ("Measurement", msgStr);
    
Error:
    if (error != VI_SUCCESS)
        {
            ViChar   errStr[2048];

            hp3458a_GetError (hp3458a, &error, 2048, errStr);
            MessagePopup ("Error!", errStr);
        }
    
    if (hp3458a)
        hp3458a_close (hp3458a);
}
