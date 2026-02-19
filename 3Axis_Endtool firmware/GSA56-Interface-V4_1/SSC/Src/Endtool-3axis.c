/**
\addtogroup Endtool-3axis Endtool-3axis
@{
*/

/**
\file Endtool-3axis.c
\brief Implementation - CiA 402 based PDO mapping for 3-axis motor control

\version 2.0.0
*/


/*-----------------------------------------------------------------------------------------
------
------    Includes
------
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#include "applInterface.h"

#define _ENDTOOL3AXIS_ 1
#include "Endtool-3axis.h"
#undef _ENDTOOL3AXIS_

/*--------------------------------------------------------------------------------------
------
------    local types and defines
------
--------------------------------------------------------------------------------------*/

/* RxPDO data structure for memory mapping (PC -> Board) */
typedef struct __attribute__((packed)) {
    /* Motor 1 */
    uint16_t ControlWord1;
    int32_t  TargetPosition1;
    int32_t  TargetVelocity1;
    int16_t  TargetTorque1;
    int8_t   ModesOfOperation1;
    uint32_t Kp1;
    uint32_t Kd1;
    /* Motor 2 */
    uint16_t ControlWord2;
    int32_t  TargetPosition2;
    int32_t  TargetVelocity2;
    int16_t  TargetTorque2;
    int8_t   ModesOfOperation2;
    uint32_t Kp2;
    uint32_t Kd2;
    /* Motor 3 */
    uint16_t ControlWord3;
    int32_t  TargetPosition3;
    int32_t  TargetVelocity3;
    int16_t  TargetTorque3;
    int8_t   ModesOfOperation3;
    uint32_t Kp3;
    uint32_t Kd3;
    /* Digital Output */
    int32_t  DO;
} RxPDO_t;

/* TxPDO data structure for memory mapping (Board -> PC) */
typedef struct __attribute__((packed)) {
    /* Motor 1 */
    uint16_t StatusWord1;
    int32_t  PositionActualValue1;
    int32_t  VelocityActualValue1;
    int16_t  TorqueActualValue1;
    int8_t   ModesOfOperationDisplay1;
    uint32_t Kp1_echo;
    uint32_t Kd1_echo;
    /* Motor 2 */
    uint16_t StatusWord2;
    int32_t  PositionActualValue2;
    int32_t  VelocityActualValue2;
    int16_t  TorqueActualValue2;
    int8_t   ModesOfOperationDisplay2;
    uint32_t Kp2_echo;
    uint32_t Kd2_echo;
    /* Motor 3 */
    uint16_t StatusWord3;
    int32_t  PositionActualValue3;
    int32_t  VelocityActualValue3;
    int16_t  TorqueActualValue3;
    int8_t   ModesOfOperationDisplay3;
    uint32_t Kp3_echo;
    uint32_t Kd3_echo;
    /* Digital Input */
    int32_t  DI;
} TxPDO_t;

/*-----------------------------------------------------------------------------------------
------
------    local variables and constants
------
-----------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------
------
------    application specific functions
------
-----------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------
------
------    generic functions
------
-----------------------------------------------------------------------------------------*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    The function is called when an error state was acknowledged by the master

*////////////////////////////////////////////////////////////////////////////////////////

