#define _WIN32_DCOM
#include <comdef.h>
#include <Wbemidl.h>

#pragma comment(lib, "wbemuuid.lib")
int main(int argc, char **argv)
{
    HRESULT hres = NULL;

    BOOL bInitilized = FALSE;

    BSTR ClassName = SysAllocString(L"Win32_ShadowCopy"),
         MethodName = SysAllocString(L"Create");

    VARIANT varVolume,
        varShadowID,
        varReturnValue;

    IWbemLocator *pLoc = NULL;

    IWbemServices *pSvc = NULL;

    IWbemClassObject *pClass = NULL,
                     *pInParamsDefinition = NULL,
                     *pClassInstance = NULL,
                     *pOutParams = NULL;

    // initialize COM library

    hres = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        return 1;
    }

    bInitilized = TRUE;

    // set COM security levels
    hres = CoInitializeSecurity(
        NULL,
        -1,
        NULL,
        NULL,
        RPC_C_AUTHN_LEVEL_DEFAULT,
        RPC_C_IMP_LEVEL_IMPERSONATE,
        NULL,
        EOAC_NONE,
        NULL);

    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        goto end;
        return 1;
    }

    // get the initial locator to WMI
    hres = CoCreateInstance(
        CLSID_WbemLocator,
        0,
        CLSCTX_INPROC_SERVER,
        IID_IWbemLocator, (LPVOID *)&pLoc);

    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        goto end;
        return 1;
    }

    // connect to the local root\cimv2 namespace
    hres = pLoc->ConnectServer(
        _bstr_t(L"ROOT\\CIMV2"),
        NULL,
        NULL,
        0,
        NULL,
        0,
        0,
        &pSvc);

    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        goto end;
        return 1;
    }

    printf("Connected to ROOT\\CIMV2 WMI namespace\n");

    // set security levels for the proxy
    hres = CoSetProxyBlanket(
        pSvc,
        RPC_C_AUTHN_WINNT,
        RPC_C_AUTHZ_NONE,
        NULL,
        RPC_C_AUTHN_LEVEL_CALL,
        RPC_C_IMP_LEVEL_IMPERSONATE,
        NULL,
        EOAC_NONE);

    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        goto end;
        return 1;
    }

    hres = pSvc->GetObject(ClassName, 0, NULL, &pClass, NULL);

    hres = pClass->GetMethod(MethodName, 0, &pInParamsDefinition, NULL);

    hres = pInParamsDefinition->SpawnInstance(0, &pClassInstance);

    varVolume.vt = VT_BSTR;
    varVolume.bstrVal = _bstr_t(L"C:\\");

    hres = pClassInstance->Put(L"Volume", 0, &varVolume, 0);
    wprintf(L"The Volume is : %s\n", V_BSTR(&varVolume));

    // and finally - execute method
    hres = pSvc->ExecMethod(ClassName, MethodName, 0, NULL, pClassInstance, &pOutParams, NULL);

    if (FAILED(hres))
    {
        printf("Error code = 0x%x\n", hres);
        goto end;
        return 1;
    }

    hres = pOutParams->Get(_bstr_t(L"ReturnValue"), 0, &varReturnValue, NULL, 0);
    hres = pOutParams->Get(_bstr_t(L"ShadowID"), 0, &varShadowID, NULL, 0);
    wprintf(L"The Return Value is : %s\n", V_BSTR(&varReturnValue));
    wprintf(L"The ShadowID is : %s\n", V_BSTR(&varShadowID));

end:
    if ((varVolume.vt != VT_NULL) && (varVolume.vt != VT_EMPTY))
        VariantClear(&varVolume);
    if ((varReturnValue.vt != VT_NULL) && (varReturnValue.vt != VT_EMPTY))
        VariantClear(&varReturnValue);
    if ((varShadowID.vt != VT_NULL) && (varShadowID.vt != VT_EMPTY))
        VariantClear(&varShadowID);

    SysFreeString(ClassName);
    SysFreeString(MethodName);

    if (pClass)
        pClass->Release();
    if (pClassInstance)
        pClassInstance->Release();
    if (pInParamsDefinition)
        pInParamsDefinition->Release();
    if (pOutParams)
        pOutParams->Release();
    if (pLoc)
        pLoc->Release();
    if (pSvc)
        pSvc->Release();
    if (bInitilized == TRUE)
        CoUninitialize();
    return 0;
}