void    APPL_AckErrorInd(UINT16 stateTrans)
{

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from INIT to PREOP when
             all general settings were checked to start the mailbox handler. This function
             informs the application about the state transition, the application can refuse
             the state transition when returning an AL Status error code.
            The return code NOERROR_INWORK can be used, if the application cannot confirm
            the state transition immediately, in that case this function will be called cyclically
            until a value unequal NOERROR_INWORK is returned

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartMailboxHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from PREEOP to INIT
             to stop the mailbox handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopMailboxHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    pIntMask    pointer to the AL Event Mask which will be written to the AL event Mask
                        register (0x204) when this function is succeeded. The event mask can be adapted
                        in this function
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from PREOP to SAFEOP when
           all general settings were checked to start the input handler. This function
           informs the application about the state transition, the application can refuse
           the state transition when returning an AL Status error code.
           The return code NOERROR_INWORK can be used, if the application cannot confirm
           the state transition immediately, in that case the application need to be complete 
           the transition by calling ECAT_StateChange.
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartInputHandler(UINT16 *pIntMask)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from SAFEOP to PREEOP
             to stop the input handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopInputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from SAFEOP to OP when
             all general settings were checked to start the output handler. This function
             informs the application about the state transition, the application can refuse
             the state transition when returning an AL Status error code.
           The return code NOERROR_INWORK can be used, if the application cannot confirm
           the state transition immediately, in that case the application need to be complete 
           the transition by calling ECAT_StateChange.
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartOutputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from OP to SAFEOP
             to stop the output handler. This functions informs the application
             about the state transition, the application cannot refuse
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopOutputHandler(void)
{
    return ALSTATUSCODE_NOERROR;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0(ALSTATUSCODE_NOERROR), NOERROR_INWORK
\param      pInputSize  pointer to save the input process data length
\param      pOutputSize  pointer to save the output process data length

\brief    This function calculates the process data sizes from the actual SM-PDO-Assign
            and PDO mapping
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 APPL_GenerateMapping(UINT16 *pInputSize,UINT16 *pOutputSize)
{
    UINT16 result = ALSTATUSCODE_NOERROR;
    UINT16 InputSize = 0;
    UINT16 OutputSize = 0;

#if COE_SUPPORTED
    UINT16 PDOAssignEntryCnt = 0;
    OBJCONST TOBJECT OBJMEM * pPDO = NULL;
    UINT16 PDOSubindex0 = 0;
    UINT32 *pPDOEntry = NULL;
    UINT16 PDOEntryCnt = 0;
   
    /*Scan object 0x1C12 RXPDO assign*/
    for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sRxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
    {
        pPDO = OBJ_GetObjectHandle(sRxPDOassign.aEntries[PDOAssignEntryCnt]);
        if(pPDO != NULL)
        {
            PDOSubindex0 = *((UINT16 *)pPDO->pVarPtr);
            for(PDOEntryCnt = 0; PDOEntryCnt < PDOSubindex0; PDOEntryCnt++)
            {
                pPDOEntry = (UINT32 *)((UINT8 *)pPDO->pVarPtr + (OBJ_GetEntryOffset((PDOEntryCnt+1),pPDO)>>3));    //goto PDO entry
                // we increment the expected output size depending on the mapped Entry
                OutputSize += (UINT16) ((*pPDOEntry) & 0xFF);
            }
        }
        else
        {
            /*assigned PDO was not found in object dictionary. return invalid mapping*/
            OutputSize = 0;
            result = ALSTATUSCODE_INVALIDOUTPUTMAPPING;
            break;
        }
    }

    OutputSize = (OutputSize + 7) >> 3;

    if(result == 0)
    {
        /*Scan Object 0x1C13 TXPDO assign*/
        for(PDOAssignEntryCnt = 0; PDOAssignEntryCnt < sTxPDOassign.u16SubIndex0; PDOAssignEntryCnt++)
        {
            pPDO = OBJ_GetObjectHandle(sTxPDOassign.aEntries[PDOAssignEntryCnt]);
            if(pPDO != NULL)
            {
                PDOSubindex0 = *((UINT16 *)pPDO->pVarPtr);
                for(PDOEntryCnt = 0; PDOEntryCnt < PDOSubindex0; PDOEntryCnt++)
                {
                    pPDOEntry = (UINT32 *)((UINT8 *)pPDO->pVarPtr + (OBJ_GetEntryOffset((PDOEntryCnt+1),pPDO)>>3));    //goto PDO entry
                    // we increment the expected output size depending on the mapped Entry
                    InputSize += (UINT16) ((*pPDOEntry) & 0xFF);
                }
            }
            else
            {
                /*assigned PDO was not found in object dictionary. return invalid mapping*/
                InputSize = 0;
                result = ALSTATUSCODE_INVALIDINPUTMAPPING;
                break;
            }
        }
    }
    InputSize = (InputSize + 7) >> 3;

#else
#if _WIN32
   #pragma message ("Warning: Define 'InputSize' and 'OutputSize'.")
#else
    #warning "Define 'InputSize' and 'OutputSize'."
#endif
#endif

    *pInputSize = InputSize;
    *pOutputSize = OutputSize;
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\param      pData  pointer to input process data

\brief      This function will copies the inputs from the local memory to the ESC memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
void APPL_InputMapping(UINT16* pData)
{
    TxPDO_t *pTxPDO = (TxPDO_t *)pData;

    /* Motor 1 */
    pTxPDO->StatusWord1 = StatusWord0x6041.StatusWord;
    pTxPDO->PositionActualValue1 = PositionActualValue0x6064.PositionActualValue;
    pTxPDO->VelocityActualValue1 = VelocityActualValue0x606C.VelocityActualValue;
    pTxPDO->TorqueActualValue1 = TorqueActualValue0x6077.TorqueActualValue;
    pTxPDO->ModesOfOperationDisplay1 = ModesOfOperationDisplay0x6061.ModesOfOperationDisplay;
    pTxPDO->Kp1_echo = DigitalInputs0x60FD.Kp_echo;
    pTxPDO->Kd1_echo = DigitalInputs0x60FD.Kd_echo;

    /* Motor 2 */
    pTxPDO->StatusWord2 = StatusWord0x6441.StatusWord;
    pTxPDO->PositionActualValue2 = PositionActualValue0x6464.PositionActualValue;
    pTxPDO->VelocityActualValue2 = VelocityActualValue0x646C.VelocityActualValue;
    pTxPDO->TorqueActualValue2 = TorqueActualValue0x6477.TorqueActualValue;
    pTxPDO->ModesOfOperationDisplay2 = ModesOfOperationDisplay0x6461.ModesOfOperationDisplay;
    pTxPDO->Kp2_echo = DigitalInputs0x64FD.Kp_echo;
    pTxPDO->Kd2_echo = DigitalInputs0x64FD.Kd_echo;

    /* Motor 3 */
    pTxPDO->StatusWord3 = StatusWord0x6841.StatusWord;
    pTxPDO->PositionActualValue3 = PositionActualValue0x6864.PositionActualValue;
    pTxPDO->VelocityActualValue3 = VelocityActualValue0x686C.VelocityActualValue;
    pTxPDO->TorqueActualValue3 = TorqueActualValue0x6877.TorqueActualValue;
    pTxPDO->ModesOfOperationDisplay3 = ModesOfOperationDisplay0x6861.ModesOfOperationDisplay;
    pTxPDO->Kp3_echo = DigitalInputs0x68FD.Kp_echo;
    pTxPDO->Kd3_echo = DigitalInputs0x68FD.Kd_echo;

    /* Digital Input (Button status) */
    pTxPDO->DI = DigitalInput0x60A0.DI;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\param      pData  pointer to output process data

\brief    This function will copies the outputs from the ESC memory to the local memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
void APPL_OutputMapping(UINT16* pData)
{
    RxPDO_t *pRxPDO = (RxPDO_t *)pData;

    /* Motor 1 */
    ControlWord0x6040.ControlWord = pRxPDO->ControlWord1;
    TargetPosition0x607A.TargetPosition = pRxPDO->TargetPosition1;
    TargetVelocity0x60FF.TargetVelocity = pRxPDO->TargetVelocity1;
    TargetTorque0x6071.TargetTorque = pRxPDO->TargetTorque1;
    ModesOfOperation0x6060.ModesOfOperation = pRxPDO->ModesOfOperation1;
    PhysicalOutputs0x60FE.Kp = pRxPDO->Kp1;
    PhysicalOutputs0x60FE.Kd = pRxPDO->Kd1;

    /* Motor 2 */
    ControlWord0x6440.ControlWord = pRxPDO->ControlWord2;
    TargetPosition0x647A.TargetPosition = pRxPDO->TargetPosition2;
    TargetVelocity0x64FF.TargetVelocity = pRxPDO->TargetVelocity2;
    TargetTorque0x6471.TargetTorque = pRxPDO->TargetTorque2;
    ModesOfOperation0x6460.ModesOfOperation = pRxPDO->ModesOfOperation2;
    PhysicalOutputs0x64FE.Kp = pRxPDO->Kp2;
    PhysicalOutputs0x64FE.Kd = pRxPDO->Kd2;

    /* Motor 3 */
    ControlWord0x6840.ControlWord = pRxPDO->ControlWord3;
    TargetPosition0x687A.TargetPosition = pRxPDO->TargetPosition3;
    TargetVelocity0x68FF.TargetVelocity = pRxPDO->TargetVelocity3;
    TargetTorque0x6871.TargetTorque = pRxPDO->TargetTorque3;
    ModesOfOperation0x6860.ModesOfOperation = pRxPDO->ModesOfOperation3;
    PhysicalOutputs0x68FE.Kp = pRxPDO->Kp3;
    PhysicalOutputs0x68FE.Kd = pRxPDO->Kd3;

    /* Digital Output (LED control) */
    DigitalOutput0x60A1.DO = pRxPDO->DO;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
\brief    This function will called from the synchronisation ISR 
            or from the mainloop if no synchronisation is supported
*////////////////////////////////////////////////////////////////////////////////////////
void APPL_Application(void)
{
    /* 
     * This function should be modified to call your motor control logic.
     * The RxPDO objects contain the commanded values from PC.
     * Update TxPDO objects with actual motor feedback values.
     * 
     * Example:
     * - Read motor encoder values -> update PositionActualValue0x6064, etc.
     * - Read motor current -> update TorqueActualValue0x6077, etc.
     * - Echo Kp/Kd values for verification
     */
    
    /* Echo Kp/Kd values for verification */
    DigitalInputs0x60FD.Kp_echo = PhysicalOutputs0x60FE.Kp;
    DigitalInputs0x60FD.Kd_echo = PhysicalOutputs0x60FE.Kd;
    DigitalInputs0x64FD.Kp_echo = PhysicalOutputs0x64FE.Kp;
    DigitalInputs0x64FD.Kd_echo = PhysicalOutputs0x64FE.Kd;
    DigitalInputs0x68FD.Kp_echo = PhysicalOutputs0x68FE.Kp;
    DigitalInputs0x68FD.Kd_echo = PhysicalOutputs0x68FE.Kd;

    /* Echo ModesOfOperation to ModesOfOperationDisplay */
    ModesOfOperationDisplay0x6061.ModesOfOperationDisplay = ModesOfOperation0x6060.ModesOfOperation;
    ModesOfOperationDisplay0x6461.ModesOfOperationDisplay = ModesOfOperation0x6460.ModesOfOperation;
    ModesOfOperationDisplay0x6861.ModesOfOperationDisplay = ModesOfOperation0x6860.ModesOfOperation;

    /* Call your motor control processing function here */
    extern void process_app(void);
    process_app();
}

#if EXPLICIT_DEVICE_ID
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    The Explicit Device ID of the EtherCAT slave

 \brief     Calculate the Explicit Device ID
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 APPL_GetDeviceID()
{
#if _WIN32
   #pragma message ("Warning: Implement explicit Device ID latching")
#else
    #warning "Implement explicit Device ID latching"
#endif
    /* Explicit Device 5 is expected by Explicit Device ID conformance tests*/
    return 0x5;
}
#endif



#if USE_DEFAULT_MAIN
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This is the main function

*////////////////////////////////////////////////////////////////////////////////////////
#if _PIC24
int main(void)
#else
void main(void)
#endif
{
    /* initialize the Hardware and the EtherCAT Slave Controller */
#if FC1100_HW
    if(HW_Init())
    {
        HW_Release();
        return;
    }
#else
    HW_Init();
#endif
    MainInit();

    bRunApplication = TRUE;
    do
    {
        MainLoop();
        
    } while (bRunApplication == TRUE);

    HW_Release();
#if _PIC24
    return 0;
#endif
}
#endif //#if USE_DEFAULT_MAIN
/** @} */
