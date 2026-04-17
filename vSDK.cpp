#include "vSDK.h"

vSDK::vSDK(){}

vSDK::~vSDK()
{
    if (m_vSdkDllLib)
    {
        m_vSdkDllLib->unload();
    }
    /*FreeLibrary(hInst);*/
}

// VSDK_EXPORT int vSDK_Init(const char *_exe_path);
int vSDK::vSDK_Init(const char* ExePath)
{
    int result=0;
QString dllPath = "";
#ifdef Q_OS_WIN
    if (!ExePath || !*ExePath)
    {
        dllPath = "vSdk.dll";
    }
    else
    {
        dllPath = QString::fromStdString(std::string(ExePath)) + "/vSdk.dll";
    }
    m_vSdkDllLib = new QLibrary(dllPath);
#endif

#ifdef Q_OS_LINUX
    if (!ExePath || !*ExePath)
    {
        dllPath = "./libvSdk.so";
    }
    else
    {
        dllPath = QString::fromStdString(std::string(ExePath)) + "/libvSdk.so";
    }
    m_vSdkDllLib = new QLibrary(dllPath);
#endif

#ifdef Q_OS_MAC
    if (!ExePath || !*ExePath)
    {
        dllPath = "./libvSdk.dylib";
    }
    else
    {
        dllPath = QString::fromStdString(std::string(ExePath)) + "/libvSdk.dylib";
    }
    m_vSdkDllLib = new QLibrary(dllPath);
#endif

    if (m_vSdkDllLib->load())
    {
        qDebug() << "[vSDK_Init] DLL loaded successfully:" << dllPath;
        typedef int (/*_stdcall*/ *vSDK_Init)(const char* ExePath);
        vSDK_Init vSDK_function=(vSDK_Init)m_vSdkDllLib->resolve("vSDK_Init");
        if(vSDK_function)
        {
            qDebug() << "[vSDK_Init] Function resolved, calling with path:" << ExePath;
            result = vSDK_function(ExePath);
            qDebug() << "[vSDK_Init] Function returned result:" << result;
        }
        else
        {
            qDebug() << "[vSDK_Init] Error: Failed to resolve vSDK_Init";
        }
    }
    else
    {
        qDebug() << "[vSDK_Init] Error: Failed to load vSDK DLL:" << dllPath;
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_AES128Encryption(const char* val);
const char* vSDK::vSDK_AES128Encryption(const char* Val)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_AES128Encryption)(const char* Val);
    vSDK_AES128Encryption vSDK_function= reinterpret_cast<vSDK_AES128Encryption>(m_vSdkDllLib->resolve("vSDK_AES128Encryption"));
    if(vSDK_function)
    {
        result = vSDK_function(Val);
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_AES128Decryption(const char* val);
const char* vSDK::vSDK_AES128Decryption(const char* Val)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_AES128Decryption)(const char* Val);
    vSDK_AES128Decryption vSDK_function= reinterpret_cast<vSDK_AES128Decryption>(m_vSdkDllLib->resolve("vSDK_AES128Decryption"));
    if(vSDK_function)
    {
        result = vSDK_function(Val);
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_AES128Encryption3(const char* val,const char* key,const char* iv);
const char* vSDK::vSDK_AES128Encryption3(const char* Val, const char* Key, const char* Iv)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_AES128Encryption3)(const char* Val, const char* Key, const char* Iv);
    vSDK_AES128Encryption3 vSDK_function= reinterpret_cast<vSDK_AES128Encryption3>(m_vSdkDllLib->resolve("vSDK_AES128Encryption3"));
    if(vSDK_function)
    {
        result = vSDK_function(Val, Key, Iv);
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_AES128Decryption3(const char* val,const char* key,const char* iv);
const char* vSDK::vSDK_AES128Decryption3(const char* Val, const char* Key, const char* Iv)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_AES128Decryption3)(const char* Val, const char* Key, const char* Iv);
    vSDK_AES128Decryption3 vSDK_function= reinterpret_cast<vSDK_AES128Decryption3>(m_vSdkDllLib->resolve("vSDK_AES128Decryption3"));
    if(vSDK_function)
    {
        result = vSDK_function(Val, Key, Iv);
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_EncDecFunction_Base64Encode(const char* inputs);
const char* vSDK::vSDK_EncDecFunction_Base64Encode(const char* Inputs)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_EncDecFunction_Base64Encode)(const char* Inputs);
    vSDK_EncDecFunction_Base64Encode vSDK_function= reinterpret_cast<vSDK_EncDecFunction_Base64Encode>(m_vSdkDllLib->resolve("vSDK_EncDecFunction_Base64Encode"));
    if(vSDK_function)
    {
        result = vSDK_function(Inputs);
    }
    return result;
}

// VSDK_EXPORT const char* vSDKEncDecFunction_Base64Decode(const char* inputs);
const char* vSDK::vSDKEncDecFunction_Base64Decode(const char* Inputs)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDKEncDecFunction_Base64Decode)(const char* Inputs);
    vSDKEncDecFunction_Base64Decode vSDK_function= reinterpret_cast<vSDKEncDecFunction_Base64Decode>(m_vSdkDllLib->resolve("vSDKEncDecFunction_Base64Decode"));
    if(vSDK_function)
    {
        result = vSDK_function(Inputs);
    }
    return result;
}
//----original file----vsdk.h
 //非望友产品，其他应用程序使用时，需先调用vSDK_Init
 //const char* _exe_path,应用程序目录全路径
// VSDK_EXPORT int vSDK_Init(const char* _exe_path);
int vSDK::vSDK_Init_removed(const char* Exepath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Init_removed)(const char* Exepath);
    vSDK_Init_removed vSDK_function= reinterpret_cast<vSDK_Init_removed>(m_vSdkDllLib->resolve("vSDK_Init_removed"));
    if(vSDK_function)
    {
        result = vSDK_function(Exepath);
    }
    return result;
}

 //const int _PID:主程序的进程号PID; const char* _exe_path,应用程序目录全路径
// VSDK_EXPORT int vSDK_PID_Init(const int _PID, const char* _exe_path);
int vSDK::vSDK_PID_Init(const int PID, const char* Exepath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PID_Init)(const int PID, const char* Exepath);
    vSDK_PID_Init vSDK_function= reinterpret_cast<vSDK_PID_Init>(m_vSdkDllLib->resolve("vSDK_PID_Init"));
    if(vSDK_function)
    {
        result = vSDK_function(PID, Exepath);
    }
    return result;
}

 //非望友产品，其他应用程序使用时，打开工程调用vSDK_OpenJob，
 //const char* _JobPath,望友工程全路径（含.job）；返回值Job &_Job
// VSDK_EXPORT int vSDK_OpenJob(const char* _JobPath, Job &_Job);
int vSDK::vSDK_OpenJob(const char* JobPath, void* &Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_OpenJob)(const char* JobPath, void* &Job);
    vSDK_OpenJob vSDK_function= reinterpret_cast<vSDK_OpenJob>(m_vSdkDllLib->resolve("vSDK_OpenJob"));
    if(vSDK_function)
    {
        result = vSDK_function(JobPath, Job);
    }
    return result;
}

 //保存工程
// VSDK_EXPORT int vSDK_SaveJob();
int vSDK::vSDK_SaveJob()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SaveJob)();
    vSDK_SaveJob vSDK_function= reinterpret_cast<vSDK_SaveJob>(m_vSdkDllLib->resolve("vSDK_SaveJob"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

 //关闭工程,const bool _bSave(true:保存，false:不保存）
// VSDK_EXPORT int vSDK_CloseJob(const bool _bSave);
int vSDK::vSDK_CloseJob(const bool BSave)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CloseJob)(const bool BSave);
    vSDK_CloseJob vSDK_function= reinterpret_cast<vSDK_CloseJob>(m_vSdkDllLib->resolve("vSDK_CloseJob"));
    if(vSDK_function)
    {
        result = vSDK_function(BSave);
    }
    return result;
}

// VSDK_EXPORT int vSDK_AddJob(Job &_Job);
int vSDK::vSDK_AddJob(void* &Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AddJob)(void* &Job);
    vSDK_AddJob vSDK_function= reinterpret_cast<vSDK_AddJob>(m_vSdkDllLib->resolve("vSDK_AddJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

 //Auto读入Gerber数据时，使用
// VSDK_EXPORT int vSDK_Get_CurrentJob(Job &_Job);
int vSDK::vSDK_Get_CurrentJob(void* &Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Get_CurrentJob)(void* &Job);
    vSDK_Get_CurrentJob vSDK_function= reinterpret_cast<vSDK_Get_CurrentJob>(m_vSdkDllLib->resolve("vSDK_Get_CurrentJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

 //获取当前Job路径
// VSDK_EXPORT int vSDK_Get_CurrentJobPath(char* &_cJobPath);
int vSDK::vSDK_Get_CurrentJobPath(char* &cJobPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Get_CurrentJobPath)(char* &cJobPath);
    vSDK_Get_CurrentJobPath vSDK_function= reinterpret_cast<vSDK_Get_CurrentJobPath>(m_vSdkDllLib->resolve("vSDK_Get_CurrentJobPath"));
    if(vSDK_function)
    {
        result = vSDK_function(cJobPath);
    }
    return result;
}

int vSDK::vSDK_GetCurrentProjectLoadType(int &_iLoadType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetCurrentProjectLoadType)(int &_iLoadType);
    vSDK_GetCurrentProjectLoadType vSDK_function= reinterpret_cast<vSDK_GetCurrentProjectLoadType>(m_vSdkDllLib->resolve("vSDK_GetCurrentProjectLoadType"));
    if(vSDK_function)
    {
        result = vSDK_function(_iLoadType);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_AutoImportCAD(Job &_Job, const char* _cCADFileName, const char* _cSaveJobPath);
int vSDK::vSDK_AutoImportCAD(void* &Job, const char* CCADFileName, const char* CSaveJobPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoImportCAD)(void* &Job, const char* CCADFileName, const char* CSaveJobPath);
    vSDK_AutoImportCAD vSDK_function= reinterpret_cast<vSDK_AutoImportCAD>(m_vSdkDllLib->resolve("vSDK_AutoImportCAD"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, CCADFileName, CSaveJobPath);
    }
    return result;
}

 //const int _iGerberOrDrill(1:Gerber(RS-274-X),2:Drill)
 //int _Drill_iUnit(1:MM,2:Inch)
 //int _Drill_iZerosMode(1:front,2:behind)
// VSDK_EXPORT int vSDK_AutoImportGerberOrDrill(Pcb _Pcb, const char* _cExeFilePath, const char* _cGerberFileName, const int _iGerberOrDrill, int _Drill_iUnit, int _Drill_iZerosMode, int _Drill_iZerosFront_X, int _Drill_iZerosBehind_X, int _Drill_iZerosFront_Y, int _Drill_iZerosBehind_Y, int &_iLayerID);
int vSDK::vSDK_AutoImportGerberOrDrill(void* Pcb, const char* CExeFilePath, const char* CGerberFileName, const int IGerberOrDrill, int DrilliUnit, int DrilliZerosMode, int DrilliZerosFrontX, int DrilliZerosBehindX, int DrilliZerosFrontY, int DrilliZerosBehindY, int &iLayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoImportGerberOrDrill)(void* Pcb, const char* CExeFilePath, const char* CGerberFileName, const int IGerberOrDrill, int DrilliUnit, int DrilliZerosMode, int DrilliZerosFrontX, int DrilliZerosBehindX, int DrilliZerosFrontY, int DrilliZerosBehindY, int &iLayerID);
    vSDK_AutoImportGerberOrDrill vSDK_function= reinterpret_cast<vSDK_AutoImportGerberOrDrill>(m_vSdkDllLib->resolve("vSDK_AutoImportGerberOrDrill"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CExeFilePath, CGerberFileName, IGerberOrDrill, DrilliUnit, DrilliZerosMode, DrilliZerosFrontX, DrilliZerosBehindX, DrilliZerosFrontY, DrilliZerosBehindY, iLayerID);
    }
    return result;
}

 //const double _Unit:变mm单位的值，const int _iMode (1:合并为一层)
// VSDK_EXPORT int vSDK_ImportDxfFile(Pcb _Pcb, const char* _cExeFilePath, const char* _cDXFFileName, const double _Unit, const int _iMode);
int vSDK::vSDK_ImportDxfFile(void* Pcb, const char* CExeFilePath, const char* CDXFFileName, const double Unit, const int IMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ImportDxfFile)(void* Pcb, const char* CExeFilePath, const char* CDXFFileName, const double Unit, const int IMode);
    vSDK_ImportDxfFile vSDK_function= reinterpret_cast<vSDK_ImportDxfFile>(m_vSdkDllLib->resolve("vSDK_ImportDxfFile"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CExeFilePath, CDXFFileName, Unit, IMode);
    }
    return result;
}

// VSDK_EXPORT int vSDK_AutoFinishJob(Job _Job, const char* _cjobPath, const char* _cjobname, const char* _cSaveJobPath);
int vSDK::vSDK_AutoFinishJob(void* Job, const char* CjobPath, const char* Cjobname, const char* CSaveJobPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoFinishJob)(void* Job, const char* CjobPath, const char* Cjobname, const char* CSaveJobPath);
    vSDK_AutoFinishJob vSDK_function= reinterpret_cast<vSDK_AutoFinishJob>(m_vSdkDllLib->resolve("vSDK_AutoFinishJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, CjobPath, Cjobname, CSaveJobPath);
    }
    return result;
}

 //--------
 //自动BOM读入
// VSDK_EXPORT int vSDK_AutoImportBOM(Pcb _Pcb, const char* _cExeFilePath, const char* _cBOMTempFileName, const char* _cBomFile, const char* _cSheetName, void* para1, void* para2);
int vSDK::vSDK_AutoImportBOM(void* Pcb, const char* CExeFilePath, const char* CBOMTempFileName, const char* CBomFile, const char* CSheetName, void* Para1, void* Para2)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoImportBOM)(void* Pcb, const char* CExeFilePath, const char* CBOMTempFileName, const char* CBomFile, const char* CSheetName, void* Para1, void* Para2);
    vSDK_AutoImportBOM vSDK_function= reinterpret_cast<vSDK_AutoImportBOM>(m_vSdkDllLib->resolve("vSDK_AutoImportBOM"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CExeFilePath, CBOMTempFileName, CBomFile, CSheetName, Para1, Para2);
    }
    return result;
}

 //--------
 //根据PcbName获取Pcb
// VSDK_EXPORT int vSDK_GetPcbByName(const char* _PcbName, Pcb &_Pcb);
int vSDK::vSDK_GetPcbByName(const char* PcbName, void* &Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPcbByName)(const char* PcbName, void* &Pcb);
    vSDK_GetPcbByName vSDK_function= reinterpret_cast<vSDK_GetPcbByName>(m_vSdkDllLib->resolve("vSDK_GetPcbByName"));
    if(vSDK_function)
    {
        result = vSDK_function(PcbName, Pcb);
    }
    return result;
}

 //在Job中增加Pcb
// VSDK_EXPORT int vSDK_Job_AddPcb(Job _Job, const char* pcbName, Pcb &_Pcb);
int vSDK::vSDK_Job_AddPcb(void* Job, const char* PcbName, void* &Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_AddPcb)(void* Job, const char* PcbName, void* &Pcb);
    vSDK_Job_AddPcb vSDK_function= reinterpret_cast<vSDK_Job_AddPcb>(m_vSdkDllLib->resolve("vSDK_Job_AddPcb"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbName, Pcb);
    }
    return result;
}

 //Job中根据Pcb名删除Pcb
// VSDK_EXPORT int vSDK_Job_DeletePcb(Job _Job, const char* pcbName);
int vSDK::vSDK_Job_DeletePcb(void* Job, const char* PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_DeletePcb)(void* Job, const char* PcbName);
    vSDK_Job_DeletePcb vSDK_function= reinterpret_cast<vSDK_Job_DeletePcb>(m_vSdkDllLib->resolve("vSDK_Job_DeletePcb"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_UpdateVayoAfterAddPcbs(Job _Job, void** _Pcbs, int _PcbNum);
int vSDK::vSDK_UpdateVayoAfterAddPcbs(void* Job, void** Pcbs, int PcbNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_UpdateVayoAfterAddPcbs)(void* Job, void** Pcbs, int PcbNum);
    vSDK_UpdateVayoAfterAddPcbs vSDK_function= reinterpret_cast<vSDK_UpdateVayoAfterAddPcbs>(m_vSdkDllLib->resolve("vSDK_UpdateVayoAfterAddPcbs"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, Pcbs, PcbNum);
    }
    return result;
}

 //获取Job中Pcb数量
// VSDK_EXPORT int vSDK_Job_GetPcbListCount(Job _Job, int &_PcbCount);
int vSDK::vSDK_Job_GetPcbListCount(void* Job, int &PcbCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetPcbListCount)(void* Job, int &PcbCount);
    vSDK_Job_GetPcbListCount vSDK_function= reinterpret_cast<vSDK_Job_GetPcbListCount>(m_vSdkDllLib->resolve("vSDK_Job_GetPcbListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbCount);
    }
    return result;
}

 //根据序号（0~n），获取Job中序号对应的Pcb
// VSDK_EXPORT int vSDK_Job_GetPcbByIndex(Job _Job, int _PcbIndex, Pcb &_Pcb);
int vSDK::vSDK_Job_GetPcbByIndex(void* Job, int PcbIndex, void* &Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetPcbByIndex)(void* Job, int PcbIndex, void* &Pcb);
    vSDK_Job_GetPcbByIndex vSDK_function= reinterpret_cast<vSDK_Job_GetPcbByIndex>(m_vSdkDllLib->resolve("vSDK_Job_GetPcbByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbIndex, Pcb);
    }
    return result;
}

 //切换Pcb时使用
 //VSDK_EXPORT int vSDK_SwitchPcbStart();
 //VSDK_EXPORT int vSDK_SwitchPcbEnd();
 //根据序号（0~n），切换Job中序号对应的Pcb，然后调用vSDK_Job_GetCurrentPcb，获取当前的Pcb
// VSDK_EXPORT int vSDK_SwitchCurrentPcbByIndex(const int _Index);
int vSDK::vSDK_SwitchCurrentPcbByIndex(const int Index)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SwitchCurrentPcbByIndex)(const int Index);
    vSDK_SwitchCurrentPcbByIndex vSDK_function= reinterpret_cast<vSDK_SwitchCurrentPcbByIndex>(m_vSdkDllLib->resolve("vSDK_SwitchCurrentPcbByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Index);
    }
    return result;
}

 //获取当前工程路径，工程保存完才能使用
// VSDK_EXPORT int vSDK_Job_GetCurrentPcbPath(Job _Job, char* &_cPcbPath);
int vSDK::vSDK_Job_GetCurrentPcbPath(void* Job, char* &cPcbPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetCurrentPcbPath)(void* Job, char* &cPcbPath);
    vSDK_Job_GetCurrentPcbPath vSDK_function= reinterpret_cast<vSDK_Job_GetCurrentPcbPath>(m_vSdkDllLib->resolve("vSDK_Job_GetCurrentPcbPath"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, cPcbPath);
    }
    return result;
}

 //获取Job中BOM数量
// VSDK_EXPORT int vSDK_Job_GetBOMCount(Job _Job, int &_BOMCount);
int vSDK::vSDK_Job_GetBOMCount(void* Job, int &BOMCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetBOMCount)(void* Job, int &BOMCount);
    vSDK_Job_GetBOMCount vSDK_function= reinterpret_cast<vSDK_Job_GetBOMCount>(m_vSdkDllLib->resolve("vSDK_Job_GetBOMCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOMCount);
    }
    return result;
}

 //根据序号（0~n），获取Job中序号对应的BOM
// VSDK_EXPORT int vSDK_Job_GetBOMByIndex(Job _Job, int _BOMIndex, BOM &_BOM);
int vSDK::vSDK_Job_GetBOMByIndex(void* Job, int BOMIndex, void* &BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetBOMByIndex)(void* Job, int BOMIndex, void* &BOM);
    vSDK_Job_GetBOMByIndex vSDK_function= reinterpret_cast<vSDK_Job_GetBOMByIndex>(m_vSdkDllLib->resolve("vSDK_Job_GetBOMByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOMIndex, BOM);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Job_DeleteBOM(Job _Job, BOM _BOM);
int vSDK::vSDK_Job_DeleteBOM(void* Job, void* BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_DeleteBOM)(void* Job, void* BOM);
    vSDK_Job_DeleteBOM vSDK_function= reinterpret_cast<vSDK_Job_DeleteBOM>(m_vSdkDllLib->resolve("vSDK_Job_DeleteBOM"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOM);
    }
    return result;
}

//-------------------------------------------------------------
 //vSDK_GetCurrentJob是我们exe打开时使用，Python等不可用
// VSDK_EXPORT int vSDK_GetCurrentJob(Job &_Job);
int vSDK::vSDK_GetCurrentJob(void* &Job)
{
    int result=0;
    qDebug() << "[vSDK_GetCurrentJob] Start";
    if (!m_vSdkDllLib) {
        qDebug() << "[vSDK_GetCurrentJob] Error: m_vSdkDllLib is nullptr";
        return -1;
    }
    if (!m_vSdkDllLib->isLoaded()) {
        qDebug() << "[vSDK_GetCurrentJob] Error: DLL not loaded";
        return -1;
    }
    qDebug() << "[vSDK_GetCurrentJob] DLL is loaded, resolving function...";
    typedef int (/*_stdcall*/ *vSDK_GetCurrentJob)(void* &Job);
    vSDK_GetCurrentJob vSDK_function= reinterpret_cast<vSDK_GetCurrentJob>(m_vSdkDllLib->resolve("vSDK_GetCurrentJob"));
    if(!vSDK_function)
    {
        qDebug() << "[vSDK_GetCurrentJob] Error: Failed to resolve vSDK_GetCurrentJob";
        return -1;
    }
    qDebug() << "[vSDK_GetCurrentJob] Function resolved, calling...";
    result = vSDK_function(Job);
    qDebug() << "[vSDK_GetCurrentJob] Function called, result:" << result;
    return result;
}

 //获取当前的Pcb
// VSDK_EXPORT int vSDK_Job_GetCurrentPcb(Job _Job, Pcb &_Pcb);
int vSDK::vSDK_Job_GetCurrentPcb(void* Job, void* &Pcb)
{
    int result=0;
    qDebug() << "[vSDK_Job_GetCurrentPcb] Start, Job:" << Job;
    if (!m_vSdkDllLib || !m_vSdkDllLib->isLoaded()) {
        qDebug() << "[vSDK_Job_GetCurrentPcb] Error: DLL not loaded";
        return -1;
    }
    typedef int (/*_stdcall*/ *vSDK_Job_GetCurrentPcb)(void* Job, void* &Pcb);
    vSDK_Job_GetCurrentPcb vSDK_function= reinterpret_cast<vSDK_Job_GetCurrentPcb>(m_vSdkDllLib->resolve("vSDK_Job_GetCurrentPcb"));
    if(!vSDK_function)
    {
        qDebug() << "[vSDK_Job_GetCurrentPcb] Error: Failed to resolve function";
        return -1;
    }
    result = vSDK_function(Job, Pcb);
    qDebug() << "[vSDK_Job_GetCurrentPcb] result:" << result << "Pcb:" << Pcb;
    return result;
}

 //获取PcbName
// VSDK_EXPORT int vSDK_Pcb_GetPcbName(Pcb _Pcb, char* &PcbName);
int vSDK::vSDK_Pcb_GetPcbName(void* Pcb, char* &PcbName)
{
    int result=0;
    qDebug() << "[vSDK_Pcb_GetPcbName] Start, Pcb:" << Pcb;
    if (!m_vSdkDllLib || !m_vSdkDllLib->isLoaded()) {
        qDebug() << "[vSDK_Pcb_GetPcbName] Error: DLL not loaded";
        return -1;
    }
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbName)(void* Pcb, char* &PcbName);
    vSDK_Pcb_GetPcbName vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbName>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPcbName"));
    if(!vSDK_function)
    {
        qDebug() << "[vSDK_Pcb_GetPcbName] Error: Failed to resolve function";
        return -1;
    }
    result = vSDK_function(Pcb, PcbName);
    qDebug() << "[vSDK_Pcb_GetPcbName] result:" << result << "PcbName:" << PcbName;
    return result;
}

 //刷新元件信息
// VSDK_EXPORT int vSDK_Job_RefreshPartInfoTable(Job _Job);
int vSDK::vSDK_Job_RefreshPartInfoTable(void* Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_RefreshPartInfoTable)(void* Job);
    vSDK_Job_RefreshPartInfoTable vSDK_function= reinterpret_cast<vSDK_Job_RefreshPartInfoTable>(m_vSdkDllLib->resolve("vSDK_Job_RefreshPartInfoTable"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

//Pcb相关
// VSDK_EXPORT int vSDK_Pcb_GetBoard(Pcb _Pcb, Board &_Board);
int vSDK::vSDK_Pcb_GetBoard(void* Pcb, void* &Board)
{
    int result=0;
    qDebug() << "[vSDK_Pcb_GetBoard] Start, Pcb:" << Pcb;
    if (!m_vSdkDllLib || !m_vSdkDllLib->isLoaded()) {
        qDebug() << "[vSDK_Pcb_GetBoard] Error: DLL not loaded";
        return -1;
    }
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBoard)(void* Pcb, void* &Board);
    vSDK_Pcb_GetBoard vSDK_function= reinterpret_cast<vSDK_Pcb_GetBoard>(m_vSdkDllLib->resolve("vSDK_Pcb_GetBoard"));
    if(!vSDK_function)
    {
        qDebug() << "[vSDK_Pcb_GetBoard] Error: Failed to resolve function";
        return -1;
    }
    result = vSDK_function(Pcb, Board);
    qDebug() << "[vSDK_Pcb_GetBoard] result:" << result << "Board:" << Board;
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetBOM(Pcb _Pcb, BOM &_BOM);
int vSDK::vSDK_Pcb_GetBOM(void* Pcb, void* &BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBOM)(void* Pcb, void* &BOM);
    vSDK_Pcb_GetBOM vSDK_function= reinterpret_cast<vSDK_Pcb_GetBOM>(m_vSdkDllLib->resolve("vSDK_Pcb_GetBOM"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BOM);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetBomCheckStatus(Pcb _Pcb, bool &_bCheck);
int vSDK::vSDK_Pcb_GetBomCheckStatus(void* Pcb, bool &bCheck)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBomCheckStatus)(void* Pcb, bool &bCheck);
    vSDK_Pcb_GetBomCheckStatus vSDK_function= reinterpret_cast<vSDK_Pcb_GetBomCheckStatus>(m_vSdkDllLib->resolve("vSDK_Pcb_GetBomCheckStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, bCheck);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetBomCheckStatus(Pcb _Pcb, const bool _bCheck);
int vSDK::vSDK_Pcb_SetBomCheckStatus(void* Pcb, const bool BCheck)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetBomCheckStatus)(void* Pcb, const bool BCheck);
    vSDK_Pcb_SetBomCheckStatus vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomCheckStatus>(m_vSdkDllLib->resolve("vSDK_Pcb_SetBomCheckStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BCheck);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetBomByName(Pcb _Pcb, const char* bomFullPathName);
int vSDK::vSDK_Pcb_SetBomByName(void* Pcb, const char* BomFullPathName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetBomByName)(void* Pcb, const char* BomFullPathName);
    vSDK_Pcb_SetBomByName vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomByName>(m_vSdkDllLib->resolve("vSDK_Pcb_SetBomByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BomFullPathName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetBomByBom(Pcb _Pcb, BOM _BOM);
int vSDK::vSDK_Pcb_SetBomByBom(void* Pcb, void* BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetBomByBom)(void* Pcb, void* BOM);
    vSDK_Pcb_SetBomByBom vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomByBom>(m_vSdkDllLib->resolve("vSDK_Pcb_SetBomByBom"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BOM);
    }
    return result;
}

 //PCB添加拼板
// VSDK_EXPORT int vSDK_Pcb_AddPanel(Pcb _Pcb, Panel &_Panel);
int vSDK::vSDK_Pcb_AddPanel(void* Pcb, void* &Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_AddPanel)(void* Pcb, void* &Panel);
    vSDK_Pcb_AddPanel vSDK_function= reinterpret_cast<vSDK_Pcb_AddPanel>(m_vSdkDllLib->resolve("vSDK_Pcb_AddPanel"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Panel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_AddPcbPanel(const char* pcbName, Pcb &_Pcb, Panel &_Panel);
int vSDK::vSDK_Pcb_AddPcbPanel(const char* PcbName, void* &Pcb, void* &Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_AddPcbPanel)(const char* PcbName, void* &Pcb, void* &Panel);
    vSDK_Pcb_AddPcbPanel vSDK_function= reinterpret_cast<vSDK_Pcb_AddPcbPanel>(m_vSdkDllLib->resolve("vSDK_Pcb_AddPcbPanel"));
    if(vSDK_function)
    {
        result = vSDK_function(PcbName, Pcb, Panel);
    }
    return result;
}

 //获取PCB拼板数量
// VSDK_EXPORT int vSDK_Pcb_GetPanelListCount(Pcb _Pcb, int &_PanelCount);
int vSDK::vSDK_Pcb_GetPanelListCount(void* Pcb, int &PanelCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPanelListCount)(void* Pcb, int &PanelCount);
    vSDK_Pcb_GetPanelListCount vSDK_function= reinterpret_cast<vSDK_Pcb_GetPanelListCount>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPanelListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PanelCount);
    }
    return result;
}

 //根据序号（0~n），获取PCB中序号对应的Panel
// VSDK_EXPORT int vSDK_Pcb_GetPanelByIndex(Pcb _Pcb, int _PanelIndex, Panel &_Panel);
int vSDK::vSDK_Pcb_GetPanelByIndex(void* Pcb, int PanelIndex, void* &Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPanelByIndex)(void* Pcb, int PanelIndex, void* &Panel);
    vSDK_Pcb_GetPanelByIndex vSDK_function= reinterpret_cast<vSDK_Pcb_GetPanelByIndex>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPanelByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PanelIndex, Panel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetPcbThickness(Pcb _Pcb, const double _dThickness);
int vSDK::vSDK_Pcb_SetPcbThickness(void* Pcb, const double DThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetPcbThickness)(void* Pcb, const double DThickness);
    vSDK_Pcb_SetPcbThickness vSDK_function= reinterpret_cast<vSDK_Pcb_SetPcbThickness>(m_vSdkDllLib->resolve("vSDK_Pcb_SetPcbThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, DThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPcbThickness(Pcb _Pcb, double &_dThickness);
int vSDK::vSDK_Pcb_GetPcbThickness(void* Pcb, double &dThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbThickness)(void* Pcb, double &dThickness);
    vSDK_Pcb_GetPcbThickness vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbThickness>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPcbThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, dThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetPcbSize(Pcb _Pcb, const double _MinX, const double _MinY, const double _MaxX, const double _MaxY);
int vSDK::vSDK_Pcb_SetPcbSize(void* Pcb, const double MinX, const double MinY, const double MaxX, const double MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetPcbSize)(void* Pcb, const double MinX, const double MinY, const double MaxX, const double MaxY);
    vSDK_Pcb_SetPcbSize vSDK_function= reinterpret_cast<vSDK_Pcb_SetPcbSize>(m_vSdkDllLib->resolve("vSDK_Pcb_SetPcbSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPcbSize(Pcb _Pcb, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_Pcb_GetPcbSize(void* Pcb, double &MinX, double &MinY, double &MaxX, double &MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbSize)(void* Pcb, double &MinX, double &MinY, double &MaxX, double &MaxY);
    vSDK_Pcb_GetPcbSize vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbSize>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPcbSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_AddProperty(Pcb _Pcb, const char* ckey, const char* cvalue);
int vSDK::vSDK_Pcb_AddProperty(void* Pcb, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_AddProperty)(void* Pcb, const char* Ckey, const char* Cvalue);
    vSDK_Pcb_AddProperty vSDK_function= reinterpret_cast<vSDK_Pcb_AddProperty>(m_vSdkDllLib->resolve("vSDK_Pcb_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPropertyCount(Pcb _Pcb, int &_PropertyCount);
int vSDK::vSDK_Pcb_GetPropertyCount(void* Pcb, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPropertyCount)(void* Pcb, int &PropertyCount);
    vSDK_Pcb_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Pcb_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPropertyByIndex(Pcb _Pcb, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Pcb_GetPropertyByIndex(void* Pcb, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPropertyByIndex)(void* Pcb, int Index, char* &ckey, char* &cvalue);
    vSDK_Pcb_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Pcb_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Pcb_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Index, ckey, cvalue);
    }
    return result;
}

 //获取显示的层的层ID
// VSDK_EXPORT int vSDK_Pcb_GetLayerIDsIsShow(Pcb _Pcb, int** layerID, int* count);
int vSDK::vSDK_Pcb_GetLayerIDsIsShow(void* Pcb, int** LayerID, int* Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetLayerIDsIsShow)(void* Pcb, int** LayerID, int* Count);
    vSDK_Pcb_GetLayerIDsIsShow vSDK_function= reinterpret_cast<vSDK_Pcb_GetLayerIDsIsShow>(m_vSdkDllLib->resolve("vSDK_Pcb_GetLayerIDsIsShow"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerID, Count);
    }
    return result;
}

//-------------------------------------------------------------
//Board相关
// VSDK_EXPORT int vSDK_Board_AddProperty(Board _Board, const char* ckey, const char* cvalue);
int vSDK::vSDK_Board_AddProperty(void* Board, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddProperty)(void* Board, const char* Ckey, const char* Cvalue);
    vSDK_Board_AddProperty vSDK_function= reinterpret_cast<vSDK_Board_AddProperty>(m_vSdkDllLib->resolve("vSDK_Board_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Ckey, Cvalue);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Board_FindPropertyVal(Board _Board, const char* ckey, char* &cvalue);
// VSDK_EXPORT int vSDK_Board_GetPropertyCount(Board _Board, int &_PropertyCount);
int vSDK::vSDK_Board_GetPropertyCount(void* Board, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPropertyCount)(void* Board, int &PropertyCount);
    vSDK_Board_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Board_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPropertyByIndex(Board _Board, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Board_GetPropertyByIndex(void* Board, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPropertyByIndex)(void* Board, int Index, char* &ckey, char* &cvalue);
    vSDK_Board_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, ckey, cvalue);
    }
    return result;
}

 //Layer相关
 //Board中添加层, const char* _LayerName:层名称；返回Layer &_Layer
// VSDK_EXPORT int vSDK_Board_AddLayer(Board _Board, const char* _LayerName, Layer &_Layer);
int vSDK::vSDK_Board_AddLayer(void* Board, const char* LayerName, void* &Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddLayer)(void* Board, const char* LayerName, void* &Layer);
    vSDK_Board_AddLayer vSDK_function= reinterpret_cast<vSDK_Board_AddLayer>(m_vSdkDllLib->resolve("vSDK_Board_AddLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Layer);
    }
    return result;
}

 //获取Board中层Layer数量
// VSDK_EXPORT int vSDK_Board_GetLayerListCount(Board _Board, int &_LayerCount);
int vSDK::vSDK_Board_GetLayerListCount(void* Board, int &LayerCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerListCount)(void* Board, int &LayerCount);
    vSDK_Board_GetLayerListCount vSDK_function= reinterpret_cast<vSDK_Board_GetLayerListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetLayerListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByIndex(Board _Board, int _LayerIndex, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByIndex(void* Board, int LayerIndex, void* &Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByIndex)(void* Board, int LayerIndex, void* &Layer);
    vSDK_Board_GetLayerByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetLayerByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerIndex, Layer);
    }
    return result;
}

 //根据层ID获取层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByID(Board _Board, int _LayerID, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByID(void* Board, int LayerID, void* &Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByID)(void* Board, int LayerID, void* &Layer);
    vSDK_Board_GetLayerByID vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByID>(m_vSdkDllLib->resolve("vSDK_Board_GetLayerByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Layer);
    }
    return result;
}

 //根据层名称获取层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByName(Board _Board, const char* _LayerName, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByName(void* Board, const char* LayerName, void* &Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByName)(void* Board, const char* LayerName, void* &Layer);
    vSDK_Board_GetLayerByName vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByName>(m_vSdkDllLib->resolve("vSDK_Board_GetLayerByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Layer);
    }
    return result;
}

 //刷新层
// VSDK_EXPORT int vSDK_Board_UpdateLayerList(Pcb _Pcb);
int vSDK::vSDK_Board_UpdateLayerList(void* Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_UpdateLayerList)(void* Pcb);
    vSDK_Board_UpdateLayerList vSDK_function= reinterpret_cast<vSDK_Board_UpdateLayerList>(m_vSdkDllLib->resolve("vSDK_Board_UpdateLayerList"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb);
    }
    return result;
}

 //层修改ID或层名后需调用
// VSDK_EXPORT int vSDK_Board_RefreshLayerList(Board _Board);
int vSDK::vSDK_Board_RefreshLayerList(void* Board)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_RefreshLayerList)(void* Board);
    vSDK_Board_RefreshLayerList vSDK_function= reinterpret_cast<vSDK_Board_RefreshLayerList>(m_vSdkDllLib->resolve("vSDK_Board_RefreshLayerList"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

 //根据层名称删除层
// VSDK_EXPORT int vSDK_Board_DeleteLayer(Board _Board, const char* _LayerName);
int vSDK::vSDK_Board_DeleteLayer(void* Board, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_DeleteLayer)(void* Board, const char* LayerName);
    vSDK_Board_DeleteLayer vSDK_function= reinterpret_cast<vSDK_Board_DeleteLayer>(m_vSdkDllLib->resolve("vSDK_Board_DeleteLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName);
    }
    return result;
}

 //根据层ID加载层数据
// VSDK_EXPORT int vSDK_Board_Get_LayersDatas(Board _Board, void* &_LayersDatas);
int vSDK::vSDK_Board_Get_LayersDatas(void* Board, void* &LayersDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Get_LayersDatas)(void* Board, void* &LayersDatas);
    vSDK_Board_Get_LayersDatas vSDK_function= reinterpret_cast<vSDK_Board_Get_LayersDatas>(m_vSdkDllLib->resolve("vSDK_Board_Get_LayersDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayersDatas);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_Get_ptr_vayo_pcb(Board _Board, void* &_ptr_vayo_pcb);
int vSDK::vSDK_Board_Get_ptr_vayo_pcb(void* Board, void* &ptrvayopcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Get_ptr_vayo_pcb)(void* Board, void* &ptrvayopcb);
    vSDK_Board_Get_ptr_vayo_pcb vSDK_function= reinterpret_cast<vSDK_Board_Get_ptr_vayo_pcb>(m_vSdkDllLib->resolve("vSDK_Board_Get_ptr_vayo_pcb"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ptrvayopcb);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_ReLoadLayer(Board _Board, const int _LayerID, int mode);
int vSDK::vSDK_Board_ReLoadLayer(void* Board, const int LayerID, int Mode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_ReLoadLayer)(void* Board, const int LayerID, int Mode);
    vSDK_Board_ReLoadLayer vSDK_function= reinterpret_cast<vSDK_Board_ReLoadLayer>(m_vSdkDllLib->resolve("vSDK_Board_ReLoadLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Mode);
    }
    return result;
}

 //根据层ID清空层
// VSDK_EXPORT int vSDK_Board_ClearLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_ClearLayer(void* Board, const int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_ClearLayer)(void* Board, const int LayerID);
    vSDK_Board_ClearLayer vSDK_function= reinterpret_cast<vSDK_Board_ClearLayer>(m_vSdkDllLib->resolve("vSDK_Board_ClearLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //根据层ID保存层
// VSDK_EXPORT int vSDK_Board_SaveLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_SaveLayer(void* Board, const int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_SaveLayer)(void* Board, const int LayerID);
    vSDK_Board_SaveLayer vSDK_function= reinterpret_cast<vSDK_Board_SaveLayer>(m_vSdkDllLib->resolve("vSDK_Board_SaveLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //根据层ID释放层
// VSDK_EXPORT int vSDK_Board_FreeMemoryLayer(Board _Board, const int _LayerID, int mode);
int vSDK::vSDK_Board_FreeMemoryLayer(void* Board, const int LayerID, int Mode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_FreeMemoryLayer)(void* Board, const int LayerID, int Mode);
    vSDK_Board_FreeMemoryLayer vSDK_function= reinterpret_cast<vSDK_Board_FreeMemoryLayer>(m_vSdkDllLib->resolve("vSDK_Board_FreeMemoryLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Mode);
    }
    return result;
}

 //真实保存，不可回退保存
// VSDK_EXPORT int vSDK_Board_UnrecoverableSaveLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_UnrecoverableSaveLayer(void* Board, const int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_UnrecoverableSaveLayer)(void* Board, const int LayerID);
    vSDK_Board_UnrecoverableSaveLayer vSDK_function= reinterpret_cast<vSDK_Board_UnrecoverableSaveLayer>(m_vSdkDllLib->resolve("vSDK_Board_UnrecoverableSaveLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //更新层列表文件
// VSDK_EXPORT int vSDK_Board_UpdateLayerConfigFile(Pcb _Pcb, bool beNewProj);
int vSDK::vSDK_Board_UpdateLayerConfigFile(void* Pcb, bool BeNewProj)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_UpdateLayerConfigFile)(void* Pcb, bool BeNewProj);
    vSDK_Board_UpdateLayerConfigFile vSDK_function= reinterpret_cast<vSDK_Board_UpdateLayerConfigFile>(m_vSdkDllLib->resolve("vSDK_Board_UpdateLayerConfigFile"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BeNewProj);
    }
    return result;
}

 //层输出Gerber文件
// VSDK_EXPORT int vSDK_Layer_ExportGerber(Pcb _Pcb, int _LayerID, const char* _cExportGerberFileName, int mode);
int vSDK::vSDK_Layer_ExportGerber(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExportGerber)(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode);
    vSDK_Layer_ExportGerber vSDK_function= reinterpret_cast<vSDK_Layer_ExportGerber>(m_vSdkDllLib->resolve("vSDK_Layer_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerID, CExportGerberFileName, Mode);
    }
    return result;
}

 //const char* _cExportGerberFileName：输出的gerber文件全路径，double px, double py：膨胀系数
// VSDK_EXPORT int vSDK_Layer_ExportGerber_Expansion(Pcb _Pcb, int _LayerID, const char* _cExportGerberFileName, int mode, double px, double py);
int vSDK::vSDK_Layer_ExportGerber_Expansion(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode, double Px, double Py)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExportGerber_Expansion)(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode, double Px, double Py);
    vSDK_Layer_ExportGerber_Expansion vSDK_function= reinterpret_cast<vSDK_Layer_ExportGerber_Expansion>(m_vSdkDllLib->resolve("vSDK_Layer_ExportGerber_Expansion"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerID, CExportGerberFileName, Mode, Px, Py);
    }
    return result;
}

 //不需要外部传入层名时,参数layerNames可赋值为nullptr,如果需要传入层名,字符串数组layerNames的个数须和ID数组个数一致
// VSDK_EXPORT int vSDK_MultiLayer_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, double px, double py);
int vSDK::vSDK_MultiLayer_ExportGerber(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, double Px, double Py)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MultiLayer_ExportGerber)(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, double Px, double Py);
    vSDK_MultiLayer_ExportGerber vSDK_function= reinterpret_cast<vSDK_MultiLayer_ExportGerber>(m_vSdkDllLib->resolve("vSDK_MultiLayer_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerIDs, ILayerIDcount, LayerNames, CExportGerberFileName, Mode, Px, Py);
    }
    return result;
}

 //pxy(in):数量是iLayerID_count的两倍，对应每个层一对x,y坐标
// VSDK_EXPORT int vSDK_MultiLayers_Expansion_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, const double* pxy);
int vSDK::vSDK_MultiLayers_Expansion_ExportGerber(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, const double* Pxy)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MultiLayers_Expansion_ExportGerber)(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, const double* Pxy);
    vSDK_MultiLayers_Expansion_ExportGerber vSDK_function= reinterpret_cast<vSDK_MultiLayers_Expansion_ExportGerber>(m_vSdkDllLib->resolve("vSDK_MultiLayers_Expansion_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerIDs, ILayerIDcount, LayerNames, CExportGerberFileName, Mode, Pxy);
    }
    return result;
}

//-------------------------------------------------------------
//D码表相关
 //获取D码表总数
// VSDK_EXPORT int vSDK_Board_GetDcodeTableCount(Board _Board, int &_DcodeTableCount);
int vSDK::vSDK_Board_GetDcodeTableCount(void* Board, int &DcodeTableCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetDcodeTableCount)(void* Board, int &DcodeTableCount);
    vSDK_Board_GetDcodeTableCount vSDK_function= reinterpret_cast<vSDK_Board_GetDcodeTableCount>(m_vSdkDllLib->resolve("vSDK_Board_GetDcodeTableCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, DcodeTableCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的层DcodeTable
// VSDK_EXPORT int vSDK_Board_GetDCodeTableByIndex(Board _Board, const int _DCodeTableIndex, DcodeTable &_DcodeTable);
int vSDK::vSDK_Board_GetDCodeTableByIndex(void* Board, const int DCodeTableIndex, void* &DcodeTable)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetDCodeTableByIndex)(void* Board, const int DCodeTableIndex, void* &DcodeTable);
    vSDK_Board_GetDCodeTableByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetDCodeTableByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetDCodeTableByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, DCodeTableIndex, DcodeTable);
    }
    return result;
}

//-------------------------------------------------------------
//Net相关
 //Board中添加Net
// VSDK_EXPORT int vSDK_Board_AddNet(Board _Board, const int _NetID, const char* _NetName, Net &_Net);
int vSDK::vSDK_Board_AddNet(void* Board, const int NetID, const char* NetName, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddNet)(void* Board, const int NetID, const char* NetName, void* &Net);
    vSDK_Board_AddNet vSDK_function= reinterpret_cast<vSDK_Board_AddNet>(m_vSdkDllLib->resolve("vSDK_Board_AddNet"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, NetName, Net);
    }
    return result;
}

 //获取Board中层Net数量
// VSDK_EXPORT int vSDK_Board_GetNetListCount(Board _Board, int &_NetCount);
int vSDK::vSDK_Board_GetNetListCount(void* Board, int &NetCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetListCount)(void* Board, int &NetCount);
    vSDK_Board_GetNetListCount vSDK_function= reinterpret_cast<vSDK_Board_GetNetListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetNetListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByIndex(Board _Board, int _NetIndex, Net &_Net);
int vSDK::vSDK_Board_GetNetByIndex(void* Board, int NetIndex, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByIndex)(void* Board, int NetIndex, void* &Net);
    vSDK_Board_GetNetByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetNetByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetNetByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetIndex, Net);
    }
    return result;
}

 //根据网络ID获取网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByID(Board _Board, int _NetID, Net &_Net);
int vSDK::vSDK_Board_GetNetByID(void* Board, int NetID, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByID)(void* Board, int NetID, void* &Net);
    vSDK_Board_GetNetByID vSDK_function= reinterpret_cast<vSDK_Board_GetNetByID>(m_vSdkDllLib->resolve("vSDK_Board_GetNetByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, Net);
    }
    return result;
}

 //根据网络名称获取网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByName(Board _Board, const char* _NetName, Net &_Net);
int vSDK::vSDK_Board_GetNetByName(void* Board, const char* NetName, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByName)(void* Board, const char* NetName, void* &Net);
    vSDK_Board_GetNetByName vSDK_function= reinterpret_cast<vSDK_Board_GetNetByName>(m_vSdkDllLib->resolve("vSDK_Board_GetNetByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetName, Net);
    }
    return result;
}

 //根据网络ID检查网络是否存在并获取网络Net
// VSDK_EXPORT int vSDK_Board_NetExistByNetId(Board _Board, int _NetID, bool &IfExist, Net &_Net);
int vSDK::vSDK_Board_NetExistByNetId(void* Board, int NetID, bool &IfExist, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetExistByNetId)(void* Board, int NetID, bool &IfExist, void* &Net);
    vSDK_Board_NetExistByNetId vSDK_function= reinterpret_cast<vSDK_Board_NetExistByNetId>(m_vSdkDllLib->resolve("vSDK_Board_NetExistByNetId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, IfExist, Net);
    }
    return result;
}

 //根据网络名称检查网络是否存在并获取网络Net
// VSDK_EXPORT int vSDK_Board_NetExistByNetName(Board _Board, const char* _NetName, bool &IfExist, Net &_Net);
int vSDK::vSDK_Board_NetExistByNetName(void* Board, const char* NetName, bool &IfExist, void* &Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetExistByNetName)(void* Board, const char* NetName, bool &IfExist, void* &Net);
    vSDK_Board_NetExistByNetName vSDK_function= reinterpret_cast<vSDK_Board_NetExistByNetName>(m_vSdkDllLib->resolve("vSDK_Board_NetExistByNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetName, IfExist, Net);
    }
    return result;
}

 //根据元件ID和引脚ID获取网络ID
// VSDK_EXPORT int vSDK_Board_NetIDByPartPinID(Board _Board, const int _iPartID, const int _iPinID, int &_NetID);
int vSDK::vSDK_Board_NetIDByPartPinID(void* Board, const int IPartID, const int IPinID, int &NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetIDByPartPinID)(void* Board, const int IPartID, const int IPinID, int &NetID);
    vSDK_Board_NetIDByPartPinID vSDK_function= reinterpret_cast<vSDK_Board_NetIDByPartPinID>(m_vSdkDllLib->resolve("vSDK_Board_NetIDByPartPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, NetID);
    }
    return result;
}

//-------------------------------------------------------------
//Symbol相关
 //Board中添加Symbol
// VSDK_EXPORT int vSDK_Board_AddSymbol(Board _Board, Symbol &_Symbol);
int vSDK::vSDK_Board_AddSymbol(void* Board, void* &Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddSymbol)(void* Board, void* &Symbol);
    vSDK_Board_AddSymbol vSDK_function= reinterpret_cast<vSDK_Board_AddSymbol>(m_vSdkDllLib->resolve("vSDK_Board_AddSymbol"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Symbol);
    }
    return result;
}

 //获取Board中Symbol数量
// VSDK_EXPORT int vSDK_Board_GetSymbolListCount(Board _Board, int &_SymbolCount);
int vSDK::vSDK_Board_GetSymbolListCount(void* Board, int &SymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolListCount)(void* Board, int &SymbolCount);
    vSDK_Board_GetSymbolListCount vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetSymbolListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByIndex(Board _Board, const int _SymbolIndex, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByIndex(void* Board, const int SymbolIndex, void* &Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByIndex)(void* Board, const int SymbolIndex, void* &Symbol);
    vSDK_Board_GetSymbolByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetSymbolByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolIndex, Symbol);
    }
    return result;
}

 //根据SymbolID获取Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByID(Board _Board, const int _SymbolID, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByID(void* Board, const int SymbolID, void* &Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByID)(void* Board, const int SymbolID, void* &Symbol);
    vSDK_Board_GetSymbolByID vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByID>(m_vSdkDllLib->resolve("vSDK_Board_GetSymbolByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolID, Symbol);
    }
    return result;
}

 //根据Symbol名称获取Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByName(Board _Board, const char* _SymbolName, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByName(void* Board, const char* SymbolName, void* &Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByName)(void* Board, const char* SymbolName, void* &Symbol);
    vSDK_Board_GetSymbolByName vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByName>(m_vSdkDllLib->resolve("vSDK_Board_GetSymbolByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolName, Symbol);
    }
    return result;
}

//-------------------------------------------------------------
//PadGroup相关
 //Board中添加PadGroup
// VSDK_EXPORT int vSDK_Board_AddPadGroup(Board _Board, const int _PadGroupID, const char* _PadGroupName, PadGroup &_PadGroup);
int vSDK::vSDK_Board_AddPadGroup(void* Board, const int PadGroupID, const char* PadGroupName, void* &PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPadGroup)(void* Board, const int PadGroupID, const char* PadGroupName, void* &PadGroup);
    vSDK_Board_AddPadGroup vSDK_function= reinterpret_cast<vSDK_Board_AddPadGroup>(m_vSdkDllLib->resolve("vSDK_Board_AddPadGroup"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupID, PadGroupName, PadGroup);
    }
    return result;
}

 //获取Board中PadGroup数量
// VSDK_EXPORT int vSDK_Board_GetPadGroupListCount(Board _Board, int &_PadGroupCount);
int vSDK::vSDK_Board_GetPadGroupListCount(void* Board, int &PadGroupCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupListCount)(void* Board, int &PadGroupCount);
    vSDK_Board_GetPadGroupListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPadGroupListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的PadGroup
// VSDK_EXPORT int vSDK_Board_GetPadGroupByIndex(Board _Board, int _PadGroupIndex, PadGroup &_PadGroup);
int vSDK::vSDK_Board_GetPadGroupByIndex(void* Board, int PadGroupIndex, void* &PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupByIndex)(void* Board, int PadGroupIndex, void* &PadGroup);
    vSDK_Board_GetPadGroupByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPadGroupByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupIndex, PadGroup);
    }
    return result;
}

 //根据PadGroupID获取PadGroup
// VSDK_EXPORT int vSDK_Board_GetPadGroupByID(Board _Board, int _PadGroupID, PadGroup &_PadGroup);
int vSDK::vSDK_Board_GetPadGroupByID(void* Board, int PadGroupID, void* &PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupByID)(void* Board, int PadGroupID, void* &PadGroup);
    vSDK_Board_GetPadGroupByID vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupByID>(m_vSdkDllLib->resolve("vSDK_Board_GetPadGroupByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupID, PadGroup);
    }
    return result;
}

//-------------------------------------------------------------
//Package相关
 //Board中添加封装
// VSDK_EXPORT int vSDK_Board_AddPackage(Board _Board, Package &_Package);
int vSDK::vSDK_Board_AddPackage(void* Board, void* &Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPackage)(void* Board, void* &Package);
    vSDK_Board_AddPackage vSDK_function= reinterpret_cast<vSDK_Board_AddPackage>(m_vSdkDllLib->resolve("vSDK_Board_AddPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Package);
    }
    return result;
}

 //获取Board中封装Package数量
// VSDK_EXPORT int vSDK_Board_GetPackageListCount(Board _Board, int &_PackageCount);
int vSDK::vSDK_Board_GetPackageListCount(void* Board, int &PackageCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageListCount)(void* Board, int &PackageCount);
    vSDK_Board_GetPackageListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPackageListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPackageListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByIndex(Board _Board, int _PackageIndex, Package &_Package);
int vSDK::vSDK_Board_GetPackageByIndex(void* Board, int PackageIndex, void* &Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByIndex)(void* Board, int PackageIndex, void* &Package);
    vSDK_Board_GetPackageByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPackageByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageIndex, Package);
    }
    return result;
}

 //根据封装ID获取封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByID(Board _Board, const int _PackageId, Package &_Package);
int vSDK::vSDK_Board_GetPackageByID(void* Board, const int PackageId, void* &Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByID)(void* Board, const int PackageId, void* &Package);
    vSDK_Board_GetPackageByID vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByID>(m_vSdkDllLib->resolve("vSDK_Board_GetPackageByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageId, Package);
    }
    return result;
}

 //根据封装名称获取封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByName(Board _Board, const char* _PackageName, Package &_Package);
int vSDK::vSDK_Board_GetPackageByName(void* Board, const char* PackageName, void* &Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByName)(void* Board, const char* PackageName, void* &Package);
    vSDK_Board_GetPackageByName vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByName>(m_vSdkDllLib->resolve("vSDK_Board_GetPackageByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageName, Package);
    }
    return result;
}

 //根据封装ID获取封装的图形数据PackageShapes
// VSDK_EXPORT int vSDK_Board_Package_GetPackageShapesByID(Board _Board, const int _iPackageID, PackageShapes &_PackageShapes);
int vSDK::vSDK_Board_Package_GetPackageShapesByID(void* Board, const int IPackageID, void* &PackageShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Package_GetPackageShapesByID)(void* Board, const int IPackageID, void* &PackageShapes);
    vSDK_Board_Package_GetPackageShapesByID vSDK_function= reinterpret_cast<vSDK_Board_Package_GetPackageShapesByID>(m_vSdkDllLib->resolve("vSDK_Board_Package_GetPackageShapesByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPackageID, PackageShapes);
    }
    return result;
}

//-------------------------------------------------------------
//Part相关
 //Board中添加元件
// VSDK_EXPORT int vSDK_Board_AddPart(Board _Board, Part &_Part);
int vSDK::vSDK_Board_AddPart(void* Board, void* &Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPart)(void* Board, void* &Part);
    vSDK_Board_AddPart vSDK_function= reinterpret_cast<vSDK_Board_AddPart>(m_vSdkDllLib->resolve("vSDK_Board_AddPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Part);
    }
    return result;
}

 //获取Board中元件Part数量
// VSDK_EXPORT int vSDK_Board_GetPartListCount(Board _Board, int &_PartCount);
int vSDK::vSDK_Board_GetPartListCount(void* Board, int &PartCount)
{
    int result=0;
    qDebug() << "[vSDK_Board_GetPartListCount] Start, Board:" << Board;
    if (!m_vSdkDllLib || !m_vSdkDllLib->isLoaded()) {
        qDebug() << "[vSDK_Board_GetPartListCount] Error: DLL not loaded";
        return -1;
    }
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartListCount)(void* Board, int &PartCount);
    vSDK_Board_GetPartListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPartListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPartListCount"));
    if(!vSDK_function)
    {
        qDebug() << "[vSDK_Board_GetPartListCount] Error: Failed to resolve function";
        return -1;
    }
    result = vSDK_function(Board, PartCount);
    qDebug() << "[vSDK_Board_GetPartListCount] result:" << result << "PartCount:" << PartCount;
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Part
// VSDK_EXPORT int vSDK_Board_GetPartByIndex(Board _Board, int _PartIndex, Part &_Part);
int vSDK::vSDK_Board_GetPartByIndex(void* Board, int PartIndex, void* &Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByIndex)(void* Board, int PartIndex, void* &Part);
    vSDK_Board_GetPartByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPartByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartIndex, Part);
    }
    return result;
}

 //根据元件ID获取元件Part
// VSDK_EXPORT int vSDK_Board_GetPartByID(Board _Board, int _PartID, Part &_Part);
int vSDK::vSDK_Board_GetPartByID(void* Board, int PartID, void* &Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByID)(void* Board, int PartID, void* &Part);
    vSDK_Board_GetPartByID vSDK_function= reinterpret_cast<vSDK_Board_GetPartByID>(m_vSdkDllLib->resolve("vSDK_Board_GetPartByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartID, Part);
    }
    return result;
}

 //根据元件名称获取元件Part
// VSDK_EXPORT int vSDK_Board_GetPartByName(Board _Board, const char* _PartName, Part &_Part);
int vSDK::vSDK_Board_GetPartByName(void* Board, const char* PartName, void* &Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByName)(void* Board, const char* PartName, void* &Part);
    vSDK_Board_GetPartByName vSDK_function= reinterpret_cast<vSDK_Board_GetPartByName>(m_vSdkDllLib->resolve("vSDK_Board_GetPartByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartName, Part);
    }
    return result;
}

 //根据元件ID,引脚ID获取元件引脚坐标
// VSDK_EXPORT int vSDK_Board_PartPinPos(Board _Board, const int _iPartID, const int _iPinID, double &_dPosX, double &_dPosY);
int vSDK::vSDK_Board_PartPinPos(void* Board, const int IPartID, const int IPinID, double &dPosX, double &dPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PartPinPos)(void* Board, const int IPartID, const int IPinID, double &dPosX, double &dPosY);
    vSDK_Board_PartPinPos vSDK_function= reinterpret_cast<vSDK_Board_PartPinPos>(m_vSdkDllLib->resolve("vSDK_Board_PartPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, dPosX, dPosY);
    }
    return result;
}

 //根据元件ID,引脚ID获取封装的PIN，元件引脚坐标和角度不能直接取用
// VSDK_EXPORT int vSDK_Board_GetPartPin(Board _Board, const int _iPartID, const int _iPinID, Pin &_Pin);
int vSDK::vSDK_Board_GetPartPin(void* Board, const int IPartID, const int IPinID, void* &Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPin)(void* Board, const int IPartID, const int IPinID, void* &Pin);
    vSDK_Board_GetPartPin vSDK_function= reinterpret_cast<vSDK_Board_GetPartPin>(m_vSdkDllLib->resolve("vSDK_Board_GetPartPin"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, Pin);
    }
    return result;
}

 //根据元件ID获取元件的图形数据PackageShapes（经过元件的Offset变换过的）
// VSDK_EXPORT int vSDK_Board_Part_GetPackageShapesByID(Board _Board, const int _iPartID, PackageShapes &_PackageShapes);
int vSDK::vSDK_Board_Part_GetPackageShapesByID(void* Board, const int IPartID, void* &PackageShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Part_GetPackageShapesByID)(void* Board, const int IPartID, void* &PackageShapes);
    vSDK_Board_Part_GetPackageShapesByID vSDK_function= reinterpret_cast<vSDK_Board_Part_GetPackageShapesByID>(m_vSdkDllLib->resolve("vSDK_Board_Part_GetPackageShapesByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, PackageShapes);
    }
    return result;
}

//-------------------------------------------------------------
//Board中添加Via
// VSDK_EXPORT int vSDK_Board_AddVia(Board _Board, const int NetID, const int _PadGroupID, const char* PadName, Via &_Via);
int vSDK::vSDK_Board_AddVia(void* Board, const int NetID, const int PadGroupID, const char* PadName, void* &Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddVia)(void* Board, const int NetID, const int PadGroupID, const char* PadName, void* &Via);
    vSDK_Board_AddVia vSDK_function= reinterpret_cast<vSDK_Board_AddVia>(m_vSdkDllLib->resolve("vSDK_Board_AddVia"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, PadGroupID, PadName, Via);
    }
    return result;
}

 //获取Board中Via数量
// VSDK_EXPORT int vSDK_Board_GetViaListCount(Board _Board, int &_ViaCount);
int vSDK::vSDK_Board_GetViaListCount(void* Board, int &ViaCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaListCount)(void* Board, int &ViaCount);
    vSDK_Board_GetViaListCount vSDK_function= reinterpret_cast<vSDK_Board_GetViaListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetViaListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ViaCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Via
// VSDK_EXPORT int vSDK_Board_GetViaByIndex(Board _Board, int _ViaIndex, Via &_Via);
int vSDK::vSDK_Board_GetViaByIndex(void* Board, int ViaIndex, void* &Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaByIndex)(void* Board, int ViaIndex, void* &Via);
    vSDK_Board_GetViaByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetViaByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetViaByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ViaIndex, Via);
    }
    return result;
}

 //根据Via原始编号，获取Via
// VSDK_EXPORT int vSDK_Board_GetViaByID(Board _Board, const int _iViaID, Via &_Via);
int vSDK::vSDK_Board_GetViaByID(void* Board, const int IViaID, void* &Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaByID)(void* Board, const int IViaID, void* &Via);
    vSDK_Board_GetViaByID vSDK_function= reinterpret_cast<vSDK_Board_GetViaByID>(m_vSdkDllLib->resolve("vSDK_Board_GetViaByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IViaID, Via);
    }
    return result;
}

//-------------------------------------------------------------
 //Board中添加Mark
// VSDK_EXPORT int vSDK_Board_AddMark(Board _Board, Mark &_Mark);
int vSDK::vSDK_Board_AddMark(void* Board, void* &Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddMark)(void* Board, void* &Mark);
    vSDK_Board_AddMark vSDK_function= reinterpret_cast<vSDK_Board_AddMark>(m_vSdkDllLib->resolve("vSDK_Board_AddMark"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Mark);
    }
    return result;
}

 //获取Board中Mark数量
// VSDK_EXPORT int vSDK_Board_GetMarkListCount(Board _Board, int &_MarkCount);
int vSDK::vSDK_Board_GetMarkListCount(void* Board, int &MarkCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkListCount)(void* Board, int &MarkCount);
    vSDK_Board_GetMarkListCount vSDK_function= reinterpret_cast<vSDK_Board_GetMarkListCount>(m_vSdkDllLib->resolve("vSDK_Board_GetMarkListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByIndex(Board _Board, const int _MarkIndex, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByIndex(void* Board, const int MarkIndex, void* &Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByIndex)(void* Board, const int MarkIndex, void* &Mark);
    vSDK_Board_GetMarkByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetMarkByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkIndex, Mark);
    }
    return result;
}

 //根据MarkID获取Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByID(Board _Board, const int _MarkID, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByID(void* Board, const int MarkID, void* &Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByID)(void* Board, const int MarkID, void* &Mark);
    vSDK_Board_GetMarkByID vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByID>(m_vSdkDllLib->resolve("vSDK_Board_GetMarkByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkID, Mark);
    }
    return result;
}

 //根据Mark名称获取Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByName(Board _Board, const char* _MarkName, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByName(void* Board, const char* MarkName, void* &Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByName)(void* Board, const char* MarkName, void* &Mark);
    vSDK_Board_GetMarkByName vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByName>(m_vSdkDllLib->resolve("vSDK_Board_GetMarkByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkName, Mark);
    }
    return result;
}

 //根据MarkID删除Mark
// VSDK_EXPORT int vSDK_Board_DeleteMarkByID(Board _Board, const int _MarkID);
int vSDK::vSDK_Board_DeleteMarkByID(void* Board, const int MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_DeleteMarkByID)(void* Board, const int MarkID);
    vSDK_Board_DeleteMarkByID vSDK_function= reinterpret_cast<vSDK_Board_DeleteMarkByID>(m_vSdkDllLib->resolve("vSDK_Board_DeleteMarkByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkID);
    }
    return result;
}

 //根据序号（0~n）删除Mark，如要删除多个，循环时需从后往前删（大序号-->小序号）
// VSDK_EXPORT int vSDK_Board_DeleteMarkByIndex(Board _Board, const int _MarkIndex);
int vSDK::vSDK_Board_DeleteMarkByIndex(void* Board, const int MarkIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_DeleteMarkByIndex)(void* Board, const int MarkIndex);
    vSDK_Board_DeleteMarkByIndex vSDK_function= reinterpret_cast<vSDK_Board_DeleteMarkByIndex>(m_vSdkDllLib->resolve("vSDK_Board_DeleteMarkByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkIndex);
    }
    return result;
}

 //刷新Mark,新增完Mark或删除完Mark后调用
// VSDK_EXPORT int vSDK_Board_RefreshMarkList(Board _Board);
int vSDK::vSDK_Board_RefreshMarkList(void* Board)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_RefreshMarkList)(void* Board);
    vSDK_Board_RefreshMarkList vSDK_function= reinterpret_cast<vSDK_Board_RefreshMarkList>(m_vSdkDllLib->resolve("vSDK_Board_RefreshMarkList"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

 //创建模糊匹配指针
 //VSDK_EXPORT int vSDK_CreateRegex(void* &_regex);
 //执行判断字符串模糊匹配
 //VSDK_EXPORT int vSDK_Regex_RegexStr(void* _regex, const char* _str, const char* _expression_str, bool &_bValue);
// VSDK_EXPORT int vSDK_Regex_RegexStr(const char* _str, const char* _expression_str, bool &_bValue);
int vSDK::vSDK_Regex_RegexStr(const char* Str, const char* Expressionstr, bool &bValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Regex_RegexStr)(const char* Str, const char* Expressionstr, bool &bValue);
    vSDK_Regex_RegexStr vSDK_function= reinterpret_cast<vSDK_Regex_RegexStr>(m_vSdkDllLib->resolve("vSDK_Regex_RegexStr"));
    if(vSDK_function)
    {
        result = vSDK_function(Str, Expressionstr, bValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CurrentOriginName(void* pcb, int side, char *&_cOriginName);
int vSDK::vSDK_CurrentOriginName(void* pcb, int side, char *&_cOriginName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CurrentOriginName)(void* pcb, int side, char *&_cOriginName);
    vSDK_CurrentOriginName vSDK_function= reinterpret_cast<vSDK_CurrentOriginName>(m_vSdkDllLib->resolve("vSDK_CurrentOriginName"));
    if(vSDK_function)
    {
        result = vSDK_function(pcb, side, _cOriginName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_OriginTransformation(const double _x, const double _y, const double _angle, const bool _top, double* out_x, double* out_y, double* out_angle, bool* out_top);
int vSDK::vSDK_OriginTransformation(const double X, const double Y, const double Angle, const bool Top, double* Outx, double* Outy, double* Outangle, bool* Outtop)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_OriginTransformation)(const double X, const double Y, const double Angle, const bool Top, double* Outx, double* Outy, double* Outangle, bool* Outtop);
    vSDK_OriginTransformation vSDK_function= reinterpret_cast<vSDK_OriginTransformation>(m_vSdkDllLib->resolve("vSDK_OriginTransformation"));
    if(vSDK_function)
    {
        result = vSDK_function(X, Y, Angle, Top, Outx, Outy, Outangle, Outtop);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetPartPosOriginTransformation(void* pcb, const char* panelID, const char* cOriginsName, int objMode, int mainObjID, int SubObjID, double* outx, double* outy, double* outangle, bool* outtop);
int vSDK::vSDK_GetPartPosOriginTransformation(void* Pcb, const char* PanelID, const char* COriginsName, int ObjMode, int MainObjID, int SubObjID, double* Outx, double* Outy, double* Outangle, bool* Outtop)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPartPosOriginTransformation)(void* Pcb, const char* PanelID, const char* COriginsName, int ObjMode, int MainObjID, int SubObjID, double* Outx, double* Outy, double* Outangle, bool* Outtop);
    vSDK_GetPartPosOriginTransformation vSDK_function= reinterpret_cast<vSDK_GetPartPosOriginTransformation>(m_vSdkDllLib->resolve("vSDK_GetPartPosOriginTransformation"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PanelID, COriginsName, ObjMode, MainObjID, SubObjID, Outx, Outy, Outangle, Outtop);
    }
    return result;
}

/*
 * 描述：打开job后获取pcb数据来源类型
 * _iPcbDataSourceType ：1-cad,2-gerber,3-dxf，4-XYFile,-1-未知;
*/
int vSDK::vSDK_GetPcbDataSourceType(void* pcb, int &_iPcbDataSourceType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPcbDataSourceType)(void* Pcb, int &_iPcbDataSourceType);
    vSDK_GetPcbDataSourceType vSDK_function= reinterpret_cast<vSDK_GetPcbDataSourceType>(m_vSdkDllLib->resolve("vSDK_GetPcbDataSourceType"));
    if(vSDK_function)
    {
        result = vSDK_function(pcb, _iPcbDataSourceType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetPcbUserOriginParam(void* pcb,char** originName, double* outx, double* outy);
int vSDK::vSDK_GetPcbUserOriginParam(void* Pcb, char** OriginName, double* Outx, double* Outy)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPcbUserOriginParam)(void* Pcb, char** OriginName, double* Outx, double* Outy);
    vSDK_GetPcbUserOriginParam vSDK_function= reinterpret_cast<vSDK_GetPcbUserOriginParam>(m_vSdkDllLib->resolve("vSDK_GetPcbUserOriginParam"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, OriginName, Outx, Outy);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetPcbSelectedParts(void* pcb, void** _TF3Datas, int* count);
int vSDK::vSDK_GetPcbSelectedParts(void* Pcb, void** TF3Datas, int* Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPcbSelectedParts)(void* Pcb, void** TF3Datas, int* Count);
    vSDK_GetPcbSelectedParts vSDK_function= reinterpret_cast<vSDK_GetPcbSelectedParts>(m_vSdkDllLib->resolve("vSDK_GetPcbSelectedParts"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, TF3Datas, Count);
    }
    return result;
}

//根据网络名查询针点
int vSDK::vSDK_FindNailsByNetName(void* _Board, const char* fileName, const char* netName, TNailInfo **nailList, int *num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_FindNailsByNetName)(void* _Board, const char* fileName, const char* netName, TNailInfo **nailList, int *num);
    vSDK_FindNailsByNetName vSDK_function= reinterpret_cast<vSDK_FindNailsByNetName>(m_vSdkDllLib->resolve("vSDK_FindNailsByNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, fileName, netName, nailList, num);
    }
    return result;
}

//根据NetID查询针点
int vSDK::vSDK_FindNailsByNetID(void* _Board, const char* fileName, int netID, TNailInfo **nailList, int *num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_FindNailsByNetID)(void* _Board, const char* fileName, int netID, TNailInfo **nailList, int *num);
    vSDK_FindNailsByNetID vSDK_function= reinterpret_cast<vSDK_FindNailsByNetID>(m_vSdkDllLib->resolve("vSDK_FindNailsByNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, fileName, netID, nailList, num);
    }
    return result;
}
//根据nailNumber 查询针点
int vSDK::vSDK_FindNailsByNailNumber(void* _Board, const char* fileName, int nailNumber, TNailInfo **nailList, int *num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_FindNailsByNailNumber)(void* _Board, const char* fileName, int netID, TNailInfo **nailList, int *num);
    vSDK_FindNailsByNailNumber vSDK_function= reinterpret_cast<vSDK_FindNailsByNailNumber>(m_vSdkDllLib->resolve("vSDK_FindNailsByNailNumber"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, fileName, nailNumber, nailList, num);
    }
    return result;
}

//SMT里PD刷新
//VSDK_EXPORT int vSDK_MachinePD_PartData_Update(Board _Board, void **_MachinePD_PartData, int _iCount);
int vSDK::vSDK_MachinePD_PartData_Update(void* _Board, void **_MachinePD_PartData, int _iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MachinePD_PartData_Update)(void* _Board, void **_MachinePD_PartData, int _iCount);
    vSDK_MachinePD_PartData_Update vSDK_function= reinterpret_cast<vSDK_MachinePD_PartData_Update>(m_vSdkDllLib->resolve("vSDK_MachinePD_PartData_Update"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, _MachinePD_PartData, _iCount);
    }
    return result;
}

//package重新设了图形之后，需要刷新一下绘图数据
int vSDK::vSDK_Job_UpdatePartDraw(void* _Job, void* _Pcb, const char *pkgName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_UpdatePartDraw)(void* _Job, void* _Pcb, const char *pkgName);
    vSDK_Job_UpdatePartDraw vSDK_function= reinterpret_cast<vSDK_Job_UpdatePartDraw>(m_vSdkDllLib->resolve("vSDK_Job_UpdatePartDraw"));
    if(vSDK_function)
    {
        result = vSDK_function(_Job, _Pcb, pkgName);
    }
    return result;
}

//实物数据重新扩展
//VSDK_EXPORT int vSDK_Pcb_expandComponentData(Pcb _Pcb);
int vSDK::vSDK_Pcb_expandComponentData(void* _Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_expandComponentData)(void* _Pcb);
    vSDK_Pcb_expandComponentData vSDK_function= reinterpret_cast<vSDK_Pcb_expandComponentData>(m_vSdkDllLib->resolve("vSDK_Pcb_expandComponentData"));
    if(vSDK_function)
    {
        result = vSDK_function(_Pcb);
    }
    return result;
}

//删除层对象后层的保存和重加载
//VSDK_EXPORT int vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj(Pcb _Pcb, const char* layerName);
int vSDK::vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj(void* _Pcb, const char* layerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj)(void* _Pcb, const char* layerName);
    vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj vSDK_function= reinterpret_cast<vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj>(m_vSdkDllLib->resolve("vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj"));
    if(vSDK_function)
    {
        result = vSDK_function(_Pcb, layerName);
    }
    return result;
}

//----original file----vsdk_boms.h
//BOM相关
// VSDK_EXPORT int vSDK_BOM_GetName(BOM _BOM, char* &_cBOMName);
int vSDK::vSDK_BOM_GetName(void* BOM, char* &cBOMName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetName)(void* BOM, char* &cBOMName);
    vSDK_BOM_GetName vSDK_function= reinterpret_cast<vSDK_BOM_GetName>(m_vSdkDllLib->resolve("vSDK_BOM_GetName"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, cBOMName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_GetPath(BOM _BOM, char* &_cBOMPath);
int vSDK::vSDK_BOM_GetPath(void* BOM, char* &cBOMPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPath)(void* BOM, char* &cBOMPath);
    vSDK_BOM_GetPath vSDK_function= reinterpret_cast<vSDK_BOM_GetPath>(m_vSdkDllLib->resolve("vSDK_BOM_GetPath"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, cBOMPath);
    }
    return result;
}

 //const int _Flag(主料或替代料标记；0-主料，1-替换料)
// VSDK_EXPORT int vSDK_BOM_AddPN(BOM _BOM, const char* _PNName, const int _Flag, PN &_PN);
int vSDK::vSDK_BOM_AddPN(void* BOM, const char* PNName, const int Flag, void* &PN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_AddPN)(void* BOM, const char* PNName, const int Flag, void* &PN);
    vSDK_BOM_AddPN vSDK_function= reinterpret_cast<vSDK_BOM_AddPN>(m_vSdkDllLib->resolve("vSDK_BOM_AddPN"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, PNName, Flag, PN);
    }
    return result;
}

 //获取BOM中PN数量
// VSDK_EXPORT int vSDK_BOM_GetPNListCount(BOM _BOM, int &_PNCount);
int vSDK::vSDK_BOM_GetPNListCount(void* BOM, int &PNCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPNListCount)(void* BOM, int &PNCount);
    vSDK_BOM_GetPNListCount vSDK_function= reinterpret_cast<vSDK_BOM_GetPNListCount>(m_vSdkDllLib->resolve("vSDK_BOM_GetPNListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, PNCount);
    }
    return result;
}

 //根据序号（0~n），获取BOM中序号对应的PN
// VSDK_EXPORT int vSDK_BOM_GetPNByIndex(BOM _BOM, int _Index, PN &_PN);
int vSDK::vSDK_BOM_GetPNByIndex(void* BOM, int Index, void* &PN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPNByIndex)(void* BOM, int Index, void* &PN);
    vSDK_BOM_GetPNByIndex vSDK_function= reinterpret_cast<vSDK_BOM_GetPNByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_GetPNByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, Index, PN);
    }
    return result;
}

 //获取BOM中主PN数量
// VSDK_EXPORT int vSDK_BOM_GetMainPNListCount(BOM _BOM, int &_PNCount);
int vSDK::vSDK_BOM_GetMainPNListCount(void* BOM, int &PNCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetMainPNListCount)(void* BOM, int &PNCount);
    vSDK_BOM_GetMainPNListCount vSDK_function= reinterpret_cast<vSDK_BOM_GetMainPNListCount>(m_vSdkDllLib->resolve("vSDK_BOM_GetMainPNListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, PNCount);
    }
    return result;
}

 //根据主PN数量循环序号（0~n），获取BOM中序号对应的主PN
// VSDK_EXPORT int vSDK_BOM_GetMainPNByIndex(BOM _BOM, int _Index, PN &_PN);
int vSDK::vSDK_BOM_GetMainPNByIndex(void* BOM, int Index, void* &PN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetMainPNByIndex)(void* BOM, int Index, void* &PN);
    vSDK_BOM_GetMainPNByIndex vSDK_function= reinterpret_cast<vSDK_BOM_GetMainPNByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_GetMainPNByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, Index, PN);
    }
    return result;
}

 //获取PN的PNName
// VSDK_EXPORT int vSDK_BOM_PN_GetPNName(PN _PN, char* &_PNName);
int vSDK::vSDK_BOM_PN_GetPNName(void* PN, char* &PNName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNName)(void* PN, char* &PNName);
    vSDK_BOM_PN_GetPNName vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNName>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPNName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PNName);
    }
    return result;
}

 //获取主料，替代料标记；0-主料，1-替换料
// VSDK_EXPORT int vSDK_BOM_PN_GetPNFlag(PN _PN, int &_Flag);
int vSDK::vSDK_BOM_PN_GetPNFlag(void* PN, int &Flag)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNFlag)(void* PN, int &Flag);
    vSDK_BOM_PN_GetPNFlag vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNFlag>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPNFlag"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Flag);
    }
    return result;
}

 //获取主料
// VSDK_EXPORT int vSDK_BOM_PN_AddAltPN(PN _PN, const char* _cAltPN);
int vSDK::vSDK_BOM_PN_AddAltPN(void* PN, const char* CAltPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_AddAltPN)(void* PN, const char* CAltPN);
    vSDK_BOM_PN_AddAltPN vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddAltPN>(m_vSdkDllLib->resolve("vSDK_BOM_PN_AddAltPN"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CAltPN);
    }
    return result;
}

 //获取主料关联的替代料数量
// VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsCount(PN _PN, int &_AltPNCount);
int vSDK::vSDK_BOM_PN_GetAltPNsCount(void* PN, int &AltPNCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetAltPNsCount)(void* PN, int &AltPNCount);
    vSDK_BOM_PN_GetAltPNsCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetAltPNsCount>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetAltPNsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, AltPNCount);
    }
    return result;
}

 //根据序号（0~n），获取主料关联中序号对应的替代料
// VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsByIndex(PN _PN, const int _Index, char* &_cAltPN);
int vSDK::vSDK_BOM_PN_GetAltPNsByIndex(void* PN, const int Index, char* &cAltPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetAltPNsByIndex)(void* PN, const int Index, char* &cAltPN);
    vSDK_BOM_PN_GetAltPNsByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetAltPNsByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetAltPNsByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, cAltPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_AddPNParam(PN _PN, const char* _cKey, const char* _cValue);
int vSDK::vSDK_BOM_PN_AddPNParam(void* PN, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_AddPNParam)(void* PN, const char* CKey, const char* CValue);
    vSDK_BOM_PN_AddPNParam vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddPNParam>(m_vSdkDllLib->resolve("vSDK_BOM_PN_AddPNParam"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsCount(PN _PN, int &_ParamsCount);
int vSDK::vSDK_BOM_PN_GetPNParamsCount(void* PN, int &ParamsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNParamsCount)(void* PN, int &ParamsCount);
    vSDK_BOM_PN_GetPNParamsCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNParamsCount>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPNParamsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, ParamsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsByIndex(PN _PN, const int _Index, char* &_cKey, char* &_cValue);
int vSDK::vSDK_BOM_PN_GetPNParamsByIndex(void* PN, const int Index, char* &cKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNParamsByIndex)(void* PN, const int Index, char* &cKey, char* &cValue);
    vSDK_BOM_PN_GetPNParamsByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNParamsByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPNParamsByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, cKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_AddPartName(PN _PN, const char* _cPartName);
int vSDK::vSDK_BOM_PN_AddPartName(void* PN, const char* CPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_AddPartName)(void* PN, const char* CPartName);
    vSDK_BOM_PN_AddPartName vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddPartName>(m_vSdkDllLib->resolve("vSDK_BOM_PN_AddPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetPartNamesCount(void* PN, int &PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPartNamesCount)(void* PN, int &PartNameCount);
    vSDK_BOM_PN_GetPartNamesCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPartNamesCount>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPartNamesCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesByIndex(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetPartNamesByIndex(void* PN, const int Index, char* &cPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPartNamesByIndex)(void* PN, const int Index, char* &cPartName);
    vSDK_BOM_PN_GetPartNamesByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPartNamesByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetPartNamesByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, cPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartNameCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetCADLinkPartNameCount(void* PN, int &PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetCADLinkPartNameCount)(void* PN, int &PartNameCount);
    vSDK_BOM_PN_GetCADLinkPartNameCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetCADLinkPartNameCount>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetCADLinkPartNameCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartName(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetCADLinkPartName(void* PN, const int Index, char* &cPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetCADLinkPartName)(void* PN, const int Index, char* &cPartName);
    vSDK_BOM_PN_GetCADLinkPartName vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetCADLinkPartName>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetCADLinkPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, cPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetNoInCADPartNameCount(void* PN, int &PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetNoInCADPartNameCount)(void* PN, int &PartNameCount);
    vSDK_BOM_PN_GetNoInCADPartNameCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetNoInCADPartNameCount>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetNoInCADPartNameCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameByIndex(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetNoInCADPartNameByIndex(void* PN, const int Index, char* &cPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetNoInCADPartNameByIndex)(void* PN, const int Index, char* &cPartName);
    vSDK_BOM_PN_GetNoInCADPartNameByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetNoInCADPartNameByIndex>(m_vSdkDllLib->resolve("vSDK_BOM_PN_GetNoInCADPartNameByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, cPartName);
    }
    return result;
}

//----original file----vsdk_componentdata_unit.h
 //转stp
 //const char* fn：物料颜色配置文件
// VSDK_EXPORT int vSDK_Component_InitMaterilList(const char* _cFilename);
int vSDK::vSDK_Component_InitMaterilList(const char* CFilename)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Component_InitMaterilList)(const char* CFilename);
    vSDK_Component_InitMaterilList vSDK_function= reinterpret_cast<vSDK_Component_InitMaterilList>(m_vSdkDllLib->resolve("vSDK_Component_InitMaterilList"));
    if(vSDK_function)
    {
        result = vSDK_function(CFilename);
    }
    return result;
}

 //vayo Component转成stp文件，const char* fn: 输出stp的全路径
// VSDK_EXPORT int vSDK_Component_ComponentToFile_STP(const char* _BodyData_Str,const char* _PinData_Str,const char* str_comptype,const char* _cFilename);
int vSDK::vSDK_Component_ComponentToFile_STP(const char* BodyDataStr, const char* PinDataStr, const char* Strcomptype, const char* CFilename)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Component_ComponentToFile_STP)(const char* BodyDataStr, const char* PinDataStr, const char* Strcomptype, const char* CFilename);
    vSDK_Component_ComponentToFile_STP vSDK_function= reinterpret_cast<vSDK_Component_ComponentToFile_STP>(m_vSdkDllLib->resolve("vSDK_Component_ComponentToFile_STP"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyDataStr, PinDataStr, Strcomptype, CFilename);
    }
    return result;
}

 //构建Component结构
// VSDK_EXPORT int vSDK_Create_VayoComponent(void* &_ComponentData);
int vSDK::vSDK_Create_VayoComponent(void* &ComponentData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_VayoComponent)(void* &ComponentData);
    vSDK_Create_VayoComponent vSDK_function= reinterpret_cast<vSDK_Create_VayoComponent>(m_vSdkDllLib->resolve("vSDK_Create_VayoComponent"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData);
    }
    return result;
}

 //销毁Component结构
// VSDK_EXPORT int vSDK_Destroy_VayoComponent(void* _ComponentData);
int vSDK::vSDK_Destroy_VayoComponent(void* ComponentData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Destroy_VayoComponent)(void* ComponentData);
    vSDK_Destroy_VayoComponent vSDK_function= reinterpret_cast<vSDK_Destroy_VayoComponent>(m_vSdkDllLib->resolve("vSDK_Destroy_VayoComponent"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LoadDataFromString_Pins(void* _ComponentData, const char* _PinData_Str);
int vSDK::vSDK_LoadDataFromString_Pins(void* ComponentData, const char* PinDataStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LoadDataFromString_Pins)(void* ComponentData, const char* PinDataStr);
    vSDK_LoadDataFromString_Pins vSDK_function= reinterpret_cast<vSDK_LoadDataFromString_Pins>(m_vSdkDllLib->resolve("vSDK_LoadDataFromString_Pins"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinDataStr);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LoadDataFromString_BodyPins(void* _ComponentData, const char* _BodyData_Str, const char* _PinData_Str);
int vSDK::vSDK_LoadDataFromString_BodyPins(void* ComponentData, const char* BodyDataStr, const char* PinDataStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LoadDataFromString_BodyPins)(void* ComponentData, const char* BodyDataStr, const char* PinDataStr);
    vSDK_LoadDataFromString_BodyPins vSDK_function= reinterpret_cast<vSDK_LoadDataFromString_BodyPins>(m_vSdkDllLib->resolve("vSDK_LoadDataFromString_BodyPins"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, BodyDataStr, PinDataStr);
    }
    return result;
}

 //Body
// VSDK_EXPORT int vSDK_GetVayoComponent_BodyDatasCount(void* _ComponentData, int &_BodyPlanesCount);
int vSDK::vSDK_GetVayoComponent_BodyDatasCount(void* ComponentData, int &BodyPlanesCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_BodyDatasCount)(void* ComponentData, int &BodyPlanesCount);
    vSDK_GetVayoComponent_BodyDatasCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_BodyDatasCount>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_BodyDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, BodyPlanesCount);
    }
    return result;
}

 //根据Body序号_iIndex(0~n)获取PadSymbol的Shape
// VSDK_EXPORT int vSDK_GetVayoComponent_BodyDataByIndex(void* _ComponentData, const int _iIndex, double &_h1, double &_h2, char* &_ext_string, void* &_Shape);
int vSDK::vSDK_GetVayoComponent_BodyDataByIndex(void* ComponentData, const int IIndex, double &h1, double &h2, char* &extstring, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_BodyDataByIndex)(void* ComponentData, const int IIndex, double &h1, double &h2, char* &extstring, void* &Shape);
    vSDK_GetVayoComponent_BodyDataByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_BodyDataByIndex>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_BodyDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, h1, h2, extstring, Shape);
    }
    return result;
}

 //Pin
// VSDK_EXPORT int vSDK_GetVayoComponent_PinCount(void* _ComponentData, int &_PinCount);
int vSDK::vSDK_GetVayoComponent_PinCount(void* ComponentData, int &PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinCount)(void* ComponentData, int &PinCount);
    vSDK_GetVayoComponent_PinCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinCount>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, int &_iPinID, int &_PadSymbol_Index, double &_x, double &_y, double &_angle_deg, double &_thinkness, int &_prop1);
int vSDK::vSDK_GetVayoComponent_PinDataByIndex(void* ComponentData, const int IIndex, int &iPinID, int &PadSymbolIndex, double &x, double &y, double &angledeg, double &thinkness, int &prop1)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinDataByIndex)(void* ComponentData, const int IIndex, int &iPinID, int &PadSymbolIndex, double &x, double &y, double &angledeg, double &thinkness, int &prop1);
    vSDK_GetVayoComponent_PinDataByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinDataByIndex>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PinDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, iPinID, PadSymbolIndex, x, y, angledeg, thinkness, prop1);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PinPropByIndex(void* _ComponentData, const int _iIndex, char* &_PinName, char* &_PinNumber, int &_Used, int &_EType, int &_MType, int &_Side, int &_prop1, int &_prop2, int &_prop3, int &_prop4, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
int vSDK::vSDK_GetVayoComponent_PinPropByIndex(void* ComponentData, const int IIndex, char* &PinName, char* &PinNumber, int &Used, int &EType, int &MType, int &Side, int &prop1, int &prop2, int &prop3, int &prop4, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinPropByIndex)(void* ComponentData, const int IIndex, char* &PinName, char* &PinNumber, int &Used, int &EType, int &MType, int &Side, int &prop1, int &prop2, int &prop3, int &prop4, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring);
    vSDK_GetVayoComponent_PinPropByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinPropByIndex>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PinPropByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, PinName, PinNumber, Used, EType, MType, Side, prop1, prop2, prop3, prop4, cPINATTRIBUTE, cPINTYPE, extstring);
    }
    return result;
}

 //PadSymbol
// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolCount(void* _ComponentData, int &_PadSymbolCount);
int vSDK::vSDK_GetVayoComponent_PadSymbolCount(void* ComponentData, int &PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolCount)(void* ComponentData, int &PadSymbolCount);
    vSDK_GetVayoComponent_PadSymbolCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolCount>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PadSymbolCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PadSymbolCount);
    }
    return result;
}

 //根据PadSymbol序号_iIndex(0~n)获取PadSymbol的Shape
// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* &_Shape);
int vSDK::vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, const int IIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolShapeByIndex)(void* ComponentData, const int IIndex, void* &Shape);
    vSDK_GetVayoComponent_PadSymbolShapeByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolShapeByIndex>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PadSymbolShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolPropByIndex(void* _ComponentData, const int _iIndex, int &_LeadType, int &_Pin_Type, double &_Height, int &_EType, int &_MType, int &_Materil_ID, int &_Pin_3DType, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
int vSDK::vSDK_GetVayoComponent_PadSymbolPropByIndex(void* ComponentData, const int IIndex, int &LeadType, int &PinType, double &Height, int &EType, int &MType, int &MaterilID, int &Pin3DType, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolPropByIndex)(void* ComponentData, const int IIndex, int &LeadType, int &PinType, double &Height, int &EType, int &MType, int &MaterilID, int &Pin3DType, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring);
    vSDK_GetVayoComponent_PadSymbolPropByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolPropByIndex>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PadSymbolPropByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, LeadType, PinType, Height, EType, MType, MaterilID, Pin3DType, cPINATTRIBUTE, cPINTYPE, extstring);
    }
    return result;
}

int vSDK::vSDK_GetVayoComponent_PolarityInfo(void *_ComponentData, double &_dX, double &_dY, double &_dAngle, void *&_Shape, char *&_ext_string)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PolarityInfo)(void* ComponentData, double &_dX, double &_dY, double &_dAngle, void *&_Shape, char *&_ext_string);
    vSDK_GetVayoComponent_PolarityInfo vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PolarityInfo>(m_vSdkDllLib->resolve("vSDK_GetVayoComponent_PolarityInfo"));
    if(vSDK_function)
    {
        result = vSDK_function(_ComponentData, _dX, _dY, _dAngle, _Shape, _ext_string);
    }
    return result;
}

 //--------
 //压入实物数据
// VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolCount(void* _ComponentData, const int _PadSymbolCount);
int vSDK::vSDK_SetVayoComponent_PadSymbolCount(void* ComponentData, const int PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PadSymbolCount)(void* ComponentData, const int PadSymbolCount);
    vSDK_SetVayoComponent_PadSymbolCount vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PadSymbolCount>(m_vSdkDllLib->resolve("vSDK_SetVayoComponent_PadSymbolCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PadSymbolCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* _Shape);
int vSDK::vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, const int IIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PadSymbolShapeByIndex)(void* ComponentData, const int IIndex, void* Shape);
    vSDK_SetVayoComponent_PadSymbolShapeByIndex vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PadSymbolShapeByIndex>(m_vSdkDllLib->resolve("vSDK_SetVayoComponent_PadSymbolShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PinCount(void* _ComponentData, const int _PinCount);
int vSDK::vSDK_SetVayoComponent_PinCount(void* ComponentData, const int PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PinCount)(void* ComponentData, const int PinCount);
    vSDK_SetVayoComponent_PinCount vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PinCount>(m_vSdkDllLib->resolve("vSDK_SetVayoComponent_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, const int _iPinID, const int _PadSymbol_Index, const double _x, const double _y, const double _angle_deg, const double _thinkness, const int _prop1);
int vSDK::vSDK_SetVayoComponent_PinDataByIndex(void* ComponentData, const int IIndex, const int IPinID, const int PadSymbolIndex, const double X, const double Y, const double Angledeg, const double Thinkness, const int Prop1)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PinDataByIndex)(void* ComponentData, const int IIndex, const int IPinID, const int PadSymbolIndex, const double X, const double Y, const double Angledeg, const double Thinkness, const int Prop1);
    vSDK_SetVayoComponent_PinDataByIndex vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PinDataByIndex>(m_vSdkDllLib->resolve("vSDK_SetVayoComponent_PinDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, IPinID, PadSymbolIndex, X, Y, Angledeg, Thinkness, Prop1);
    }
    return result;
}

 //实物图形转成实物字符串数据
// VSDK_EXPORT int vSDK_TransformPinsDataToString(void* _ComponentData, char* &_PinData_Str);
int vSDK::vSDK_TransformPinsDataToString(void* ComponentData, char* &PinDataStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_TransformPinsDataToString)(void* ComponentData, char* &PinDataStr);
    vSDK_TransformPinsDataToString vSDK_function= reinterpret_cast<vSDK_TransformPinsDataToString>(m_vSdkDllLib->resolve("vSDK_TransformPinsDataToString"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinDataStr);
    }
    return result;
}

 //--------
 //两个引脚实物COMPTYPE_NAME为AXIAL，AUTOPITCH，按封装的Pitch重新生成实物
// VSDK_EXPORT int vSDK_GetComponentResetPitch_AutoPitchComponent(const char* SUB_PKG_DATA_GRAPHICS_OUTLINE, const char* SUB_PKG_DATA_GRAPHICS_PINS, double dPitch, char* &out_SUB_PKG_DATA_GRAPHICS_OUTLINE, char* &out_SUB_PKG_DATA_GRAPHICS_PINS);
int vSDK::vSDK_GetComponentResetPitch_AutoPitchComponent(const char* SUBPKGDATAGRAPHICSOUTLINE, const char* SUBPKGDATAGRAPHICSPINS, double DPitch, char* &outSUBPKGDATAGRAPHICSOUTLINE, char* &outSUBPKGDATAGRAPHICSPINS)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetComponentResetPitch_AutoPitchComponent)(const char* SUBPKGDATAGRAPHICSOUTLINE, const char* SUBPKGDATAGRAPHICSPINS, double DPitch, char* &outSUBPKGDATAGRAPHICSOUTLINE, char* &outSUBPKGDATAGRAPHICSPINS);
    vSDK_GetComponentResetPitch_AutoPitchComponent vSDK_function= reinterpret_cast<vSDK_GetComponentResetPitch_AutoPitchComponent>(m_vSdkDllLib->resolve("vSDK_GetComponentResetPitch_AutoPitchComponent"));
    if(vSDK_function)
    {
        result = vSDK_function(SUBPKGDATAGRAPHICSOUTLINE, SUBPKGDATAGRAPHICSPINS, DPitch, outSUBPKGDATAGRAPHICSOUTLINE, outSUBPKGDATAGRAPHICSPINS);
    }
    return result;
}

//----original file----vsdk_dcodetable.h
//DcodeTable
 //获取DcodeTable上对象Dcode数量
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeCount(DcodeTable _DcodeTable, int &_DcodeCount);
int vSDK::vSDK_DcodeTable_GetDcodeCount(void* DcodeTable, int &DcodeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeCount)(void* DcodeTable, int &DcodeCount);
    vSDK_DcodeTable_GetDcodeCount vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeCount>(m_vSdkDllLib->resolve("vSDK_DcodeTable_GetDcodeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeCount);
    }
    return result;
}

 //获取Dcode的基本信息根据序号
 //循环_DcodeCount，获取序号对应的Dcode形状数（Dcode有嵌套形状时，_iShapeCount > 1）
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeCount(DcodeTable _DcodeTable, const int _DcodeIndex, int &_ShapeCount);
int vSDK::vSDK_DcodeTable_GetDcodeShapeCount(void* DcodeTable, const int DcodeIndex, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeShapeCount)(void* DcodeTable, const int DcodeIndex, int &ShapeCount);
    vSDK_DcodeTable_GetDcodeShapeCount vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeShapeCount>(m_vSdkDllLib->resolve("vSDK_DcodeTable_GetDcodeShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeIndex, ShapeCount);
    }
    return result;
}

 //循环_DcodeCount和二级循环_iShapeCount，获取序号对应的Dcode的第几个图形Shape
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeByIndex(DcodeTable _DcodeTable, const int _DcodeIndex, const int _iShapeIndex, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_DcodeTable_GetDcodeShapeByIndex(void* DcodeTable, const int DcodeIndex, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeShapeByIndex)(void* DcodeTable, const int DcodeIndex, const int IShapeIndex, void* &Shape);
    vSDK_DcodeTable_GetDcodeShapeByIndex vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeShapeByIndex>(m_vSdkDllLib->resolve("vSDK_DcodeTable_GetDcodeShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeIndex, IShapeIndex, Shape);
    }
    return result;
}

 //根据圆形大小及中心点坐标，查找单独圆形Dcode，存在获取单独圆形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindRoundDcodeIDBySize)(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID);
    vSDK_DcodeTable_FindRoundDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindRoundDcodeIDBySize>(m_vSdkDllLib->resolve("vSDK_DcodeTable_FindRoundDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Size, DcodeID);
    }
    return result;
}

 //根据矩形大小及中心点坐标，查找单独矩形Dcode，存在获取单独矩形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable _DcodeTable, const double _CenterX, const double _CenterY, const double _Length, const double _Width, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindRectangleDcodeIDBySize(void* DcodeTable, const double CenterX, const double CenterY, const double Length, const double Width, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindRectangleDcodeIDBySize)(void* DcodeTable, const double CenterX, const double CenterY, const double Length, const double Width, int &DcodeID);
    vSDK_DcodeTable_FindRectangleDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindRectangleDcodeIDBySize>(m_vSdkDllLib->resolve("vSDK_DcodeTable_FindRectangleDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Length, Width, DcodeID);
    }
    return result;
}

 //根据两点线段，查找单独两点线段Dcode，存在获取单独两点线段Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindLineDcodeIDBySize(DcodeTable _DcodeTable, const double _dSX, const double _dSY, const double _dEX, const double _dEY, const double _Width, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindLineDcodeIDBySize(void* DcodeTable, const double DSX, const double DSY, const double DEX, const double DEY, const double Width, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindLineDcodeIDBySize)(void* DcodeTable, const double DSX, const double DSY, const double DEX, const double DEY, const double Width, int &DcodeID);
    vSDK_DcodeTable_FindLineDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindLineDcodeIDBySize>(m_vSdkDllLib->resolve("vSDK_DcodeTable_FindLineDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DSX, DSY, DEX, DEY, Width, DcodeID);
    }
    return result;
}

 //根据多边形结点，查找单独多边形Dcode，存在获取多边形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindPolygonDcodeIDBySize(DcodeTable _DcodeTable, ArcOrPoints* &_ArcOrPoints, const int _iCount, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindPolygonDcodeIDBySize(void* DcodeTable, void* &ArcOrPoints, const int ICount, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindPolygonDcodeIDBySize)(void* DcodeTable, void* &ArcOrPoints, const int ICount, int &DcodeID);
    vSDK_DcodeTable_FindPolygonDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindPolygonDcodeIDBySize>(m_vSdkDllLib->resolve("vSDK_DcodeTable_FindPolygonDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, ArcOrPoints, ICount, DcodeID);
    }
    return result;
}

 //Shape* _Shape为Line，Arc时，需先判断线宽的Dcode是否存在，如不存在需先创建线宽Dcode
// VSDK_EXPORT int vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize)(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID);
    vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize>(m_vSdkDllLib->resolve("vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Size, DcodeID);
    }
    return result;
}

 //在D码表DcodeTable中创建新的Dcode
// VSDK_EXPORT int vSDK_Dcode_CreateDcode(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
int vSDK::vSDK_Dcode_CreateDcode(void* DcodeTable, const char* DcodeName, const char* DcodeAliasName, void* &DCode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_CreateDcode)(void* DcodeTable, const char* DcodeName, const char* DcodeAliasName, void* &DCode);
    vSDK_Dcode_CreateDcode vSDK_function= reinterpret_cast<vSDK_Dcode_CreateDcode>(m_vSdkDllLib->resolve("vSDK_Dcode_CreateDcode"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeName, DcodeAliasName, DCode);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Dcode_AddDcodeStart(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
 //在新建的Dcode中加图形（Shape），支持加多个
// VSDK_EXPORT int vSDK_Dcode_AddDcodeShape(DcodeTable _DcodeTable, DCode _DCode, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Dcode_AddDcodeShape(void* DcodeTable, void* DCode, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_AddDcodeShape)(void* DcodeTable, void* DCode, void* Shape);
    vSDK_Dcode_AddDcodeShape vSDK_function= reinterpret_cast<vSDK_Dcode_AddDcodeShape>(m_vSdkDllLib->resolve("vSDK_Dcode_AddDcodeShape"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DCode, Shape);
    }
    return result;
}

 //新建的Dcode图形加完后，获取Dcode的DcodeID
// VSDK_EXPORT int vSDK_Dcode_AddDcodeEnd(DcodeTable _DcodeTable, DCode _DCode, int &_DcodeID);
int vSDK::vSDK_Dcode_AddDcodeEnd(void* DcodeTable, void* DCode, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_AddDcodeEnd)(void* DcodeTable, void* DCode, int &DcodeID);
    vSDK_Dcode_AddDcodeEnd vSDK_function= reinterpret_cast<vSDK_Dcode_AddDcodeEnd>(m_vSdkDllLib->resolve("vSDK_Dcode_AddDcodeEnd"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DCode, DcodeID);
    }
    return result;
}

//----original file----vsdk_dfmmath_conanalysis.h
//筛选objs所用扩展参数
// VSDK_EXPORT int vSDK_GetLayers_ByCON(Board _Board, const char* _sUnit, const char* _cCONStr, int* &_LayerIDs, int &_LayersNum);
int vSDK::vSDK_GetLayers_ByCON(void* Board, const char* SUnit, const char* CCONStr, int* &LayerIDs, int &LayersNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetLayers_ByCON)(void* Board, const char* SUnit, const char* CCONStr, int* &LayerIDs, int &LayersNum);
    vSDK_GetLayers_ByCON vSDK_function= reinterpret_cast<vSDK_GetLayers_ByCON>(m_vSdkDllLib->resolve("vSDK_GetLayers_ByCON"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SUnit, CCONStr, LayerIDs, LayersNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetPartIDs_ByCON(const char* _exefile_path, const char* _sJobPath, Board _Board, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_PartIDs, int &_PartIDsNum);
int vSDK::vSDK_GetPartIDs_ByCON(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &PartIDs, int &PartIDsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPartIDs_ByCON)(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &PartIDs, int &PartIDsNum);
    vSDK_GetPartIDs_ByCON vSDK_function= reinterpret_cast<vSDK_GetPartIDs_ByCON>(m_vSdkDllLib->resolve("vSDK_GetPartIDs_ByCON"));
    if(vSDK_function)
    {
        result = vSDK_function(Exefilepath, SJobPath, Board, SUnit, ICONID, CCONStr, COUTStr, CExtStr, PartIDs, PartIDsNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetLayerObjs_ByCON(const char* _exefile_path, const char* _sJobPath, Pcb _Pcb, Board _Board, const int _iLayerID, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_LayerObjs, int &_ObjsNum);
int vSDK::vSDK_GetLayerObjs_ByCON(const char* Exefilepath, const char* SJobPath, void* Pcb, void* Board, const int ILayerID, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &LayerObjs, int &ObjsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetLayerObjs_ByCON)(const char* Exefilepath, const char* SJobPath, void* Pcb, void* Board, const int ILayerID, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &LayerObjs, int &ObjsNum);
    vSDK_GetLayerObjs_ByCON vSDK_function= reinterpret_cast<vSDK_GetLayerObjs_ByCON>(m_vSdkDllLib->resolve("vSDK_GetLayerObjs_ByCON"));
    if(vSDK_function)
    {
        result = vSDK_function(Exefilepath, SJobPath, Pcb, Board, ILayerID, SUnit, ICONID, CCONStr, COUTStr, CExtStr, LayerObjs, ObjsNum);
    }
    return result;
}

 //_iExcluded_Group(0,1:排除)
 //_OUT_CON(1:条件1, 2:条件2, 0:限制两个条件)
 //_iPartFilter(0:Part, 1:PARTNUMBER, 2:SHAPE)
// VSDK_EXPORT int vSDK_GetPartIDs_ByOUT(const char* _exefile_path, const char* _sJobPath, Board _Board, const char* _sUnit, const char* _cOUTStr, int &_iExcluded_Group, int &_OUT_CON, int &_iPartFilter, int* &_PartIDs, int &_PartIDsNum);
int vSDK::vSDK_GetPartIDs_ByOUT(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const char* COUTStr, int &iExcludedGroup, int &OUTCON, int &iPartFilter, int* &PartIDs, int &PartIDsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPartIDs_ByOUT)(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const char* COUTStr, int &iExcludedGroup, int &OUTCON, int &iPartFilter, int* &PartIDs, int &PartIDsNum);
    vSDK_GetPartIDs_ByOUT vSDK_function= reinterpret_cast<vSDK_GetPartIDs_ByOUT>(m_vSdkDllLib->resolve("vSDK_GetPartIDs_ByOUT"));
    if(vSDK_function)
    {
        result = vSDK_function(Exefilepath, SJobPath, Board, SUnit, COUTStr, iExcludedGroup, OUTCON, iPartFilter, PartIDs, PartIDsNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Analysis_ColorValue(const char* _sUnit, const char* _cCOLStr, int &_VenderNum);
int vSDK::vSDK_Analysis_ColorValue(const char* SUnit, const char* CCOLStr, int &VenderNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Analysis_ColorValue)(const char* SUnit, const char* CCOLStr, int &VenderNum);
    vSDK_Analysis_ColorValue vSDK_function= reinterpret_cast<vSDK_Analysis_ColorValue>(m_vSdkDllLib->resolve("vSDK_Analysis_ColorValue"));
    if(vSDK_function)
    {
        result = vSDK_function(SUnit, CCOLStr, VenderNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetColor_VenderRangeCountByIndex(const int _iIndex, char* &_cVender, int &_VenderRangeNum);
int vSDK::vSDK_GetColor_VenderRangeCountByIndex(const int IIndex, char* &cVender, int &VenderRangeNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetColor_VenderRangeCountByIndex)(const int IIndex, char* &cVender, int &VenderRangeNum);
    vSDK_GetColor_VenderRangeCountByIndex vSDK_function= reinterpret_cast<vSDK_GetColor_VenderRangeCountByIndex>(m_vSdkDllLib->resolve("vSDK_GetColor_VenderRangeCountByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(IIndex, cVender, VenderRangeNum);
    }
    return result;
}

 //_iRangeValue(1:True,-1:False)，其他时，用范围值
// VSDK_EXPORT int vSDK_GetColor_VenderRangeMinMaxByIndex(const int _iIndex, const int _iVenderIndex, int &_iRangeValue, double &_RangeMin, double &_RangeMax);
int vSDK::vSDK_GetColor_VenderRangeMinMaxByIndex(const int IIndex, const int IVenderIndex, int &iRangeValue, double &RangeMin, double &RangeMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetColor_VenderRangeMinMaxByIndex)(const int IIndex, const int IVenderIndex, int &iRangeValue, double &RangeMin, double &RangeMax);
    vSDK_GetColor_VenderRangeMinMaxByIndex vSDK_function= reinterpret_cast<vSDK_GetColor_VenderRangeMinMaxByIndex>(m_vSdkDllLib->resolve("vSDK_GetColor_VenderRangeMinMaxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(IIndex, IVenderIndex, iRangeValue, RangeMin, RangeMax);
    }
    return result;
}

// VSDK_EXPORT int vSDK_DFMRule_LoadLayerObjs(Board _Board, const int _checkType, const int _iLayerID);
int vSDK::vSDK_DFMRule_LoadLayerObjs(void* Board, const int CheckType, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DFMRule_LoadLayerObjs)(void* Board, const int CheckType, const int ILayerID);
    vSDK_DFMRule_LoadLayerObjs vSDK_function= reinterpret_cast<vSDK_DFMRule_LoadLayerObjs>(m_vSdkDllLib->resolve("vSDK_DFMRule_LoadLayerObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CheckType, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_DFMRule_ClearOneLayerObjs(Board _Board, const int _iLayerID);
int vSDK::vSDK_DFMRule_ClearOneLayerObjs(void* Board, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DFMRule_ClearOneLayerObjs)(void* Board, const int ILayerID);
    vSDK_DFMRule_ClearOneLayerObjs vSDK_function= reinterpret_cast<vSDK_DFMRule_ClearOneLayerObjs>(m_vSdkDllLib->resolve("vSDK_DFMRule_ClearOneLayerObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_DFMRule_ClearLayersObjs(Board _Board);
int vSDK::vSDK_DFMRule_ClearLayersObjs(void* Board)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DFMRule_ClearLayersObjs)(void* Board);
    vSDK_DFMRule_ClearLayersObjs vSDK_function= reinterpret_cast<vSDK_DFMRule_ClearLayersObjs>(m_vSdkDllLib->resolve("vSDK_DFMRule_ClearLayersObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

//----original file----vsdk_encdecfunction.h
//----original file----vsdk_layer.h
//Layer相关
// VSDK_EXPORT int vSDK_Layer_SetLayerID(Layer _Layer, int _LayerID);
int vSDK::vSDK_Layer_SetLayerID(void* Layer, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerID)(void* Layer, int LayerID);
    vSDK_Layer_SetLayerID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerID>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerID(Layer _Layer, int &_LayerID);
int vSDK::vSDK_Layer_GetLayerID(void* Layer, int &LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerID)(void* Layer, int &LayerID);
    vSDK_Layer_GetLayerID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerName(Layer _Layer, const char* _LayerName);
int vSDK::vSDK_Layer_SetLayerName(void* Layer, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerName)(void* Layer, const char* LayerName);
    vSDK_Layer_SetLayerName vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerName>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerName(Layer _Layer, char* &_LayerName);
int vSDK::vSDK_Layer_GetLayerName(void* Layer, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerName)(void* Layer, char* &LayerName);
    vSDK_Layer_GetLayerName vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerName>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerSide(Layer _Layer, int _LayerSide);
int vSDK::vSDK_Layer_SetLayerSide(void* Layer, int LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerSide)(void* Layer, int LayerSide);
    vSDK_Layer_SetLayerSide vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerSide>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerSide(Layer _Layer, int &_LayerSide);
int vSDK::vSDK_Layer_GetLayerSide(void* Layer, int &LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerSide)(void* Layer, int &LayerSide);
    vSDK_Layer_GetLayerSide vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerSide>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerType(Layer _Layer, int _LayerType);
int vSDK::vSDK_Layer_SetLayerType(void* Layer, int LayerType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerType)(void* Layer, int LayerType);
    vSDK_Layer_SetLayerType vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerType>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerType"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerType(Layer _Layer, int &_LayerType);
int vSDK::vSDK_Layer_GetLayerType(void* Layer, int &LayerType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerType)(void* Layer, int &LayerType);
    vSDK_Layer_GetLayerType vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerType>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerType"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerThickness(Layer _Layer, double _LayerThickness);
int vSDK::vSDK_Layer_SetLayerThickness(void* Layer, double LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerThickness)(void* Layer, double LayerThickness);
    vSDK_Layer_SetLayerThickness vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerThickness>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerThickness(Layer _Layer, double &_LayerThickness);
int vSDK::vSDK_Layer_GetLayerThickness(void* Layer, double &LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerThickness)(void* Layer, double &LayerThickness);
    vSDK_Layer_GetLayerThickness vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerThickness>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetReshThickness(Layer _Layer, double _LayerThickness);
int vSDK::vSDK_Layer_SetReshThickness(void* Layer, double LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetReshThickness)(void* Layer, double LayerThickness);
    vSDK_Layer_SetReshThickness vSDK_function= reinterpret_cast<vSDK_Layer_SetReshThickness>(m_vSdkDllLib->resolve("vSDK_Layer_SetReshThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetReshThickness(Layer _Layer, double &_LayerThickness);
int vSDK::vSDK_Layer_GetReshThickness(void* Layer, double &LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetReshThickness)(void* Layer, double &LayerThickness);
    vSDK_Layer_GetReshThickness vSDK_function= reinterpret_cast<vSDK_Layer_GetReshThickness>(m_vSdkDllLib->resolve("vSDK_Layer_GetReshThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetPositive(Layer _Layer, bool _isPositive);
int vSDK::vSDK_Layer_SetPositive(void* Layer, bool IsPositive)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPositive)(void* Layer, bool IsPositive);
    vSDK_Layer_SetPositive vSDK_function= reinterpret_cast<vSDK_Layer_SetPositive>(m_vSdkDllLib->resolve("vSDK_Layer_SetPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, IsPositive);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPositive(Layer _Layer, bool &_isPositive);
int vSDK::vSDK_Layer_GetPositive(void* Layer, bool &isPositive)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPositive)(void* Layer, bool &isPositive);
    vSDK_Layer_GetPositive vSDK_function= reinterpret_cast<vSDK_Layer_GetPositive>(m_vSdkDllLib->resolve("vSDK_Layer_GetPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, isPositive);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerSort(Layer _Layer, int _iLayerSort);
int vSDK::vSDK_Layer_SetLayerSort(void* Layer, int ILayerSort)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerSort)(void* Layer, int ILayerSort);
    vSDK_Layer_SetLayerSort vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerSort>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerSort"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, ILayerSort);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerSort(Layer _Layer, int &_iLayerSort);
int vSDK::vSDK_Layer_GetLayerSort(void* Layer, int &iLayerSort)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerSort)(void* Layer, int &iLayerSort);
    vSDK_Layer_GetLayerSort vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerSort>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerSort"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, iLayerSort);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetStartName(Layer _Layer, const char* _cStartName);
int vSDK::vSDK_Layer_SetStartName(void* Layer, const char* CStartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetStartName)(void* Layer, const char* CStartName);
    vSDK_Layer_SetStartName vSDK_function= reinterpret_cast<vSDK_Layer_SetStartName>(m_vSdkDllLib->resolve("vSDK_Layer_SetStartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CStartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetStartName(Layer _Layer, char* &_cStartName);
int vSDK::vSDK_Layer_GetStartName(void* Layer, char* &cStartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetStartName)(void* Layer, char* &cStartName);
    vSDK_Layer_GetStartName vSDK_function= reinterpret_cast<vSDK_Layer_GetStartName>(m_vSdkDllLib->resolve("vSDK_Layer_GetStartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, cStartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetEndName(Layer _Layer, const char* _cEndName);
int vSDK::vSDK_Layer_SetEndName(void* Layer, const char* CEndName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetEndName)(void* Layer, const char* CEndName);
    vSDK_Layer_SetEndName vSDK_function= reinterpret_cast<vSDK_Layer_SetEndName>(m_vSdkDllLib->resolve("vSDK_Layer_SetEndName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CEndName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetEndName(Layer _Layer, char* &_cEndName);
int vSDK::vSDK_Layer_GetEndName(void* Layer, char* &cEndName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetEndName)(void* Layer, char* &cEndName);
    vSDK_Layer_GetEndName vSDK_function= reinterpret_cast<vSDK_Layer_GetEndName>(m_vSdkDllLib->resolve("vSDK_Layer_GetEndName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, cEndName);
    }
    return result;
}

int vSDK::vSDK_LayerIsGerberLayer(void* Board, const int _iLayerID, bool &_bIsGerber)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerIsGerberLayer)(void* Board, const int _iLayerID, bool &_bIsGerber);
    vSDK_LayerIsGerberLayer vSDK_function= reinterpret_cast<vSDK_LayerIsGerberLayer>(m_vSdkDllLib->resolve("vSDK_LayerIsGerberLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, _iLayerID, _bIsGerber);
    }
    return result;
}

int vSDK::vSDK_LayerIsBackDrillLayer(void* Board, int _iDrillLayerID, bool &_bIsBackDrill)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerIsBackDrillLayer)(void* Board, const int _iDrillLayerID, bool &_bIsGerber);
    vSDK_LayerIsBackDrillLayer vSDK_function= reinterpret_cast<vSDK_LayerIsBackDrillLayer>(m_vSdkDllLib->resolve("vSDK_LayerIsBackDrillLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, _iDrillLayerID, _bIsBackDrill);
    }
    return result;
}

 //获取层附加属性的数量
// VSDK_EXPORT int vSDK_Layer_GetPropertyCount(Layer _Layer, int &_PropertyCount);
int vSDK::vSDK_Layer_GetPropertyCount(void* Layer, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPropertyCount)(void* Layer, int &PropertyCount);
    vSDK_Layer_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, PropertyCount);
    }
    return result;
}

 //根据序号（0~n），获取层附加属性对应的Key和值
// VSDK_EXPORT int vSDK_Layer_GetPropertyByIndex(Layer _Layer, int _iIndex, char* &_ckey, char* &_cvalue);
int vSDK::vSDK_Layer_GetPropertyByIndex(void* Layer, int IIndex, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPropertyByIndex)(void* Layer, int IIndex, char* &ckey, char* &cvalue);
    vSDK_Layer_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, IIndex, ckey, cvalue);
    }
    return result;
}

 //给层添加附加属性Key和值
// VSDK_EXPORT int vSDK_Layer_AddProperty(Layer _Layer, const char* _ckey, const char* _cvalue);
int vSDK::vSDK_Layer_AddProperty(void* Layer, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddProperty)(void* Layer, const char* Ckey, const char* Cvalue);
    vSDK_Layer_AddProperty vSDK_function= reinterpret_cast<vSDK_Layer_AddProperty>(m_vSdkDllLib->resolve("vSDK_Layer_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPropertyByKey(Layer _Layer, const char* _Key, char* &_cValue);
int vSDK::vSDK_Layer_GetLayerPropertyByKey(void* Layer, const char* Key, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPropertyByKey)(void* Layer, const char* Key, char* &cValue);
    vSDK_Layer_GetLayerPropertyByKey vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPropertyByKey>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, Key, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPropertyExist(Board _Board, const char* _LayerName, const char* _Key, bool &_IfExist);
int vSDK::vSDK_Layer_GetLayerPropertyExist(void* Board, const char* LayerName, const char* Key, bool &IfExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPropertyExist)(void* Board, const char* LayerName, const char* Key, bool &IfExist);
    vSDK_Layer_GetLayerPropertyExist vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPropertyExist>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPropertyExist"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key, IfExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddLayerProperty(Board _Board, char* _LayerName, char* _Key, char* _Value);
int vSDK::vSDK_Layer_AddLayerProperty(void* Board, char* LayerName, char* Key, char* Value)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddLayerProperty)(void* Board, char* LayerName, char* Key, char* Value);
    vSDK_Layer_AddLayerProperty vSDK_function= reinterpret_cast<vSDK_Layer_AddLayerProperty>(m_vSdkDllLib->resolve("vSDK_Layer_AddLayerProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key, Value);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_DeleteLayerProperty(Board _Board, char* _LayerName, char* _Key);
int vSDK::vSDK_Layer_DeleteLayerProperty(void* Board, char* LayerName, char* Key)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DeleteLayerProperty)(void* Board, char* LayerName, char* Key);
    vSDK_Layer_DeleteLayerProperty vSDK_function= reinterpret_cast<vSDK_Layer_DeleteLayerProperty>(m_vSdkDllLib->resolve("vSDK_Layer_DeleteLayerProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key);
    }
    return result;
}

 //获取孔层通过那些信号层
// VSDK_EXPORT int vSDK_GetDrillLayer_ThroughSignalLayer(Board _Board, const int _Drill_LayerID, int* &_ThroughSignalLayerIDs, int &_ThroughSignalLayerIDs_Count);
int vSDK::vSDK_GetDrillLayer_ThroughSignalLayer(void* Board, const int DrillLayerID, int* &ThroughSignalLayerIDs, int &ThroughSignalLayerIDsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetDrillLayer_ThroughSignalLayer)(void* Board, const int DrillLayerID, int* &ThroughSignalLayerIDs, int &ThroughSignalLayerIDsCount);
    vSDK_GetDrillLayer_ThroughSignalLayer vSDK_function= reinterpret_cast<vSDK_GetDrillLayer_ThroughSignalLayer>(m_vSdkDllLib->resolve("vSDK_GetDrillLayer_ThroughSignalLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, DrillLayerID, ThroughSignalLayerIDs, ThroughSignalLayerIDsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerBound(Layer _Layer, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
int vSDK::vSDK_Layer_GetLayerBound(void* Layer, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerBound)(void* Layer, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist);
    vSDK_Layer_GetLayerBound vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerBound>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerBound"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, dMinX, dMinY, dMaxX, dMaxY, bBoundExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDCodeTableIndexByLayerId(Board _Board, const int _LayerID, int &_DCodeTableIndex);
int vSDK::vSDK_Layer_GetDCodeTableIndexByLayerId(void* Board, const int LayerID, int &DCodeTableIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDCodeTableIndexByLayerId)(void* Board, const int LayerID, int &DCodeTableIndex);
    vSDK_Layer_GetDCodeTableIndexByLayerId vSDK_function= reinterpret_cast<vSDK_Layer_GetDCodeTableIndexByLayerId>(m_vSdkDllLib->resolve("vSDK_Layer_GetDCodeTableIndexByLayerId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, DCodeTableIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDcodeCountByLayerId(Board _Board, const int _LayerId, int &_DcodeCount, DcodeTable &_DcodeTable);
int vSDK::vSDK_Layer_GetDcodeCountByLayerId(void* Board, const int LayerId, int &DcodeCount, void* &DcodeTable)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDcodeCountByLayerId)(void* Board, const int LayerId, int &DcodeCount, void* &DcodeTable);
    vSDK_Layer_GetDcodeCountByLayerId vSDK_function= reinterpret_cast<vSDK_Layer_GetDcodeCountByLayerId>(m_vSdkDllLib->resolve("vSDK_Layer_GetDcodeCountByLayerId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, DcodeCount, DcodeTable);
    }
    return result;
}

 //只支持圆心为(0, 0)的圆形Dcode；用于圆头线获取线头DCode
// VSDK_EXPORT int vSDK_Layer_ByCircleSize_GetDCodeID(Board _Board, const int _LayerId, double _Size, int &_DcodeID);
int vSDK::vSDK_Layer_ByCircleSize_GetDCodeID(void* Board, const int LayerId, double Size, int &DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ByCircleSize_GetDCodeID)(void* Board, const int LayerId, double Size, int &DcodeID);
    vSDK_Layer_ByCircleSize_GetDCodeID vSDK_function= reinterpret_cast<vSDK_Layer_ByCircleSize_GetDCodeID>(m_vSdkDllLib->resolve("vSDK_Layer_ByCircleSize_GetDCodeID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, Size, DcodeID);
    }
    return result;
}

 //加载层，要获取层上object，已经加载了层
// VSDK_EXPORT int vSDK_Layer_LoadLayerByLayerID(Board _Board, const int _LayerID);
int vSDK::vSDK_Layer_LoadLayerByLayerID(void* Board, const int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_LoadLayerByLayerID)(void* Board, const int LayerID);
    vSDK_Layer_LoadLayerByLayerID vSDK_function= reinterpret_cast<vSDK_Layer_LoadLayerByLayerID>(m_vSdkDllLib->resolve("vSDK_Layer_LoadLayerByLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //获取层图形的范围，前提已经加载了层
// VSDK_EXPORT int vSDK_Layer_GetLayerBoundByLayerID(Board _Board, int LayerId, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
int vSDK::vSDK_Layer_GetLayerBoundByLayerID(void* Board, int LayerId, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerBoundByLayerID)(void* Board, int LayerId, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist);
    vSDK_Layer_GetLayerBoundByLayerID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerBoundByLayerID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerBoundByLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, dMinX, dMinY, dMaxX, dMaxY, bBoundExist);
    }
    return result;
}

 //获取层上对象数量
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectCount(Board _Board, int _LayerID, int &_iObjectCount);
int vSDK::vSDK_Layer_GetLayerObjectCount(void* Board, int LayerID, int &iObjectCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectCount)(void* Board, int LayerID, int &iObjectCount);
    vSDK_Layer_GetLayerObjectCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, iObjectCount);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object的Positive（true：正片，false：负片）
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectPositive(Board _Board, int _LayerID, int _iObjectIndex, bool &_Positive);
int vSDK::vSDK_Layer_GetLayerObjectPositive(void* Board, int LayerID, int IObjectIndex, bool &Positive)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectPositive)(void* Board, int LayerID, int IObjectIndex, bool &Positive);
    vSDK_Layer_GetLayerObjectPositive vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectPositive>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Positive);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object的图形类型；1：Pad，2：Line，3：ARC，4：Polygon或嵌套Polygons, 5:两点线段，11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectType(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeType);
int vSDK::vSDK_Layer_GetLayerObjectType(void* Board, int LayerID, int IObjectIndex, int &iShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectType)(void* Board, int LayerID, int IObjectIndex, int &iShapeType);
    vSDK_Layer_GetLayerObjectType vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectType>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectType"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, iShapeType);
    }
    return result;
}

int vSDK::vSDK_Layer_GetLayerObjectArea(void* _Board, int _LayerID, int _iObjectIndex, double &_dArea)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectArea)(void* Board, int LayerID, int IObjectIndex, double &_dArea);
    vSDK_Layer_GetLayerObjectArea vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectArea>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectArea"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, _LayerID, _iObjectIndex, _dArea);
    }
    return result;
}

 //获取序号对应的Object的DCodeIndex
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDCodeIndex(Board _Board, int _LayerID, int _iObjectIndex, int &_DCodeIndex);
int vSDK::vSDK_Layer_GetLayerObjectDCodeIndex(void* Board, int LayerID, int IObjectIndex, int &DCodeIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDCodeIndex)(void* Board, int LayerID, int IObjectIndex, int &DCodeIndex);
    vSDK_Layer_GetLayerObjectDCodeIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDCodeIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectDCodeIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DCodeIndex);
    }
    return result;
}

 //获取序号对应的Object的基本参数信息
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfos(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum);
int vSDK::vSDK_Layer_GetLayerObjectInfos(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectInfos)(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum);
    vSDK_Layer_GetLayerObjectInfos vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectInfos>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectInfos"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, iObjFeatureType, Type, TypeNum, TypeStr, TypeStrNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfosEx(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum, int* codeID, char* &SymbolName_Buffer, int buffer_size, double &Symbol_size_w, double &Symbol_size_h, double &Symbol_Angle, int* Symbol_Mir, int* positive_or_negativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CW_Or_CCW, double &DX, double &DY);
int vSDK::vSDK_Layer_GetLayerObjectInfosEx(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum, int* CodeID, char* &SymbolNameBuffer, int Buffersize, double &Symbolsizew, double &Symbolsizeh, double &SymbolAngle, int* SymbolMir, int* Positiveornegativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CWOrCCW, double &DX, double &DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectInfosEx)(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum, int* CodeID, char* &SymbolNameBuffer, int Buffersize, double &Symbolsizew, double &Symbolsizeh, double &SymbolAngle, int* SymbolMir, int* Positiveornegativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CWOrCCW, double &DX, double &DY);
    vSDK_Layer_GetLayerObjectInfosEx vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectInfosEx>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectInfosEx"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, iObjFeatureType, Type, TypeNum, TypeStr, TypeStrNum, CodeID, SymbolNameBuffer, Buffersize, Symbolsizew, Symbolsizeh, SymbolAngle, SymbolMir, Positiveornegativet, x, y, xs, ys, xe, ye, xc, yc, CWOrCCW, DX, DY);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object形状数（嵌套多边形和Dcode有嵌套形状时，_iShapeCount > 1）
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeCount(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeCount);
int vSDK::vSDK_Layer_GetLayerObjectShapeCount(void* Board, int LayerID, int IObjectIndex, int &iShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectShapeCount)(void* Board, int LayerID, int IObjectIndex, int &iShapeCount);
    vSDK_Layer_GetLayerObjectShapeCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectShapeCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, iShapeCount);
    }
    return result;
}

 //循环_iObjectCount和二级循环_iShapeCount，获取序号对应的Object的第几个图形Shape
 //Shape* &_Shape使用完需vSDK_Shape_DestroyShape
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeByIndex(Board _Board, int _LayerID, int _iObjectIndex, int _iShapeIndex, int &_Mirror, double &_Angle, int &_DcodeId, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Layer_GetLayerObjectShapeByIndex(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, int &Mirror, double &Angle, int &DcodeId, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectShapeByIndex)(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, int &Mirror, double &Angle, int &DcodeId, void* &Shape);
    vSDK_Layer_GetLayerObjectShapeByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IShapeIndex, Mirror, Angle, DcodeId, Shape);
    }
    return result;
}

int vSDK::vSDK_Layer_GetLayerObjectNewShapeByIndex(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectNewShapeByIndex)(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, void* &Shape);
    vSDK_Layer_GetLayerObjectNewShapeByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectNewShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectNewShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IShapeIndex, Shape);
    }
    return result;
}

 //加Object，根据Dcode
// VSDK_EXPORT int vSDK_Layer_AddShapeByDcode(Board _Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByDcode(void* Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByDcode)(void* Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId);
    vSDK_Layer_AddShapeByDcode vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByDcode>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeByDcode"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Mirror, Angle, DcodeId, PositiveNegative, X, Y, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByLine(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByLine(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByLine)(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);
    vSDK_Layer_AddShapeByLine vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByLine>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Shape, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByArc(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByArc(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByArc)(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);
    vSDK_Layer_AddShapeByArc vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByArc>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Shape, LayerObjectId);
    }
    return result;
}

 //有嵌套多边形时，需调用Start，End
// VSDK_EXPORT int vSDK_Layer_AddShapeGroupPolygonsStart(Board _Board, int LayerId, int NetID, bool PositiveNegative, void* &_GroupPolygons, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeGroupPolygonsStart(void* Board, int LayerId, int NetID, bool PositiveNegative, void* &GroupPolygons, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeGroupPolygonsStart)(void* Board, int LayerId, int NetID, bool PositiveNegative, void* &GroupPolygons, int &LayerObjectId);
    vSDK_Layer_AddShapeGroupPolygonsStart vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeGroupPolygonsStart>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeGroupPolygonsStart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, PositiveNegative, GroupPolygons, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeGroupPolygonsEnd(Board _Board, int LayerId, void* _GroupPolygons);
int vSDK::vSDK_Layer_AddShapeGroupPolygonsEnd(void* Board, int LayerId, void* GroupPolygons)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeGroupPolygonsEnd)(void* Board, int LayerId, void* GroupPolygons);
    vSDK_Layer_AddShapeGroupPolygonsEnd vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeGroupPolygonsEnd>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeGroupPolygonsEnd"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, GroupPolygons);
    }
    return result;
}

 //如无嵌套，void* _GroupPolygons传nullptr
// VSDK_EXPORT int vSDK_Layer_AddShapeByPolygon(Board _Board, int LayerId, int NetID, void* _GroupPolygons, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByPolygon(void* Board, int LayerId, int NetID, void* GroupPolygons, void* Shape, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByPolygon)(void* Board, int LayerId, int NetID, void* GroupPolygons, void* Shape, int &LayerObjectId);
    vSDK_Layer_AddShapeByPolygon vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByPolygon>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, GroupPolygons, Shape, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByContinuousLine(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByContinuousLine(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByContinuousLine)(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);
    vSDK_Layer_AddShapeByContinuousLine vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByContinuousLine>(m_vSdkDllLib->resolve("vSDK_Layer_AddShapeByContinuousLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Shape, LayerObjectId);
    }
    return result;
}

 //加文字； iAlignment(对齐方式,9个); iMirror(镜像); iTrend(走向 即横排竖)
 //sFont(字体名称); dFontHeight(字体高度); dFontWidth(字体宽度); dFontGap(字间距);
 //iFontType(0:正常,1:粗体,2:斜体,3:下划线等标记)
// VSDK_EXPORT int vSDK_Layer_AddText(Board _Board, int layerID, char* sText, double dX, double dY, int iAlignment, double dAngle, int iMirror, int iTrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, char* sFont, double dFontHeight, double dFontWidth, double dFontGap, int iFontType, int &LayerObjectId);
int vSDK::vSDK_Layer_AddText(void* Board, int LayerID, char* SText, double DX, double DY, int IAlignment, double DAngle, int IMirror, int ITrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, char* SFont, double DFontHeight, double DFontWidth, double DFontGap, int IFontType, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddText)(void* Board, int LayerID, char* SText, double DX, double DY, int IAlignment, double DAngle, int IMirror, int ITrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, char* SFont, double DFontHeight, double DFontWidth, double DFontGap, int IFontType, int &LayerObjectId);
    vSDK_Layer_AddText vSDK_function= reinterpret_cast<vSDK_Layer_AddText>(m_vSdkDllLib->resolve("vSDK_Layer_AddText"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, SText, DX, DY, IAlignment, DAngle, IMirror, ITrend, TextWMin, TextWMax, TextHMin, TextHMax, SFont, DFontHeight, DFontWidth, DFontGap, IFontType, LayerObjectId);
    }
    return result;
}

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetObject_Text(Board _Board, const int layerid, const int objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType);
int vSDK::vSDK_Layer_GetObject_Text(void* Board, const int Layerid, const int Objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetObject_Text)(void* Board, const int Layerid, const int Objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType);
    vSDK_Layer_GetObject_Text vSDK_function= reinterpret_cast<vSDK_Layer_GetObject_Text>(m_vSdkDllLib->resolve("vSDK_Layer_GetObject_Text"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Layerid, Objid, sText, dX, dY, iAlignment, dAngle, iMirror, iTrend, TextWMin, TextWMax, TextHMin, TextHMax, sFont, dFontHeight, dFontWidth, dFontGap, iFontType);
    }
    return result;
}

 //const char* _sImageName复制图片的新名称，添加之前需Copy原始图片文件到当前的PCB目录下
 //const char* _sImageOriginalFullPath原始图片文件的全路径，作为描述信息保存
 //double dImageWidth, //图片显示宽度
 //double dImageHeight, //图片显示高度
// VSDK_EXPORT int vSDK_Layer_AddObjectImage(Board _Board, int layerID, const char* _sImageName, const char* _sImageOriginalFullPath, double dX, double dY,int iAlignment,double dAngle,int iMirror, double dImageWidth, double dImageHeight, int iImageType, int &LayerObjectId);
int vSDK::vSDK_Layer_AddObjectImage(void* Board, int LayerID, const char* SImageName, const char* SImageOriginalFullPath, double DX, double DY, int IAlignment, double DAngle, int IMirror, double DImageWidth, double DImageHeight, int IImageType, int &LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddObjectImage)(void* Board, int LayerID, const char* SImageName, const char* SImageOriginalFullPath, double DX, double DY, int IAlignment, double DAngle, int IMirror, double DImageWidth, double DImageHeight, int IImageType, int &LayerObjectId);
    vSDK_Layer_AddObjectImage vSDK_function= reinterpret_cast<vSDK_Layer_AddObjectImage>(m_vSdkDllLib->resolve("vSDK_Layer_AddObjectImage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, SImageName, SImageOriginalFullPath, DX, DY, IAlignment, DAngle, IMirror, DImageWidth, DImageHeight, IImageType, LayerObjectId);
    }
    return result;
}

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetObject_Image(Board _Board, const int layerid, const int objid, char* &_cImageName, char* &_cImageOriginalFullPath, double &dX, double &dY,int &iAlignment,double &dAngle,int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType);
int vSDK::vSDK_Layer_GetObject_Image(void* Board, const int Layerid, const int Objid, char* &cImageName, char* &cImageOriginalFullPath, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetObject_Image)(void* Board, const int Layerid, const int Objid, char* &cImageName, char* &cImageOriginalFullPath, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType);
    vSDK_Layer_GetObject_Image vSDK_function= reinterpret_cast<vSDK_Layer_GetObject_Image>(m_vSdkDllLib->resolve("vSDK_Layer_GetObject_Image"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Layerid, Objid, cImageName, cImageOriginalFullPath, dX, dY, iAlignment, dAngle, iMirror, dImageWidth, dImageHeight, iImageType);
    }
    return result;
}

 //----------------------------------------
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, const int _iValue);
int vSDK::vSDK_Layer_SetLayerObjectTypeValue(void* Board, const int LayerId, const int LayerObjectId, const int Type, const int IValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectTypeValue)(void* Board, const int LayerId, const int LayerObjectId, const int Type, const int IValue);
    vSDK_Layer_SetLayerObjectTypeValue vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectTypeValue>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectTypeValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Type, IValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, int &_iValue);
int vSDK::vSDK_Layer_GetLayerObjectTypeValue(void* Board, const int LayerId, const int LayerObjectId, const int Type, int &iValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectTypeValue)(void* Board, const int LayerId, const int LayerObjectId, const int Type, int &iValue);
    vSDK_Layer_GetLayerObjectTypeValue vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectTypeValue>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectTypeValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Type, iValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeID(Board _Board, int LayerId, const int LayerObjectId, int &_DcodeID, bool &_DcodeExist);
int vSDK::vSDK_Layer_GetLayerObjectDcodeID(void* Board, int LayerId, const int LayerObjectId, int &DcodeID, bool &DcodeExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDcodeID)(void* Board, int LayerId, const int LayerObjectId, int &DcodeID, bool &DcodeExist);
    vSDK_Layer_GetLayerObjectDcodeID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDcodeID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectDcodeID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, DcodeID, DcodeExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, const int NetID);
int vSDK::vSDK_Layer_SetLayerObjectNetID(void* Board, int LayerId, const int LayerObjectId, const int NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectNetID)(void* Board, int LayerId, const int LayerObjectId, const int NetID);
    vSDK_Layer_SetLayerObjectNetID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectNetID>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, int &NetID);
int vSDK::vSDK_Layer_GetLayerObjectNetID(void* Board, int LayerId, const int LayerObjectId, int &NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectNetID)(void* Board, int LayerId, const int LayerObjectId, int &NetID);
    vSDK_Layer_GetLayerObjectNetID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectNetID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, const int PartID);
int vSDK::vSDK_Layer_SetLayerPadPartID(void* Board, int LayerId, const int LayerObjectId, const int PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPartID)(void* Board, int LayerId, const int LayerObjectId, const int PartID);
    vSDK_Layer_SetLayerPadPartID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPartID>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, int &PartID);
int vSDK::vSDK_Layer_GetLayerPadPartID(void* Board, int LayerId, const int LayerObjectId, int &PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPartID)(void* Board, int LayerId, const int LayerObjectId, int &PartID);
    vSDK_Layer_GetLayerPadPartID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPartID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, const int PinID);
int vSDK::vSDK_Layer_SetLayerPadPinID(void* Board, int LayerId, const int LayerObjectId, const int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPinID)(void* Board, int LayerId, const int LayerObjectId, const int PinID);
    vSDK_Layer_SetLayerPadPinID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPinID>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, int &PinID);
int vSDK::vSDK_Layer_GetLayerPadPinID(void* Board, int LayerId, const int LayerObjectId, int &PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPinID)(void* Board, int LayerId, const int LayerObjectId, int &PinID);
    vSDK_Layer_GetLayerPadPinID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPinID>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PinID);
    }
    return result;
}

 //SMD 1:NO,2:YES,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, const int SMD);
int vSDK::vSDK_Layer_SetLayerPadSMD(void* Board, int LayerId, const int LayerObjectId, const int SMD)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadSMD)(void* Board, int LayerId, const int LayerObjectId, const int SMD);
    vSDK_Layer_SetLayerPadSMD vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadSMD>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadSMD"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, SMD);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, int &SMD);
int vSDK::vSDK_Layer_GetLayerPadSMD(void* Board, int LayerId, const int LayerObjectId, int &SMD)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadSMD)(void* Board, int LayerId, const int LayerObjectId, int &SMD);
    vSDK_Layer_GetLayerPadSMD vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadSMD>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadSMD"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, SMD);
    }
    return result;
}

 //PLATED 1:NO,2:YES,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, const int Plated);
int vSDK::vSDK_Layer_SetLayerPadPlated(void* Board, int LayerId, const int LayerObjectId, const int Plated)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPlated)(void* Board, int LayerId, const int LayerObjectId, const int Plated);
    vSDK_Layer_SetLayerPadPlated vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPlated>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadPlated"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Plated);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, int &Plated);
int vSDK::vSDK_Layer_GetLayerPadPlated(void* Board, int LayerId, const int LayerObjectId, int &Plated)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPlated)(void* Board, int LayerId, const int LayerObjectId, int &Plated);
    vSDK_Layer_GetLayerPadPlated vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPlated>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadPlated"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Plated);
    }
    return result;
}

 //USAGE 1:PIN,2:VIA,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, const int Usage);
int vSDK::vSDK_Layer_SetLayerPadUsage(void* Board, int LayerId, const int LayerObjectId, const int Usage)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadUsage)(void* Board, int LayerId, const int LayerObjectId, const int Usage);
    vSDK_Layer_SetLayerPadUsage vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadUsage>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadUsage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Usage);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, int &Usage);
int vSDK::vSDK_Layer_GetLayerPadUsage(void* Board, int LayerId, const int LayerObjectId, int &Usage)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadUsage)(void* Board, int LayerId, const int LayerObjectId, int &Usage);
    vSDK_Layer_GetLayerPadUsage vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadUsage>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadUsage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Usage);
    }
    return result;
}

 //Testpoint 1:NO,2:YES
// VSDK_EXPORT int vSDK_Layer_SetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, const int Testpoint);
int vSDK::vSDK_Layer_SetLayerPadTestpoint(void* Board, int LayerId, const int LayerObjectId, const int Testpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadTestpoint)(void* Board, int LayerId, const int LayerObjectId, const int Testpoint);
    vSDK_Layer_SetLayerPadTestpoint vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadTestpoint>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadTestpoint"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Testpoint);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, int &Testpoint);
int vSDK::vSDK_Layer_GetLayerPadTestpoint(void* Board, int LayerId, const int LayerObjectId, int &Testpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadTestpoint)(void* Board, int LayerId, const int LayerObjectId, int &Testpoint);
    vSDK_Layer_GetLayerPadTestpoint vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadTestpoint>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadTestpoint"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Testpoint);
    }
    return result;
}

 //Fiducial 1:NO,2:YES
// VSDK_EXPORT int vSDK_Layer_SetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, const int Fiducial);
int vSDK::vSDK_Layer_SetLayerPadFiducial(void* Board, int LayerId, const int LayerObjectId, const int Fiducial)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadFiducial)(void* Board, int LayerId, const int LayerObjectId, const int Fiducial);
    vSDK_Layer_SetLayerPadFiducial vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadFiducial>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerPadFiducial"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Fiducial);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, int &Fiducial);
int vSDK::vSDK_Layer_GetLayerPadFiducial(void* Board, int LayerId, const int LayerObjectId, int &Fiducial)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadFiducial)(void* Board, int LayerId, const int LayerObjectId, int &Fiducial);
    vSDK_Layer_GetLayerPadFiducial vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadFiducial>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerPadFiducial"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Fiducial);
    }
    return result;
}

 //----------------------------------------
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Layer_SetLayerObjectExtendedParameter(void* Board, int LayerId, const int LayerObjectId, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectExtendedParameter)(void* Board, int LayerId, const int LayerObjectId, const char* CKey, const char* CValue);
    vSDK_Layer_SetLayerObjectExtendedParameter vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectExtendedParameter>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectExtendedParameter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Layer_GetLayerObjectExtendedParameter(void* Board, int LayerId, const int LayerObjectId, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectExtendedParameter)(void* Board, int LayerId, const int LayerObjectId, const char* CKey, char* &cValue);
    vSDK_Layer_GetLayerObjectExtendedParameter vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectExtendedParameter>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectExtendedParameter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, CKey, cValue);
    }
    return result;
}

 //Object的编辑
 //非焊盘Line修改坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectLinePosition(Board _Board, int LayerID, int iObjectIndex, double StartX,double StartY,double EndX,double EndY);
int vSDK::vSDK_Layer_SetLayerObjectLinePosition(void* Board, int LayerID, int IObjectIndex, double StartX, double StartY, double EndX, double EndY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectLinePosition)(void* Board, int LayerID, int IObjectIndex, double StartX, double StartY, double EndX, double EndY);
    vSDK_Layer_SetLayerObjectLinePosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectLinePosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectLinePosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, StartX, StartY, EndX, EndY);
    }
    return result;
}

 //非焊盘Line修改线宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectLineWidth(Board _Board, int LayerID, int iObjectIndex, double LineWidth);
int vSDK::vSDK_Layer_SetLayerObjectLineWidth(void* Board, int LayerID, int IObjectIndex, double LineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectLineWidth)(void* Board, int LayerID, int IObjectIndex, double LineWidth);
    vSDK_Layer_SetLayerObjectLineWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectLineWidth>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectLineWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, LineWidth);
    }
    return result;
}

 //非焊盘ARC修改坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcPosition(Board _Board, int LayerID, int iObjectIndex, double CenterX,double CenterY,double Radius,double StartAngle,double AngleRotate);
int vSDK::vSDK_Layer_SetLayerObjectArcPosition(void* Board, int LayerID, int IObjectIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectArcPosition)(void* Board, int LayerID, int IObjectIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate);
    vSDK_Layer_SetLayerObjectArcPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectArcPosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectArcPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, CenterX, CenterY, Radius, StartAngle, AngleRotate);
    }
    return result;
}

 //非焊盘ARC修改宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcWidth(Board _Board, int LayerID, int iObjectIndex, double Width);
int vSDK::vSDK_Layer_SetLayerObjectArcWidth(void* Board, int LayerID, int IObjectIndex, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectArcWidth)(void* Board, int LayerID, int IObjectIndex, double Width);
    vSDK_Layer_SetLayerObjectArcWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectArcWidth>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectArcWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Width);
    }
    return result;
}

 //非焊盘Polygon修改图形
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPolygon(Board _Board, int LayerID, int iObjectIndex, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Layer_SetLayerObjectPolygon(void* Board, int LayerID, int IObjectIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPolygon)(void* Board, int LayerID, int IObjectIndex, void* Shape);
    vSDK_Layer_SetLayerObjectPolygon vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPolygon>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Shape);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodes(Board _Board, int LayerId, int iObjectIndex, int &_Num);//根据层对象Id获取对象Dcode List
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeShapeCount(Board _Board, int LayerId, int iObjectIndex, int &_iShapeCount);
int vSDK::vSDK_Layer_GetLayerObjectDcodeShapeCount(void* Board, int LayerId, int IObjectIndex, int &iShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDcodeShapeCount)(void* Board, int LayerId, int IObjectIndex, int &iShapeCount);
    vSDK_Layer_GetLayerObjectDcodeShapeCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDcodeShapeCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectDcodeShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, IObjectIndex, iShapeCount);
    }
    return result;
}

 //修改组合图形坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPosition(Board _Board, int LayerID, int iObjectIndex, double _X, double _Y);
int vSDK::vSDK_Layer_SetLayerObjectPadPosition(void* Board, int LayerID, int IObjectIndex, double X, double Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadPosition)(void* Board, int LayerID, int IObjectIndex, double X, double Y);
    vSDK_Layer_SetLayerObjectPadPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadPosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, X, Y);
    }
    return result;
}

 //Dcode list只有一个的时候可用，否则返回0失败，修改单个坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadCircleRadius(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Radius);
int vSDK::vSDK_Layer_SetLayerObjectPadCircleRadius(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Radius)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadCircleRadius)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Radius);
    vSDK_Layer_SetLayerObjectPadCircleRadius vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadCircleRadius>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadCircleRadius"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Radius);
    }
    return result;
}

 //修改矩形焊盘的长宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadRectangle(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Length,double Width);
int vSDK::vSDK_Layer_SetLayerObjectPadRectangle(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Length, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadRectangle)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Length, double Width);
    vSDK_Layer_SetLayerObjectPadRectangle vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadRectangle>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Length, Width);
    }
    return result;
}

 //修改Line焊盘的起点和终点
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadLinePosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double StartX,double StartY,double EndX,double EndY);
int vSDK::vSDK_Layer_SetLayerObjectPadLinePosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double EndX, double EndY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadLinePosition)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double EndX, double EndY);
    vSDK_Layer_SetLayerObjectPadLinePosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadLinePosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadLinePosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, StartX, StartY, EndX, EndY);
    }
    return result;
}

 //修改Line焊盘的长宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadLineWidth(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Width);
int vSDK::vSDK_Layer_SetLayerObjectPadLineWidth(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadLineWidth)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width);
    vSDK_Layer_SetLayerObjectPadLineWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadLineWidth>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadLineWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Width);
    }
    return result;
}

 //焊盘类型弧修改
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcPosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double CenterX,double CenterY,double Radius,double StartAngle,double AngleRotate);
int vSDK::vSDK_Layer_SetLayerObjectPadArcPosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadArcPosition)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate);
    vSDK_Layer_SetLayerObjectPadArcPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcPosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, CenterX, CenterY, Radius, StartAngle, AngleRotate);
    }
    return result;
}

 //焊盘类型三点弧修改
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcThreeDropPosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double StartX,double StartY,double ArcPointX,double ArcPointY,double EndX,double EndY);
int vSDK::vSDK_Layer_SetLayerObjectPadArcThreeDropPosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadArcThreeDropPosition)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY);
    vSDK_Layer_SetLayerObjectPadArcThreeDropPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcThreeDropPosition>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcThreeDropPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, StartX, StartY, ArcPointX, ArcPointY, EndX, EndY);
    }
    return result;
}

 //焊盘类型弧宽修改
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcWidth(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Width);
int vSDK::vSDK_Layer_SetLayerObjectPadArcWidth(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadArcWidth)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width);
    vSDK_Layer_SetLayerObjectPadArcWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcWidth>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Width);
    }
    return result;
}

 //焊盘类型多边形修改
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPolygon(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Layer_SetLayerObjectPadPolygon(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadPolygon)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, void* Shape);
    vSDK_Layer_SetLayerObjectPadPolygon vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadPolygon>(m_vSdkDllLib->resolve("vSDK_Layer_SetLayerObjectPadPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Shape);
    }
    return result;
}

 //删除,镜像旋转移动
// VSDK_EXPORT int vSDK_Layer_Create_DeleteOrOffsetData(void* &_VYPCB_LayerObjs);
int vSDK::vSDK_Layer_Create_DeleteOrOffsetData(void* &VYPCBLayerObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_Create_DeleteOrOffsetData)(void* &VYPCBLayerObjs);
    vSDK_Layer_Create_DeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_Create_DeleteOrOffsetData>(m_vSdkDllLib->resolve("vSDK_Layer_Create_DeleteOrOffsetData"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_Destroy_DeleteOrOffsetData(void* _VYPCB_LayerObjs);
int vSDK::vSDK_Layer_Destroy_DeleteOrOffsetData(void* VYPCBLayerObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_Destroy_DeleteOrOffsetData)(void* VYPCBLayerObjs);
    vSDK_Layer_Destroy_DeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_Destroy_DeleteOrOffsetData>(m_vSdkDllLib->resolve("vSDK_Layer_Destroy_DeleteOrOffsetData"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetDeleteOrOffsetData(void* _VYPCB_LayerObjs, const int _iLayerID, int* _objids, const int _obj_num);
int vSDK::vSDK_Layer_SetDeleteOrOffsetData(void* VYPCBLayerObjs, const int ILayerID, int* Objids, const int Objnum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetDeleteOrOffsetData)(void* VYPCBLayerObjs, const int ILayerID, int* Objids, const int Objnum);
    vSDK_Layer_SetDeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_SetDeleteOrOffsetData>(m_vSdkDllLib->resolve("vSDK_Layer_SetDeleteOrOffsetData"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs, ILayerID, Objids, Objnum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDeleteOrOffsetData_Count(void* _VYPCB_LayerObjs, int &_LayerObjs_num);
int vSDK::vSDK_Layer_GetDeleteOrOffsetData_Count(void* VYPCBLayerObjs, int &LayerObjsnum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDeleteOrOffsetData_Count)(void* VYPCBLayerObjs, int &LayerObjsnum);
    vSDK_Layer_GetDeleteOrOffsetData_Count vSDK_function= reinterpret_cast<vSDK_Layer_GetDeleteOrOffsetData_Count>(m_vSdkDllLib->resolve("vSDK_Layer_GetDeleteOrOffsetData_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs, LayerObjsnum);
    }
    return result;
}

 //_iModeType:1(删除),2(镜像旋转移动)
 //_SelectLayersobjs,来自于vSDK_Layer_Create_DeleteOrOffsetData,vSDK_Layer_SetDeleteOrOffsetData
 //double ox, double oy:镜像旋转移动相对坐标
 //mirrorX:1(相对X轴镜像，上下镜像)mirrorY:1(相对Y轴镜像，左右镜像)
 //rotateAngle:旋转角度
 //double offsetX, double offsetY:移动坐标
// VSDK_EXPORT int vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(Board* _Board, const int _iModeType, void* _SelectLayersobjs, int _iSelectLayersobjsNum, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(void* Board, const int IModeType, void* SelectLayersobjs, int ISelectLayersobjsNum, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer)(void* Board, const int IModeType, void* SelectLayersobjs, int ISelectLayersobjsNum, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer vSDK_function= reinterpret_cast<vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer>(m_vSdkDllLib->resolve("vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IModeType, SelectLayersobjs, ISelectLayersobjsNum, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //整层偏移
// VSDK_EXPORT int vSDK_Layer_OffsetLayer(Board* _Board, const int _LayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_OffsetLayer(void* Board, const int LayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_OffsetLayer)(void* Board, const int LayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_OffsetLayer vSDK_function= reinterpret_cast<vSDK_Layer_OffsetLayer>(m_vSdkDllLib->resolve("vSDK_Layer_OffsetLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //--------------------------------------------------------------
 //创建多边形选择范围，用层上指定的object作为选择范围的存储仓库
// VSDK_EXPORT int vSDK_Layer_CreatePolygonSelObjs(void* &_PolygonSelObjs);
int vSDK::vSDK_Layer_CreatePolygonSelObjs(void* &PolygonSelObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreatePolygonSelObjs)(void* &PolygonSelObjs);
    vSDK_Layer_CreatePolygonSelObjs vSDK_function= reinterpret_cast<vSDK_Layer_CreatePolygonSelObjs>(m_vSdkDllLib->resolve("vSDK_Layer_CreatePolygonSelObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_DestroyPolygonSelObjs(void* _PolygonSelObjs);
int vSDK::vSDK_Layer_DestroyPolygonSelObjs(void* PolygonSelObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DestroyPolygonSelObjs)(void* PolygonSelObjs);
    vSDK_Layer_DestroyPolygonSelObjs vSDK_function= reinterpret_cast<vSDK_Layer_DestroyPolygonSelObjs>(m_vSdkDllLib->resolve("vSDK_Layer_DestroyPolygonSelObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs);
    }
    return result;
}

 //向选择范围存储仓库中加入指定的object
// VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_ObjData(void* _PolygonSelObjs, int _iLayerID, int _iObjID);
int vSDK::vSDK_Layer_SetPolygonSelObjs_ObjData(void* PolygonSelObjs, int ILayerID, int IObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPolygonSelObjs_ObjData)(void* PolygonSelObjs, int ILayerID, int IObjID);
    vSDK_Layer_SetPolygonSelObjs_ObjData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_ObjData>(m_vSdkDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_ObjData"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, ILayerID, IObjID);
    }
    return result;
}

 //向选择范围存储仓库中加入圆
// VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_RoundData(void* _PolygonSelObjs, double _dX, double _dY, double _dDia);
int vSDK::vSDK_Layer_SetPolygonSelObjs_RoundData(void* PolygonSelObjs, double DX, double DY, double DDia)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPolygonSelObjs_RoundData)(void* PolygonSelObjs, double DX, double DY, double DDia);
    vSDK_Layer_SetPolygonSelObjs_RoundData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_RoundData>(m_vSdkDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_RoundData"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, DX, DY, DDia);
    }
    return result;
}

 //向选择范围存储仓库中加入多边形
// VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_PolygonData(void* _PolygonSelObjs, void* _Points, int _iCount);
int vSDK::vSDK_Layer_SetPolygonSelObjs_PolygonData(void* PolygonSelObjs, void* Points, int ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPolygonSelObjs_PolygonData)(void* PolygonSelObjs, void* Points, int ICount);
    vSDK_Layer_SetPolygonSelObjs_PolygonData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_PolygonData>(m_vSdkDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_PolygonData"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, Points, ICount);
    }
    return result;
}

 //选择范围存储仓库中数据数量
// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsCount(void* _PolygonSelObjs, int &_Count);
int vSDK::vSDK_Layer_GetPolygonSelObjsCount(void* PolygonSelObjs, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjsCount)(void* PolygonSelObjs, int &Count);
    vSDK_Layer_GetPolygonSelObjsCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjsCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetPolygonSelObjsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, Count);
    }
    return result;
}

 //根据序号获取对应的数据类型，1：Object；2：Round；3：Polygon
// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iType);
int vSDK::vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* PolygonSelObjs, const int IIndex, int &iType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjsTypeByIndex)(void* PolygonSelObjs, const int IIndex, int &iType);
    vSDK_Layer_GetPolygonSelObjsTypeByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjsTypeByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetPolygonSelObjsTypeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, iType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
int vSDK::vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* PolygonSelObjs, const int IIndex, int &iLayerID, int &iObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex)(void* PolygonSelObjs, const int IIndex, int &iLayerID, int &iObjID);
    vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, iLayerID, iObjID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* _PolygonSelObjs, const int _iIndex, double &_dX, double &_dY, double &_dDia);
int vSDK::vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* PolygonSelObjs, const int IIndex, double &dX, double &dY, double &dDia)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex)(void* PolygonSelObjs, const int IIndex, double &dX, double &dY, double &dDia);
    vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, dX, dY, dDia);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* _PolygonSelObjs, const int _iIndex, void* &_Points, int &_iCount);
int vSDK::vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* PolygonSelObjs, const int IIndex, void* &Points, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex)(void* PolygonSelObjs, const int IIndex, void* &Points, int &iCount);
    vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, Points, iCount);
    }
    return result;
}

 //创建选中层上的Object数据的存储仓库
// VSDK_EXPORT int vSDK_Layer_CreateSelectObjs(void* &_SelectObjs);
int vSDK::vSDK_Layer_CreateSelectObjs(void* &SelectObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreateSelectObjs)(void* &SelectObjs);
    vSDK_Layer_CreateSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_CreateSelectObjs>(m_vSdkDllLib->resolve("vSDK_Layer_CreateSelectObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_DestroySelectObjs(void* _SelectObjs);
int vSDK::vSDK_Layer_DestroySelectObjs(void* SelectObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DestroySelectObjs)(void* SelectObjs);
    vSDK_Layer_DestroySelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_DestroySelectObjs>(m_vSdkDllLib->resolve("vSDK_Layer_DestroySelectObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetSelectObjs(void* _SelectObjs, int _iLayerID, int _iObjID);
int vSDK::vSDK_Layer_SetSelectObjs(void* SelectObjs, int ILayerID, int IObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetSelectObjs)(void* SelectObjs, int ILayerID, int IObjID);
    vSDK_Layer_SetSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_SetSelectObjs>(m_vSdkDllLib->resolve("vSDK_Layer_SetSelectObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, ILayerID, IObjID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetSelectObjsCount(void* _SelectObjs, int &_Count);
int vSDK::vSDK_Layer_GetSelectObjsCount(void* SelectObjs, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetSelectObjsCount)(void* SelectObjs, int &Count);
    vSDK_Layer_GetSelectObjsCount vSDK_function= reinterpret_cast<vSDK_Layer_GetSelectObjsCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetSelectObjsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetSelectObjByIndex(void* _SelectObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
int vSDK::vSDK_Layer_GetSelectObjByIndex(void* SelectObjs, const int IIndex, int &iLayerID, int &iObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetSelectObjByIndex)(void* SelectObjs, const int IIndex, int &iLayerID, int &iObjID);
    vSDK_Layer_GetSelectObjByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetSelectObjByIndex>(m_vSdkDllLib->resolve("vSDK_Layer_GetSelectObjByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, IIndex, iLayerID, iObjID);
    }
    return result;
}

 //层上选择Object
 //void* _SelLayerIDs;层ID的整数数组的首个单元地址
 //int _SelLayerIDCount,//可以选择的层
 //int selectType,//1 PAD，2 非PAD，3All，0 可以直接返回不选。
 //int type, //0点选择，1框内选择，2框粘连选择
 //double x, double y, //点选位置, 框选（矩形框起点）
 //double rect_MaxX, double rect_MaxY, // 框选（矩形框终点 rect_MaxX>=x rect_MaxY>=y）
 //void* _SelectObjs, int &_SelectObjsCount, //返回被选中的个数，函数返回选中物体的数组指针
 //double &selRecCx, double &selRecCy, //选中范围 的中心
 //double &selRecW, double &selRecH); //选中范围 的宽，高
// VSDK_EXPORT int vSDK_Layer_PointOrRect_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, int type, double x, double y, double rect_MaxX, double rect_MaxY, void* _SelectObjs, int &_SelectObjsCount, double &selRecCx, double &selRecCy, double &selRecW, double &selRecH);
int vSDK::vSDK_Layer_PointOrRect_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int Type, double X, double Y, double RectMaxX, double RectMaxY, void* SelectObjs, int &SelectObjsCount, double &selRecCx, double &selRecCy, double &selRecW, double &selRecH)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PointOrRect_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int Type, double X, double Y, double RectMaxX, double RectMaxY, void* SelectObjs, int &SelectObjsCount, double &selRecCx, double &selRecCy, double &selRecW, double &selRecH);
    vSDK_Layer_PointOrRect_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_PointOrRect_SelectInLayers>(m_vSdkDllLib->resolve("vSDK_Layer_PointOrRect_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, Type, X, Y, RectMaxX, RectMaxY, SelectObjs, SelectObjsCount, selRecCx, selRecCy, selRecW, selRecH);
    }
    return result;
}

 //基本运用，选中Profile层内的object
 //int selectType, //3: All; 其他：Pad
// VSDK_EXPORT int vSDK_Layer_LayerRange_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, const int _LayerID, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_LayerRange_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, const int LayerID, void* SelectObjs, int &SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_LayerRange_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, const int LayerID, void* SelectObjs, int &SelectObjsCount);
    vSDK_Layer_LayerRange_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_LayerRange_SelectInLayers>(m_vSdkDllLib->resolve("vSDK_Layer_LayerRange_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, LayerID, SelectObjs, SelectObjsCount);
    }
    return result;
}

 //根据范围在指定的层上筛选
// VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_PolygonSelObjs_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PolygonSelObjs_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount);
    vSDK_Layer_PolygonSelObjs_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_PolygonSelObjs_SelectInLayers>(m_vSdkDllLib->resolve("vSDK_Layer_PolygonSelObjs_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, PolygonSelObjs, PolygonSelObjsCount, SelectObjs, SelectObjsCount);
    }
    return result;
}

 //在已知的object数据集合中再根据范围筛选
// VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_InSelectObjs(Board _Board, void* _Sel_Objs, int _Sel_Count, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_PolygonSelObjs_InSelectObjs(void* Board, void* SelObjs, int SelCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PolygonSelObjs_InSelectObjs)(void* Board, void* SelObjs, int SelCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount);
    vSDK_Layer_PolygonSelObjs_InSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_PolygonSelObjs_InSelectObjs>(m_vSdkDllLib->resolve("vSDK_Layer_PolygonSelObjs_InSelectObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelObjs, SelCount, SelectType, PolygonSelObjs, PolygonSelObjsCount, SelectObjs, SelectObjsCount);
    }
    return result;
}

 //只适用与非手动操作，自动避让，裁剪后object替换时
// VSDK_EXPORT int vSDK_Layer_InitLayerDoUndo(Board _Board);
int vSDK::vSDK_Layer_InitLayerDoUndo(void* Board)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_InitLayerDoUndo)(void* Board);
    vSDK_Layer_InitLayerDoUndo vSDK_function= reinterpret_cast<vSDK_Layer_InitLayerDoUndo>(m_vSdkDllLib->resolve("vSDK_Layer_InitLayerDoUndo"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_ExecuteLayer_do(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_ExecuteLayer_do(void* Board, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExecuteLayer_do)(void* Board, const int ILayerID);
    vSDK_Layer_ExecuteLayer_do vSDK_function= reinterpret_cast<vSDK_Layer_ExecuteLayer_do>(m_vSdkDllLib->resolve("vSDK_Layer_ExecuteLayer_do"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_ExecuteLayer_undo(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_ExecuteLayer_undo(void* Board, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExecuteLayer_undo)(void* Board, const int ILayerID);
    vSDK_Layer_ExecuteLayer_undo vSDK_function= reinterpret_cast<vSDK_Layer_ExecuteLayer_undo>(m_vSdkDllLib->resolve("vSDK_Layer_ExecuteLayer_undo"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_CanExecuteundoCount(Board _Board, int &_iCount);
int vSDK::vSDK_Layer_CanExecuteundoCount(void* Board, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CanExecuteundoCount)(void* Board, int &iCount);
    vSDK_Layer_CanExecuteundoCount vSDK_function= reinterpret_cast<vSDK_Layer_CanExecuteundoCount>(m_vSdkDllLib->resolve("vSDK_Layer_CanExecuteundoCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, iCount);
    }
    return result;
}

 //刷新层上object的面积
// VSDK_EXPORT int vSDK_Layer_RefreshLayerObjsArea(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_RefreshLayerObjsArea(void* Board, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_RefreshLayerObjsArea)(void* Board, const int ILayerID);
    vSDK_Layer_RefreshLayerObjsArea vSDK_function= reinterpret_cast<vSDK_Layer_RefreshLayerObjsArea>(m_vSdkDllLib->resolve("vSDK_Layer_RefreshLayerObjsArea"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

 //创建object变化替换数据存储仓库
// VSDK_EXPORT int vSDK_Layer_CreatePCBChangeObjectShapeDatas(void* &_PCBChangeObjectShapeDatas);
int vSDK::vSDK_Layer_CreatePCBChangeObjectShapeDatas(void* &PCBChangeObjectShapeDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreatePCBChangeObjectShapeDatas)(void* &PCBChangeObjectShapeDatas);
    vSDK_Layer_CreatePCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_CreatePCBChangeObjectShapeDatas>(m_vSdkDllLib->resolve("vSDK_Layer_CreatePCBChangeObjectShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_DestroyPCBChangeObjectShapeDatas(void* _PCBChangeObjectShapeDatas);
int vSDK::vSDK_Layer_DestroyPCBChangeObjectShapeDatas(void* PCBChangeObjectShapeDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DestroyPCBChangeObjectShapeDatas)(void* PCBChangeObjectShapeDatas);
    vSDK_Layer_DestroyPCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_DestroyPCBChangeObjectShapeDatas>(m_vSdkDllLib->resolve("vSDK_Layer_DestroyPCBChangeObjectShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetPCBChangeObjectShapeDatas(void* _PCBChangeObjectShapeDatas, const int _iObjID, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Layer_SetPCBChangeObjectShapeDatas(void* PCBChangeObjectShapeDatas, const int IObjID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPCBChangeObjectShapeDatas)(void* PCBChangeObjectShapeDatas, const int IObjID, void* Shape);
    vSDK_Layer_SetPCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_SetPCBChangeObjectShapeDatas>(m_vSdkDllLib->resolve("vSDK_Layer_SetPCBChangeObjectShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas, IObjID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* _PCBChangeObjectShapeDatas, int &_Count);
int vSDK::vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* PCBChangeObjectShapeDatas, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPCBChangeObjectShapeDatasCount)(void* PCBChangeObjectShapeDatas, int &Count);
    vSDK_Layer_GetPCBChangeObjectShapeDatasCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPCBChangeObjectShapeDatasCount>(m_vSdkDllLib->resolve("vSDK_Layer_GetPCBChangeObjectShapeDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas, Count);
    }
    return result;
}

 //自动避让，裁剪后object的替换
// VSDK_EXPORT int vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(Board _Board, const int _LayerID, void* _PCBChangeObjectShapeDatas, const int _iChangeObjectShapeDatasNum);
int vSDK::vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(void* Board, const int LayerID, void* PCBChangeObjectShapeDatas, const int IChangeObjectShapeDatasNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ChangeLayerSelectobjsByShapeDatas)(void* Board, const int LayerID, void* PCBChangeObjectShapeDatas, const int IChangeObjectShapeDatasNum);
    vSDK_Layer_ChangeLayerSelectobjsByShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_ChangeLayerSelectobjsByShapeDatas>(m_vSdkDllLib->resolve("vSDK_Layer_ChangeLayerSelectobjsByShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, PCBChangeObjectShapeDatas, IChangeObjectShapeDatasNum);
    }
    return result;
}

 //复制整层上所有的objects到指定层
// VSDK_EXPORT int vSDK_Layer_CopyLayerAllobjs(Board _FromBoard, int _FromLayerid, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_CopyLayerAllobjs(void* FromBoard, int FromLayerid, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CopyLayerAllobjs)(void* FromBoard, int FromLayerid, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_CopyLayerAllobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyLayerAllobjs>(m_vSdkDllLib->resolve("vSDK_Layer_CopyLayerAllobjs"));
    if(vSDK_function)
    {
        result = vSDK_function(FromBoard, FromLayerid, ToBoard, ToLayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //复制层上选中的objects到指定层
// VSDK_EXPORT int vSDK_Layer_CopyLayerSelectobjs(Board _FromBoard, int _FromLayerid, int* Selectobjs, int iSelectobjsNum, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_CopyLayerSelectobjs(void* FromBoard, int FromLayerid, int* Selectobjs, int ISelectobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CopyLayerSelectobjs)(void* FromBoard, int FromLayerid, int* Selectobjs, int ISelectobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_CopyLayerSelectobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyLayerSelectobjs>(m_vSdkDllLib->resolve("vSDK_Layer_CopyLayerSelectobjs"));
    if(vSDK_function)
    {
        result = vSDK_function(FromBoard, FromLayerid, Selectobjs, ISelectobjsNum, ToBoard, ToLayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //复制多层上选中的objects到指定层
 //_iModeType:1//原封复制,A,B,C多层选中的Fetures复制到D一个层
 //_SelectLayersobjs,来自于vSDK_Layer_Create_DeleteOrOffsetData,vSDK_Layer_SetDeleteOrOffsetData
// VSDK_EXPORT int vSDK_Layer_CopyMultipleLayerSelectobjs(const int _iModeType, Board _FromBoard, void* _SelectLayersobjs, int _iSelectLayersobjsNum, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_CopyMultipleLayerSelectobjs(const int IModeType, void* FromBoard, void* SelectLayersobjs, int ISelectLayersobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CopyMultipleLayerSelectobjs)(const int IModeType, void* FromBoard, void* SelectLayersobjs, int ISelectLayersobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_CopyMultipleLayerSelectobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyMultipleLayerSelectobjs>(m_vSdkDllLib->resolve("vSDK_Layer_CopyMultipleLayerSelectobjs"));
    if(vSDK_function)
    {
        result = vSDK_function(IModeType, FromBoard, SelectLayersobjs, ISelectLayersobjsNum, ToBoard, ToLayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

//----original file----vsdk_layershape.h
//Package的LayerShape相关相关
//获取图形信息时，LayerShape可以来自于以下4个函数：
//1、vSDK_Package_GetPackageLayerShapeByIndex
//2、vSDK_Package_PinLayerShape_GetLayerShape
//3、vSDK_PinLayerShape_GetLayerShape
//4、vSDK_PinLayerShape_GetPinLayerShapeData
// VSDK_EXPORT int vSDK_LayerShape_SetLayerName(LayerShape _LayerShape, const char* LayerName);
int vSDK::vSDK_LayerShape_SetLayerName(void* LayerShape, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_SetLayerName)(void* LayerShape, const char* LayerName);
    vSDK_LayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_LayerShape_SetLayerName>(m_vSdkDllLib->resolve("vSDK_LayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetLayerName(LayerShape _LayerShape, char* &LayerName);
int vSDK::vSDK_LayerShape_GetLayerName(void* LayerShape, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetLayerName)(void* LayerShape, char* &LayerName);
    vSDK_LayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_LayerShape_GetLayerName>(m_vSdkDllLib->resolve("vSDK_LayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_AddShape(VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, LayerShape &_LayerShape);
int vSDK::vSDK_LayerShape_AddShape(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_AddShape)(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &LayerShape);
    vSDK_LayerShape_AddShape vSDK_function= reinterpret_cast<vSDK_LayerShape_AddShape>(m_vSdkDllLib->resolve("vSDK_LayerShape_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, LayerShape);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_LayerShape_GetShapeExposure(LayerShape _LayerShape, bool &PositiveNegative);
int vSDK::vSDK_LayerShape_GetShapeExposure(void* LayerShape, bool &PositiveNegative)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeExposure)(void* LayerShape, bool &PositiveNegative);
    vSDK_LayerShape_GetShapeExposure vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeExposure>(m_vSdkDllLib->resolve("vSDK_LayerShape_GetShapeExposure"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, PositiveNegative);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetShapeCount(LayerShape _LayerShape, int &_ShapeCount);
int vSDK::vSDK_LayerShape_GetShapeCount(void* LayerShape, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeCount)(void* LayerShape, int &ShapeCount);
    vSDK_LayerShape_GetShapeCount vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeCount>(m_vSdkDllLib->resolve("vSDK_LayerShape_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetShapeByIndex(LayerShape _LayerShape, int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_LayerShape_GetShapeByIndex(void* LayerShape, int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeByIndex)(void* LayerShape, int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape);
    vSDK_LayerShape_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeByIndex>(m_vSdkDllLib->resolve("vSDK_LayerShape_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, Index, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Shape);
    }
    return result;
}

//----original file----vsdk_licensecheck.h
 //检查单个License号使用
// VSDK_EXPORT int vSDK_License_CheckIdentity(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckIdentity(int ILicenseCode, char* &cRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckIdentity)(int ILicenseCode, char* &cRetStr);
    vSDK_License_CheckIdentity vSDK_function= reinterpret_cast<vSDK_License_CheckIdentity>(m_vSdkDllLib->resolve("vSDK_License_CheckIdentity"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, cRetStr);
    }
    return result;
}

 //软件启动时，调用
// VSDK_EXPORT int vSDK_License_CheckSoftStart(const char* exePath, int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckSoftStart(const char* ExePath, int ILicenseCode, char* &cRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckSoftStart)(const char* ExePath, int ILicenseCode, char* &cRetStr);
    vSDK_License_CheckSoftStart vSDK_function= reinterpret_cast<vSDK_License_CheckSoftStart>(m_vSdkDllLib->resolve("vSDK_License_CheckSoftStart"));
    if(vSDK_function)
    {
        result = vSDK_function(ExePath, ILicenseCode, cRetStr);
    }
    return result;
}

 //软件主程序每隔3分钟握手时，调用
// VSDK_EXPORT int vSDK_License_CheckDogAndLicense(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckDogAndLicense(int ILicenseCode, char* &cRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckDogAndLicense)(int ILicenseCode, char* &cRetStr);
    vSDK_License_CheckDogAndLicense vSDK_function= reinterpret_cast<vSDK_License_CheckDogAndLicense>(m_vSdkDllLib->resolve("vSDK_License_CheckDogAndLicense"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, cRetStr);
    }
    return result;
}

 //软件退出时，调用
// VSDK_EXPORT int vSDK_License_ExitSystem(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_ExitSystem(int ILicenseCode, char* &cRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_ExitSystem)(int ILicenseCode, char* &cRetStr);
    vSDK_License_ExitSystem vSDK_function= reinterpret_cast<vSDK_License_ExitSystem>(m_vSdkDllLib->resolve("vSDK_License_ExitSystem"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, cRetStr);
    }
    return result;
}

//----original file----vsdk_mark.h
//Mark相关
 //设置Mark的MarkName
// VSDK_EXPORT int vSDK_Mark_SetMarkName(Mark _Mark, const char* _MarkName);
int vSDK::vSDK_Mark_SetMarkName(void* Mark, const char* MarkName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkName)(void* Mark, const char* MarkName);
    vSDK_Mark_SetMarkName vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkName>(m_vSdkDllLib->resolve("vSDK_Mark_SetMarkName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkName);
    }
    return result;
}

 //获取Mark的MarkName
// VSDK_EXPORT int vSDK_Mark_GetMarkName(Mark _Mark, char* &_MarkName);
int vSDK::vSDK_Mark_GetMarkName(void* Mark, char* &MarkName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkName)(void* Mark, char* &MarkName);
    vSDK_Mark_GetMarkName vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkName>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkName);
    }
    return result;
}

 //必须设置，而且必须唯一
// VSDK_EXPORT int vSDK_Mark_SetMarkID(Mark _Mark, const int _MarkID);
int vSDK::vSDK_Mark_SetMarkID(void* Mark, const int MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkID)(void* Mark, const int MarkID);
    vSDK_Mark_SetMarkID vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkID>(m_vSdkDllLib->resolve("vSDK_Mark_SetMarkID"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkID(Mark _Mark, int &_MarkID);
int vSDK::vSDK_Mark_GetMarkID(void* Mark, int &MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkID)(void* Mark, int &MarkID);
    vSDK_Mark_GetMarkID vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkID>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkID"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetLayerName(Mark _Mark, const char* LayerName);
int vSDK::vSDK_Mark_SetLayerName(void* Mark, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetLayerName)(void* Mark, const char* LayerName);
    vSDK_Mark_SetLayerName vSDK_function= reinterpret_cast<vSDK_Mark_SetLayerName>(m_vSdkDllLib->resolve("vSDK_Mark_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetLayerName(Mark _Mark, char* &LayerName);
int vSDK::vSDK_Mark_GetLayerName(void* Mark, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetLayerName)(void* Mark, char* &LayerName);
    vSDK_Mark_GetLayerName vSDK_function= reinterpret_cast<vSDK_Mark_GetLayerName>(m_vSdkDllLib->resolve("vSDK_Mark_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkPos(Mark _Mark, const double _MarkPosX, const double _MarkPosY);
int vSDK::vSDK_Mark_SetMarkPos(void* Mark, const double MarkPosX, const double MarkPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkPos)(void* Mark, const double MarkPosX, const double MarkPosY);
    vSDK_Mark_SetMarkPos vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkPos>(m_vSdkDllLib->resolve("vSDK_Mark_SetMarkPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkPosX, MarkPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkPos(Mark _Mark, double &_MarkPosX, double &_MarkPosY);
int vSDK::vSDK_Mark_GetMarkPos(void* Mark, double &MarkPosX, double &MarkPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkPos)(void* Mark, double &MarkPosX, double &MarkPosY);
    vSDK_Mark_GetMarkPos vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkPos>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkPosX, MarkPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkAngle(Mark _Mark, const double _MarkAngle);
int vSDK::vSDK_Mark_SetMarkAngle(void* Mark, const double MarkAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkAngle)(void* Mark, const double MarkAngle);
    vSDK_Mark_SetMarkAngle vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkAngle>(m_vSdkDllLib->resolve("vSDK_Mark_SetMarkAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkAngle(Mark _Mark, double &_MarkAngle);
int vSDK::vSDK_Mark_GetMarkAngle(void* Mark, double &MarkAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkAngle)(void* Mark, double &MarkAngle);
    vSDK_Mark_GetMarkAngle vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkAngle>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkSize(Mark _Mark, const double _MarkSize);
int vSDK::vSDK_Mark_SetMarkSize(void* Mark, const double MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkSize)(void* Mark, const double MarkSize);
    vSDK_Mark_SetMarkSize vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkSize>(m_vSdkDllLib->resolve("vSDK_Mark_SetMarkSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkSize);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkSize(Mark _Mark, double &_MarkSize);
int vSDK::vSDK_Mark_GetMarkSize(void* Mark, double &MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkSize)(void* Mark, double &MarkSize);
    vSDK_Mark_GetMarkSize vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkSize>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkSize);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_AddProperty(Mark _Mark, const char* ckey, const char* cvalue);
int vSDK::vSDK_Mark_AddProperty(void* Mark, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_AddProperty)(void* Mark, const char* Ckey, const char* Cvalue);
    vSDK_Mark_AddProperty vSDK_function= reinterpret_cast<vSDK_Mark_AddProperty>(m_vSdkDllLib->resolve("vSDK_Mark_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_FindPropertyVal(Mark _Mark, const char* ckey, char* &cvalue);
int vSDK::vSDK_Mark_FindPropertyVal(void* Mark, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_FindPropertyVal)(void* Mark, const char* Ckey, char* &cvalue);
    vSDK_Mark_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Mark_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Mark_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetPropertyCount(Mark _Mark, int &_PropertyCount);
int vSDK::vSDK_Mark_GetPropertyCount(void* Mark, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetPropertyCount)(void* Mark, int &PropertyCount);
    vSDK_Mark_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Mark_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Mark_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetPropertyByIndex(Mark _Mark, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Mark_GetPropertyByIndex(void* Mark, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetPropertyByIndex)(void* Mark, int Index, char* &ckey, char* &cvalue);
    vSDK_Mark_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Mark_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Mark_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Index, ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetShapeType(Mark _Mark, int &_ShapeType);
int vSDK::vSDK_Mark_GetShapeType(void* Mark, int &ShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetShapeType)(void* Mark, int &ShapeType);
    vSDK_Mark_GetShapeType vSDK_function= reinterpret_cast<vSDK_Mark_GetShapeType>(m_vSdkDllLib->resolve("vSDK_Mark_GetShapeType"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, ShapeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetShapeSize(Mark _Mark, double &_Size);
int vSDK::vSDK_Mark_GetShapeSize(void* Mark, double &Size)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetShapeSize)(void* Mark, double &Size);
    vSDK_Mark_GetShapeSize vSDK_function= reinterpret_cast<vSDK_Mark_GetShapeSize>(m_vSdkDllLib->resolve("vSDK_Mark_GetShapeSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Size);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_AddShape(Mark _Mark, VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset);
int vSDK::vSDK_Mark_AddShape(void* Mark, void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_AddShape)(void* Mark, void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset);
    vSDK_Mark_AddShape vSDK_function= reinterpret_cast<vSDK_Mark_AddShape>(m_vSdkDllLib->resolve("vSDK_Mark_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkData(Mark _Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize);
int vSDK::vSDK_Mark_GetMarkData(void* Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkData)(void* Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize);
    vSDK_Mark_GetMarkData vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkData>(m_vSdkDllLib->resolve("vSDK_Mark_GetMarkData"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkID, MarkName, LayerName, MarkPosX, MarkPosY, MarkAngle, MarkSize);
    }
    return result;
}

//----original file----vsdk_math_calculate_unit.h
//存储计算距离结果的结构
 //加入的数据请先转为统一单位为mm
 //创建数据运算数据存储仓库，注意：void* &_ShapeConter，使用完需用vSDK_Delete_ShapeConter释放
// VSDK_EXPORT int vSDK_CreateShapeConter(void* &_ShapeConter);
int vSDK::vSDK_CreateShapeConter(void* &ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CreateShapeConter)(void* &ShapeConter);
    vSDK_CreateShapeConter vSDK_function= reinterpret_cast<vSDK_CreateShapeConter>(m_vSdkDllLib->resolve("vSDK_CreateShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter);
    }
    return result;
}

 //清空数据运算数据存储仓库
// VSDK_EXPORT int vSDK_Clear_ShapeConter(void* _ShapeConter);
int vSDK::vSDK_Clear_ShapeConter(void* ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Clear_ShapeConter)(void* ShapeConter);
    vSDK_Clear_ShapeConter vSDK_function= reinterpret_cast<vSDK_Clear_ShapeConter>(m_vSdkDllLib->resolve("vSDK_Clear_ShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter);
    }
    return result;
}

 //删除数据运算数据存储仓库
// VSDK_EXPORT int vSDK_Delete_ShapeConter(void* _ShapeConter);
int vSDK::vSDK_Delete_ShapeConter(void* ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_ShapeConter)(void* ShapeConter);
    vSDK_Delete_ShapeConter vSDK_function= reinterpret_cast<vSDK_Delete_ShapeConter>(m_vSdkDllLib->resolve("vSDK_Delete_ShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter);
    }
    return result;
}

 //向数据存储仓库中加入圆形图形，_iID：为编号，计算后返回对应的编号
// VSDK_EXPORT int vSDK_ShapeConter_AddRound(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Diameter);
int vSDK::vSDK_ShapeConter_AddRound(void* ShapeConter, const int IID, double Dcx, double Dcy, double Diameter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddRound)(void* ShapeConter, const int IID, double Dcx, double Dcy, double Diameter);
    vSDK_ShapeConter_AddRound vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddRound>(m_vSdkDllLib->resolve("vSDK_ShapeConter_AddRound"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Dcx, Dcy, Diameter);
    }
    return result;
}

 //向数据存储仓库中加入矩形图形
// VSDK_EXPORT int vSDK_ShapeConter_AddRectangle(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Length, double _Width);
int vSDK::vSDK_ShapeConter_AddRectangle(void* ShapeConter, const int IID, double Dcx, double Dcy, double Length, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddRectangle)(void* ShapeConter, const int IID, double Dcx, double Dcy, double Length, double Width);
    vSDK_ShapeConter_AddRectangle vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddRectangle>(m_vSdkDllLib->resolve("vSDK_ShapeConter_AddRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Dcx, Dcy, Length, Width);
    }
    return result;
}

 //向数据存储仓库中加入两点线段
// VSDK_EXPORT int vSDK_ShapeConter_AddLine(void* _ShapeConter, const int _iID, double StartX, double StartY, double EndX, double EndY, double LineWidth);
int vSDK::vSDK_ShapeConter_AddLine(void* ShapeConter, const int IID, double StartX, double StartY, double EndX, double EndY, double LineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddLine)(void* ShapeConter, const int IID, double StartX, double StartY, double EndX, double EndY, double LineWidth);
    vSDK_ShapeConter_AddLine vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddLine>(m_vSdkDllLib->resolve("vSDK_ShapeConter_AddLine"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, StartX, StartY, EndX, EndY, LineWidth);
    }
    return result;
}

 //向数据存储仓库中加入多边形, void* _Points来自于int vSDK_Shape_CreatePoints(void* &_Points)
// VSDK_EXPORT int vSDK_ShapeConter_AddPolygon(void* _ShapeConter, const int _iID, void* _Points, int _iCount);
int vSDK::vSDK_ShapeConter_AddPolygon(void* ShapeConter, const int IID, void* Points, int ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddPolygon)(void* ShapeConter, const int IID, void* Points, int ICount);
    vSDK_ShapeConter_AddPolygon vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddPolygon>(m_vSdkDllLib->resolve("vSDK_ShapeConter_AddPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Points, ICount);
    }
    return result;
}

 //向数据存储仓库中加入图形
// VSDK_EXPORT int vSDK_ShapeConter_AddShape(void* _ShapeConter, const int _iID, Shape* _Shape);
int vSDK::vSDK_ShapeConter_AddShape(void* ShapeConter, const int IID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddShape)(void* ShapeConter, const int IID, void* Shape);
    vSDK_ShapeConter_AddShape vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddShape>(m_vSdkDllLib->resolve("vSDK_ShapeConter_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Shape);
    }
    return result;
}

 //从对应层中取对应的obj图形数据，放置到数据存储仓库中；
 //_iMode != 0，内部会先裁剪去除挖孔，后面取到的图形都为正片;
 //_iCurData: 为编号
 //int _sub_index: 默认传0;
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectToShapeConter(Board _Board, const int _iMode, const int _iCurData, const int _ilayerID, const int _iobjid, const int _sub_index, void* _ShapeConter);
int vSDK::vSDK_Layer_GetLayerObjectToShapeConter(void* Board, const int IMode, const int ICurData, const int IlayerID, const int Iobjid, const int Subindex, void* ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectToShapeConter)(void* Board, const int IMode, const int ICurData, const int IlayerID, const int Iobjid, const int Subindex, void* ShapeConter);
    vSDK_Layer_GetLayerObjectToShapeConter vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectToShapeConter>(m_vSdkDllLib->resolve("vSDK_Layer_GetLayerObjectToShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IMode, ICurData, IlayerID, Iobjid, Subindex, ShapeConter);
    }
    return result;
}

 //----------------------
 //获取数据存储仓库中图形数量
// VSDK_EXPORT int vSDK_ShapeConter_GetShapeCount(void* _ShapeConter, int &_ShapeCount);
int vSDK::vSDK_ShapeConter_GetShapeCount(void* ShapeConter, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetShapeCount)(void* ShapeConter, int &ShapeCount);
    vSDK_ShapeConter_GetShapeCount vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetShapeCount>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ShapeCount);
    }
    return result;
}

 //注意：Shape* &_Shape使用完需释放
// VSDK_EXPORT int vSDK_ShapeConter_GetShapeByIndex(void* _ShapeConter, const int _iIndex, Shape* &_Shape);
int vSDK::vSDK_ShapeConter_GetShapeByIndex(void* ShapeConter, const int IIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetShapeByIndex)(void* ShapeConter, const int IIndex, void* &Shape);
    vSDK_ShapeConter_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetShapeByIndex>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IIndex, Shape);
    }
    return result;
}

 //----------------------
 //创建记录计算结果数组
// VSDK_EXPORT int vSDK_Create_CALC_OBJTOOBJ_DIS_List(void* &_OBJTOOBJ_DIS_List);
int vSDK::vSDK_Create_CALC_OBJTOOBJ_DIS_List(void* &OBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_OBJTOOBJ_DIS_List)(void* &OBJTOOBJDISList);
    vSDK_Create_CALC_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_OBJTOOBJ_DIS_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(OBJTOOBJDISList);
    }
    return result;
}

 //删除记录计算结果数组
// VSDK_EXPORT int vSDK_Delete_CALC_OBJTOOBJ_DIS_List(void* _OBJTOOBJ_DIS_List);
int vSDK::vSDK_Delete_CALC_OBJTOOBJ_DIS_List(void* OBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_OBJTOOBJ_DIS_List)(void* OBJTOOBJDISList);
    vSDK_Delete_CALC_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_OBJTOOBJ_DIS_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(OBJTOOBJDISList);
    }
    return result;
}

 //根据下标获取数组中各个值
// VSDK_EXPORT int vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* _OBJTOOBJ_DIS_List, const int _iIndex, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
int vSDK::vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* OBJTOOBJDISList, const int IIndex, int &aobj, double &axmindis, double &aymindis, int &bobj, double &bxmindis, double &bymindis, double &dis)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex)(void* OBJTOOBJDISList, const int IIndex, int &aobj, double &axmindis, double &aymindis, int &bobj, double &bxmindis, double &bymindis, double &dis);
    vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex vSDK_function= reinterpret_cast<vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex>(m_vSdkDllLib->resolve("vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(OBJTOOBJDISList, IIndex, aobj, axmindis, aymindis, bobj, bxmindis, bymindis, dis);
    }
    return result;
}

 //计算距离，返回满足的（_dMin <= value < _dMax）
 //CALC_OBJTOOBJ_DIS：返回的结构aobj，bobj为加入图形的编号，不是同一个图形请编不同的号
// VSDK_EXPORT int vSDK_ShapeConter_GetDistance(void* _Shape1Conter, void* _Shape2Conter, double _dMin, double _dMax, void* _OBJTOOBJ_DIS_List, int &_Num);
int vSDK::vSDK_ShapeConter_GetDistance(void* Shape1Conter, void* Shape2Conter, double DMin, double DMax, void* OBJTOOBJDISList, int &Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetDistance)(void* Shape1Conter, void* Shape2Conter, double DMin, double DMax, void* OBJTOOBJDISList, int &Num);
    vSDK_ShapeConter_GetDistance vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetDistance>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetDistance"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, DMin, DMax, OBJTOOBJDISList, Num);
    }
    return result;
}

int vSDK::vSDK_ShapeConter3_GetDistance(void *_Shape1Conter, void *_Shape2Conter, void *_Shape3Conter,
                    double _dMin, double _dMax,
                    void *_OBJTOOBJ_DIS_List, int &_Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter3_GetDistance)(void* Shape1Conter, void* Shape2Conter, void *_Shape3Conter, double DMin, double DMax, void* OBJTOOBJDISList, int &Num);
    vSDK_ShapeConter3_GetDistance vSDK_function= reinterpret_cast<vSDK_ShapeConter3_GetDistance>(m_vSdkDllLib->resolve("vSDK_ShapeConter3_GetDistance"));
    if(vSDK_function)
    {
        result = vSDK_function(_Shape1Conter, _Shape2Conter, _Shape3Conter, _dMin, _dMax, _OBJTOOBJ_DIS_List, _Num);
    }
    return result;
}

 //计算碰撞
// VSDK_EXPORT int vSDK_ShapeConter_GetTouch(void* _Shape1Conter, void* _Shape2Conter, void* _OBJTOOBJ_DIS_List, int &_Num);
int vSDK::vSDK_ShapeConter_GetTouch(void* Shape1Conter, void* Shape2Conter, void* OBJTOOBJDISList, int &Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetTouch)(void* Shape1Conter, void* Shape2Conter, void* OBJTOOBJDISList, int &Num);
    vSDK_ShapeConter_GetTouch vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetTouch>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetTouch"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, OBJTOOBJDISList, Num);
    }
    return result;
}

int vSDK::vSDK_ShapeConter3_GetTouch(void *Shape1Conter, void *Shape2Conter, void *Shape3Conter,
                    void *OBJTOOBJ_DIS_List, int &Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter3_GetTouch)(void* Shape1Conter, void* Shape2Conter, void *Shape3Conter, void* OBJTOOBJDISList, int &Num);
    vSDK_ShapeConter3_GetTouch vSDK_function= reinterpret_cast<vSDK_ShapeConter3_GetTouch>(m_vSdkDllLib->resolve("vSDK_ShapeConter3_GetTouch"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, Shape3Conter, OBJTOOBJ_DIS_List, Num);
    }
    return result;
}

//_CALC_INT_List来源于vSDK_Create_CALC_INT_List，Shape编号以0开始编，数组值就是编号
int vSDK::vSDK_ShapeConter_TouchIndexs(void *ShapeConter, const int iShapeMaxNo, void *_CALC_INT_List)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_TouchIndexs)(void *ShapeConter, const int iShapeMaxNo, void *_CALC_INT_List);
    vSDK_ShapeConter_TouchIndexs vSDK_function= reinterpret_cast<vSDK_ShapeConter_TouchIndexs>(m_vSdkDllLib->resolve("vSDK_ShapeConter_TouchIndexs"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, iShapeMaxNo, _CALC_INT_List);
    }
    return result;
}

 //两组图形求交集,c=a^b，
// VSDK_EXPORT int vSDK_ShapeConter_GetIntersection(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
int vSDK::vSDK_ShapeConter_GetIntersection(void* Shape1Conter, void* Shape2Conter, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetIntersection)(void* Shape1Conter, void* Shape2Conter, void* ResultConter);
    vSDK_ShapeConter_GetIntersection vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetIntersection>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetIntersection"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, ResultConter);
    }
    return result;
}

 //两组图形求异或
// VSDK_EXPORT int vSDK_ShapeConter_GetXOR(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
int vSDK::vSDK_ShapeConter_GetXOR(void* Shape1Conter, void* Shape2Conter, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetXOR)(void* Shape1Conter, void* Shape2Conter, void* ResultConter);
    vSDK_ShapeConter_GetXOR vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetXOR>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetXOR"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, ResultConter);
    }
    return result;
}

 //两组图形数据求裁切,c=a-b
// VSDK_EXPORT int vSDK_ShapeConter_GetCUT(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
int vSDK::vSDK_ShapeConter_GetCUT(void* Shape1Conter, void* Shape2Conter, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetCUT)(void* Shape1Conter, void* Shape2Conter, void* ResultConter);
    vSDK_ShapeConter_GetCUT vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetCUT>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetCUT"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, ResultConter);
    }
    return result;
}

 //图形放大、缩小;_zoomR正值：放大，负值：缩小
// VSDK_EXPORT int vSDK_ShapeConter_Zoom(void* _ShapeConter, double _zoomR);
int vSDK::vSDK_ShapeConter_Zoom(void* ShapeConter, double ZoomR)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_Zoom)(void* ShapeConter, double ZoomR);
    vSDK_ShapeConter_Zoom vSDK_function= reinterpret_cast<vSDK_ShapeConter_Zoom>(m_vSdkDllLib->resolve("vSDK_ShapeConter_Zoom"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ZoomR);
    }
    return result;
}

 //图形放大、缩小;_zoomR正值：放大，负值：缩小;_iJoinType(多边形倒角，1:圆角，2：直角，其他原始);_MiterLimit:倒角值
// VSDK_EXPORT int vSDK_ShapeConter_Zoom2(void* _ShapeConter, double _zoomR, const int _iJoinType, double _MiterLimit);
int vSDK::vSDK_ShapeConter_Zoom2(void* ShapeConter, double ZoomR, const int IJoinType, double MiterLimit)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_Zoom2)(void* ShapeConter, double ZoomR, const int IJoinType, double MiterLimit);
    vSDK_ShapeConter_Zoom2 vSDK_function= reinterpret_cast<vSDK_ShapeConter_Zoom2>(m_vSdkDllLib->resolve("vSDK_ShapeConter_Zoom2"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ZoomR, IJoinType, MiterLimit);
    }
    return result;
}

 //图形求轮廓，注意：_Shape1Conter（如有负片图形，请在加入时编号编-1）
// VSDK_EXPORT int vSDK_ShapeConter_GetConour(void* _ShapeConter, void* _ResultConter);
int vSDK::vSDK_ShapeConter_GetConour(void* ShapeConter, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetConour)(void* ShapeConter, void* ResultConter);
    vSDK_ShapeConter_GetConour vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetConour>(m_vSdkDllLib->resolve("vSDK_ShapeConter_GetConour"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ResultConter);
    }
    return result;
}

 //输出Gerber文件，const char* _GerberFileName：输出全路径
// VSDK_EXPORT int vSDK_ShapeConter_ExportGerber(void* _ShapeConter, const char* _GerberFileName);
int vSDK::vSDK_ShapeConter_ExportGerber(void* ShapeConter, const char* GerberFileName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_ExportGerber)(void* ShapeConter, const char* GerberFileName);
    vSDK_ShapeConter_ExportGerber vSDK_function= reinterpret_cast<vSDK_ShapeConter_ExportGerber>(m_vSdkDllLib->resolve("vSDK_ShapeConter_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, GerberFileName);
    }
    return result;
}

 //--------------------
 //创建运算前层属性设置数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYERPROPERTY_List(void* &_CALC_LAYERPROPERTY_List);
int vSDK::vSDK_Create_CALC_LAYERPROPERTY_List(void* &CALCLAYERPROPERTYList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYERPROPERTY_List)(void* &CALCLAYERPROPERTYList);
    vSDK_Create_CALC_LAYERPROPERTY_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYERPROPERTY_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_LAYERPROPERTY_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList);
    }
    return result;
}

 //删除运算前层属性设置数组
// VSDK_EXPORT int vSDK_Delete_CALC_LAYERPROPERTY_List(void* _CALC_LAYERPROPERTY_List);
int vSDK::vSDK_Delete_CALC_LAYERPROPERTY_List(void* CALCLAYERPROPERTYList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_LAYERPROPERTY_List)(void* CALCLAYERPROPERTYList);
    vSDK_Delete_CALC_LAYERPROPERTY_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYERPROPERTY_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_LAYERPROPERTY_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList);
    }
    return result;
}

 //清空运算前层属性设置数组
// VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData(void* _CALC_LAYERPROPERTY_List);
int vSDK::vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData(void* CALCLAYERPROPERTYList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData)(void* CALCLAYERPROPERTYList);
    vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList);
    }
    return result;
}

 //运算前层属性设置数组中添加层ID及对应的属性
// VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_SetData(void* _CALC_LAYERPROPERTY_List, const int _iLayerID, const double _dLayerThickness, const int _positive_or_negativet);
int vSDK::vSDK_CALC_LAYERPROPERTY_List_SetData(void* CALCLAYERPROPERTYList, const int ILayerID, const double DLayerThickness, const int Positiveornegativet)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYERPROPERTY_List_SetData)(void* CALCLAYERPROPERTYList, const int ILayerID, const double DLayerThickness, const int Positiveornegativet);
    vSDK_CALC_LAYERPROPERTY_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_LAYERPROPERTY_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList, ILayerID, DLayerThickness, Positiveornegativet);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_GetCount(void* _CALC_LAYERPROPERTY_List, int &_iCount);
int vSDK::vSDK_CALC_LAYERPROPERTY_List_GetCount(void* CALCLAYERPROPERTYList, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYERPROPERTY_List_GetCount)(void* CALCLAYERPROPERTYList, int &iCount);
    vSDK_CALC_LAYERPROPERTY_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_LAYERPROPERTY_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList, iCount);
    }
    return result;
}

 //给底层设置运算前层属性
// VSDK_EXPORT int vSDK_Board_PcbLayer_SetLayersPropertys(Board _Board, void* _CALC_LAYERPROPERTY_List, const int _LayerPropertyCount);
int vSDK::vSDK_Board_PcbLayer_SetLayersPropertys(void* Board, void* CALCLAYERPROPERTYList, const int LayerPropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_SetLayersPropertys)(void* Board, void* CALCLAYERPROPERTYList, const int LayerPropertyCount);
    vSDK_Board_PcbLayer_SetLayersPropertys vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_SetLayersPropertys>(m_vSdkDllLib->resolve("vSDK_Board_PcbLayer_SetLayersPropertys"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CALCLAYERPROPERTYList, LayerPropertyCount);
    }
    return result;
}

 //判断Profile是否封闭
// VSDK_EXPORT int vSDK_Board_PcbLayer_CheckProfile(Pcb _Pcb, Board _Board, const int _ProfileLayerID, int &_IsClose);
int vSDK::vSDK_Board_PcbLayer_CheckProfile(void* Pcb, void* Board, const int ProfileLayerID, int &IsClose)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_CheckProfile)(void* Pcb, void* Board, const int ProfileLayerID, int &IsClose);
    vSDK_Board_PcbLayer_CheckProfile vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_CheckProfile>(m_vSdkDllLib->resolve("vSDK_Board_PcbLayer_CheckProfile"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Board, ProfileLayerID, IsClose);
    }
    return result;
}

 //轮廓化板框
 //void* _ResultConter: vSDK_CreateShapeConter
 //再根据获取的Shape的正片表示外轮廓，负表示内轮廓,顺序的，后面的负片只作用于前面最近的正片。
// VSDK_EXPORT int vSDK_Contouring_ProfileLayer(Board _Board, const int _ProfileLayerID, const double _dMinWidth, void* _ResultConter);
int vSDK::vSDK_Contouring_ProfileLayer(void* Board, const int ProfileLayerID, const double DMinWidth, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Contouring_ProfileLayer)(void* Board, const int ProfileLayerID, const double DMinWidth, void* ResultConter);
    vSDK_Contouring_ProfileLayer vSDK_function= reinterpret_cast<vSDK_Contouring_ProfileLayer>(m_vSdkDllLib->resolve("vSDK_Contouring_ProfileLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ProfileLayerID, DMinWidth, ResultConter);
    }
    return result;
}

//创建整数数组
//int vSDK_Create_CALC_INT_List(void *&_CALC_INT_List);
int vSDK::vSDK_Create_CALC_INT_List(void* &_CALC_INT_List)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_INT_List)(void* &_CALC_INT_List);
    vSDK_Create_CALC_INT_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_INT_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_INT_List"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List);
    }
    return result;
}
//删除整数数组
//int vSDK_Delete_CALC_INT_List(void *_CALC_INT_List);
int vSDK::vSDK_Delete_CALC_INT_List(void *_CALC_INT_List)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_INT_List)(void *_CALC_INT_List);
    vSDK_Delete_CALC_INT_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_INT_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_INT_List"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List);
    }
    return result;
}
//清空整数数组
//int vSDK_CALC_INT_List_ClearData(void *_CALC_INT_List);
int vSDK::vSDK_CALC_INT_List_ClearData(void *_CALC_INT_List)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_INT_List_ClearData)(void *_CALC_INT_List);
    vSDK_CALC_INT_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_INT_List_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_INT_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List);
    }
    return result;
}
//int vSDK_CALC_INT_List_SetData(void *_CALC_INT_List, const int _iData);
int vSDK::vSDK_CALC_INT_List_SetData(void *_CALC_INT_List, const int _iValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_INT_List_SetData)(void *_CALC_INT_List, const int _iValue);
    vSDK_CALC_INT_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_INT_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_INT_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List, _iValue);
    }
    return result;
}
//int vSDK_CALC_INT_List_GetCount(void *_CALC_INT_List, int &_iCount);
int vSDK::vSDK_CALC_INT_List_GetCount(void *_CALC_INT_List, int &_iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_INT_List_GetCount)(void *_CALC_INT_List, int &_iCount);
    vSDK_CALC_INT_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_INT_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_INT_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List, _iCount);
    }
    return result;
}
//int vSDK_CALC_INT_List_GetDataByIndex(void *_CALC_INT_List, const int _iIndex, int &_iValue);
int vSDK::vSDK_CALC_INT_List_GetDataByIndex(void *_CALC_INT_List, const int _iIndex, int &_iValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_INT_List_GetDataByIndex)(void *_CALC_INT_List, const int _iIndex, int &_iValue);
    vSDK_CALC_INT_List_GetDataByIndex vSDK_function= reinterpret_cast<vSDK_CALC_INT_List_GetDataByIndex>(m_vSdkDllLib->resolve("vSDK_CALC_INT_List_GetDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(_CALC_INT_List, _iIndex, _iValue);
    }
    return result;
}

//int *_OnProfiles来源于vSDK_Create_CALC_INT_List，用完需释放vSDK_Delete_CALC_INT_List
//int vSDK_Check_LayerLineArcOnProfile(Board _Board, const int _ProfileLayerID, const int _CheckLayerID,
//                                                 int *_OnProfiles, int &_iCount);
int vSDK::vSDK_Check_LayerLineArcOnProfile(void *_Board, const int _ProfileLayerID, const int _CheckLayerID,
                        int *_OnProfiles, int &_iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Check_LayerLineArcOnProfile)(void *_Board, const int _ProfileLayerID, const int _CheckLayerID,
                                                                 int *_OnProfiles, int &_iCount);
    vSDK_Check_LayerLineArcOnProfile vSDK_function= reinterpret_cast<vSDK_Check_LayerLineArcOnProfile>(m_vSdkDllLib->resolve("vSDK_Check_LayerLineArcOnProfile"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, _ProfileLayerID, _CheckLayerID, _OnProfiles, _iCount);
    }
    return result;
}

//层轮廓化
//VSDK_EXPORT int vSDK_Board_PcbLayer_GetLayerConter(Board _Board, const int _LayerID, void *_ResultConter);
int vSDK::vSDK_Board_PcbLayer_GetLayerConter(void *_Board, const int _LayerID, void *_ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_GetLayerConter)(void *_Board, const int _LayerID, void *_ResultConter);
    vSDK_Board_PcbLayer_GetLayerConter vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_GetLayerConter>(m_vSdkDllLib->resolve("vSDK_Board_PcbLayer_GetLayerConter"));
    if(vSDK_function)
    {
        result = vSDK_function(_Board, _LayerID, _ResultConter);
    }
    return result;
}

 //--------------------
 //创建筛选objs所用层数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYER_List(void* &_CALC_LAYER_List);
int vSDK::vSDK_Create_CALC_LAYER_List(void* &CALCLAYERList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYER_List)(void* &CALCLAYERList);
    vSDK_Create_CALC_LAYER_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYER_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_LAYER_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList);
    }
    return result;
}

 //删除筛选objs所用层数组
// VSDK_EXPORT int vSDK_Delete_CALC_LAYER_List(void* _CALC_LAYER_List);
int vSDK::vSDK_Delete_CALC_LAYER_List(void* CALCLAYERList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_LAYER_List)(void* CALCLAYERList);
    vSDK_Delete_CALC_LAYER_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYER_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_LAYER_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList);
    }
    return result;
}

 //清空筛选objs所用层数组
// VSDK_EXPORT int vSDK_CALC_LAYER_List_ClearData(void* _CALC_LAYER_List);
int vSDK::vSDK_CALC_LAYER_List_ClearData(void* CALCLAYERList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_List_ClearData)(void* CALCLAYERList);
    vSDK_CALC_LAYER_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_LAYER_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList);
    }
    return result;
}

 //筛选objs所用层数组中添加层ID
// VSDK_EXPORT int vSDK_CALC_LAYER_List_SetData(void* _CALC_LAYER_List, const int _iLayerID);
int vSDK::vSDK_CALC_LAYER_List_SetData(void* CALCLAYERList, const int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_List_SetData)(void* CALCLAYERList, const int ILayerID);
    vSDK_CALC_LAYER_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_LAYER_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_LAYER_List_GetCount(void* _CALC_LAYER_List, int &_iCount);
int vSDK::vSDK_CALC_LAYER_List_GetCount(void* CALCLAYERList, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_List_GetCount)(void* CALCLAYERList, int &iCount);
    vSDK_CALC_LAYER_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_LAYER_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList, iCount);
    }
    return result;
}

 //创建筛选objs所用PADTYPE数组
// VSDK_EXPORT int vSDK_Create_CALC_PADTYPE_List(void* &_CALC_PADTYPE_List);
int vSDK::vSDK_Create_CALC_PADTYPE_List(void* &CALCPADTYPEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PADTYPE_List)(void* &CALCPADTYPEList);
    vSDK_Create_CALC_PADTYPE_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PADTYPE_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_PADTYPE_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList);
    }
    return result;
}

 //删除筛选objs所用PADTYPE数组
// VSDK_EXPORT int vSDK_Delete_CALC_PADTYPE_List(void* _CALC_PADTYPE_List);
int vSDK::vSDK_Delete_CALC_PADTYPE_List(void* CALCPADTYPEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_PADTYPE_List)(void* CALCPADTYPEList);
    vSDK_Delete_CALC_PADTYPE_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PADTYPE_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_PADTYPE_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList);
    }
    return result;
}

 //清空筛选objs所用PADTYPE数组
// VSDK_EXPORT int vSDK_CALC_PADTYPE_List_ClearData(void* _CALC_PADTYPE_List);
int vSDK::vSDK_CALC_PADTYPE_List_ClearData(void* CALCPADTYPEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PADTYPE_List_ClearData)(void* CALCPADTYPEList);
    vSDK_CALC_PADTYPE_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_PADTYPE_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList);
    }
    return result;
}

 //筛选objs所用PADTYPE数组中添加数据
// VSDK_EXPORT int vSDK_CALC_PADTYPE_List_SetData(void* _CALC_PADTYPE_List, const int _iType, const int _iValue);
int vSDK::vSDK_CALC_PADTYPE_List_SetData(void* CALCPADTYPEList, const int IType, const int IValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PADTYPE_List_SetData)(void* CALCPADTYPEList, const int IType, const int IValue);
    vSDK_CALC_PADTYPE_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_PADTYPE_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList, IType, IValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PADTYPE_List_GetCount(void* _CALC_PADTYPE_List, int &_iCount);
int vSDK::vSDK_CALC_PADTYPE_List_GetCount(void* CALCPADTYPEList, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PADTYPE_List_GetCount)(void* CALCPADTYPEList, int &iCount);
    vSDK_CALC_PADTYPE_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_PADTYPE_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList, iCount);
    }
    return result;
}

 //创建筛选objs所用扩展参数数组
// VSDK_EXPORT int vSDK_Create_CALC_PARAMVALUE_List(void* &_CALC_PARAMVALUE_List);
int vSDK::vSDK_Create_CALC_PARAMVALUE_List(void* &CALCPARAMVALUEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PARAMVALUE_List)(void* &CALCPARAMVALUEList);
    vSDK_Create_CALC_PARAMVALUE_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PARAMVALUE_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_PARAMVALUE_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList);
    }
    return result;
}

 //删除筛选objs所用扩展参数数组
// VSDK_EXPORT int vSDK_Delete_CALC_PARAMVALUE_List(void* _CALC_PARAMVALUE_List);
int vSDK::vSDK_Delete_CALC_PARAMVALUE_List(void* CALCPARAMVALUEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_PARAMVALUE_List)(void* CALCPARAMVALUEList);
    vSDK_Delete_CALC_PARAMVALUE_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PARAMVALUE_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_PARAMVALUE_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList);
    }
    return result;
}

 //清空筛选objs所用扩展参数数组
// VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_ClearData(void* _CALC_PARAMVALUE_List);
int vSDK::vSDK_CALC_PARAMVALUE_List_ClearData(void* CALCPARAMVALUEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PARAMVALUE_List_ClearData)(void* CALCPARAMVALUEList);
    vSDK_CALC_PARAMVALUE_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_PARAMVALUE_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList);
    }
    return result;
}

 //筛选objs所用扩展参数数组中添加数据
// VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_SetData(void* _CALC_PARAMVALUE_List, const char* _cKey, const char* _cValue);
int vSDK::vSDK_CALC_PARAMVALUE_List_SetData(void* CALCPARAMVALUEList, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PARAMVALUE_List_SetData)(void* CALCPARAMVALUEList, const char* CKey, const char* CValue);
    vSDK_CALC_PARAMVALUE_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_PARAMVALUE_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_GetCount(void* _CALC_PARAMVALUE_List, int &_iCount);
int vSDK::vSDK_CALC_PARAMVALUE_List_GetCount(void* CALCPARAMVALUEList, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PARAMVALUE_List_GetCount)(void* CALCPARAMVALUEList, int &iCount);
    vSDK_CALC_PARAMVALUE_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_PARAMVALUE_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList, iCount);
    }
    return result;
}

 //创建筛选所用PART数组
// VSDK_EXPORT int vSDK_Create_CALC_PART_List(void* &_CALC_PART_List);
int vSDK::vSDK_Create_CALC_PART_List(void* &CALCPARTList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PART_List)(void* &CALCPARTList);
    vSDK_Create_CALC_PART_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PART_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_PART_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList);
    }
    return result;
}

 //删除计算所用PART数组
// VSDK_EXPORT int vSDK_Delete_CALC_PART_List(void* _CALC_PART_List);
int vSDK::vSDK_Delete_CALC_PART_List(void* CALCPARTList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_PART_List)(void* CALCPARTList);
    vSDK_Delete_CALC_PART_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PART_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_PART_List"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList);
    }
    return result;
}

 //清空计算所用PART数组
// VSDK_EXPORT int vSDK_CALC_PART_List_ClearData(void* _CALC_PART_List);
int vSDK::vSDK_CALC_PART_List_ClearData(void* CALCPARTList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_ClearData)(void* CALCPARTList);
    vSDK_CALC_PART_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_ClearData>(m_vSdkDllLib->resolve("vSDK_CALC_PART_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList);
    }
    return result;
}

 //计算所用PART数组设置大小
// VSDK_EXPORT int vSDK_CALC_PART_List_SetMaxPartID(void* _CALC_PART_List, const int _iMaxPartID);
int vSDK::vSDK_CALC_PART_List_SetMaxPartID(void* CALCPARTList, const int IMaxPartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_SetMaxPartID)(void* CALCPARTList, const int IMaxPartID);
    vSDK_CALC_PART_List_SetMaxPartID vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_SetMaxPartID>(m_vSdkDllLib->resolve("vSDK_CALC_PART_List_SetMaxPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, IMaxPartID);
    }
    return result;
}

 //计算所用PART数组中添加数据
 //1、先申请vSDK_Create_CALC_PART_List；2、设置vSDK_CALC_PART_List_SetMaxPartID
// VSDK_EXPORT int vSDK_CALC_PART_List_SetData(void* _CALC_PART_List, const int _iPartID, const int _iPartSide, const char* _cPartName, const double _dPartX, const double _dPartY, const double _dPartAngle);
int vSDK::vSDK_CALC_PART_List_SetData(void* CALCPARTList, const int IPartID, const int IPartSide, const char* CPartName, const double DPartX, const double DPartY, const double DPartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_SetData)(void* CALCPARTList, const int IPartID, const int IPartSide, const char* CPartName, const double DPartX, const double DPartY, const double DPartAngle);
    vSDK_CALC_PART_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_SetData>(m_vSdkDllLib->resolve("vSDK_CALC_PART_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, IPartID, IPartSide, CPartName, DPartX, DPartY, DPartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PART_List_GetCount(void* _CALC_PART_List, int &_iCount);
int vSDK::vSDK_CALC_PART_List_GetCount(void* CALCPARTList, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_GetCount)(void* CALCPARTList, int &iCount);
    vSDK_CALC_PART_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_GetCount>(m_vSdkDllLib->resolve("vSDK_CALC_PART_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, iCount);
    }
    return result;
}

 //创建记录计算结果数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void* &_LAYER_OBJTOOBJ_DIS_List);
int vSDK::vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void* &LAYEROBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List)(void* &LAYEROBJTOOBJDISList);
    vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List>(m_vSdkDllLib->resolve("vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(LAYEROBJTOOBJDISList);
    }
    return result;
}

 //删除记录计算结果数组
// VSDK_EXPORT int vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List(void* _LAYER_OBJTOOBJ_DIS_List);
int vSDK::vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List(void* LAYEROBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List)(void* LAYEROBJTOOBJDISList);
    vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List>(m_vSdkDllLib->resolve("vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(LAYEROBJTOOBJDISList);
    }
    return result;
}

 //根据下标获取数组中各个值
// VSDK_EXPORT int vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* _LAYER_OBJTOOBJ_DIS_List, const int _iIndex, int &_alayerid, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_blayerid, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
int vSDK::vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* LAYEROBJTOOBJDISList, const int IIndex, int &alayerid, int &aobj, double &axmindis, double &aymindis, int &blayerid, int &bobj, double &bxmindis, double &bymindis, double &dis)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex)(void* LAYEROBJTOOBJDISList, const int IIndex, int &alayerid, int &aobj, double &axmindis, double &aymindis, int &blayerid, int &bobj, double &bxmindis, double &bymindis, double &dis);
    vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex>(m_vSdkDllLib->resolve("vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(LAYEROBJTOOBJDISList, IIndex, alayerid, aobj, axmindis, aymindis, blayerid, bobj, bxmindis, bymindis, dis);
    }
    return result;
}

 //int* checkLayIDlistfrom, int* checkLayIDlistto: vSDK_Create_CALC_LAYER_List;
 //void* padTypefrom, void* padTypeto: vSDK_Create_CALC_PADTYPE_List;
 //void* objext_Typefrom,void* objext_Typeto: vSDK_Create_CALC_PARAMVALUE_List
 //void* partidsfrom,void* partidsto: vSDK_Create_CALC_PART_List
 //计算距离，返回满足的（_dMin <= value < _dMax）
 //void* _LAYER_OBJTOOBJ_DIS_List: vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(返回的结构_alayerid, aobj，_blayerid, bobj)
// VSDK_EXPORT int vSDK_Board_PcbLayer_ObjtoObj_Distance(Board _Board, int checkType, int* checkLayIDlistfrom, int checkLayIDNumfrom, int checkGroupfrom, void* padTypefrom, int padTypeNumfrom, void* partidsfrom, int partidsNumfrom, void* objext_Typefrom, int objext_TypeNumfrom, int* checkLayIDlistto, int checkLayIDNumto, int checkGroupto, void* padTypeto, int padTypeNumto, void* partidsto, int partidsNumto, void* objext_Typeto, int objext_TypeNumto, double minDis, double maxDis, int calcModal, int* _con1_SelectObjNum, int* _con2_SelectObjNum, void* _LAYER_OBJTOOBJ_DIS_List, int* _resultNum);
int vSDK::vSDK_Board_PcbLayer_ObjtoObj_Distance(void* Board, int CheckType, int* CheckLayIDlistfrom, int CheckLayIDNumfrom, int CheckGroupfrom, void* PadTypefrom, int PadTypeNumfrom, void* Partidsfrom, int PartidsNumfrom, void* ObjextTypefrom, int ObjextTypeNumfrom, int* CheckLayIDlistto, int CheckLayIDNumto, int CheckGroupto, void* PadTypeto, int PadTypeNumto, void* Partidsto, int PartidsNumto, void* ObjextTypeto, int ObjextTypeNumto, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_ObjtoObj_Distance)(void* Board, int CheckType, int* CheckLayIDlistfrom, int CheckLayIDNumfrom, int CheckGroupfrom, void* PadTypefrom, int PadTypeNumfrom, void* Partidsfrom, int PartidsNumfrom, void* ObjextTypefrom, int ObjextTypeNumfrom, int* CheckLayIDlistto, int CheckLayIDNumto, int CheckGroupto, void* PadTypeto, int PadTypeNumto, void* Partidsto, int PartidsNumto, void* ObjextTypeto, int ObjextTypeNumto, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum);
    vSDK_Board_PcbLayer_ObjtoObj_Distance vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_ObjtoObj_Distance>(m_vSdkDllLib->resolve("vSDK_Board_PcbLayer_ObjtoObj_Distance"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CheckType, CheckLayIDlistfrom, CheckLayIDNumfrom, CheckGroupfrom, PadTypefrom, PadTypeNumfrom, Partidsfrom, PartidsNumfrom, ObjextTypefrom, ObjextTypeNumfrom, CheckLayIDlistto, CheckLayIDNumto, CheckGroupto, PadTypeto, PadTypeNumto, Partidsto, PartidsNumto, ObjextTypeto, ObjextTypeNumto, MinDis, MaxDis, CalcModal, Con1SelectObjNum, Con2SelectObjNum, LAYEROBJTOOBJDISList, ResultNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(Board _Board, int checkType, const char* _cJsonStr, double minDis, double maxDis, int calcModal, int* _con1_SelectObjNum, int* _con2_SelectObjNum, void* _LAYER_OBJTOOBJ_DIS_List, int* _resultNum);
int vSDK::vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(void* Board, int CheckType, const char* CJsonStr, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson)(void* Board, int CheckType, const char* CJsonStr, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum);
    vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson>(m_vSdkDllLib->resolve("vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CheckType, CJsonStr, MinDis, MaxDis, CalcModal, Con1SelectObjNum, Con2SelectObjNum, LAYEROBJTOOBJDISList, ResultNum);
    }
    return result;
}

//----original file----vsdk_mfgmpnpkg_datas.h
 //关联新BOM或MFGMPN_COMPONENT_PNDATAS_Get_PN_Count为0时，初始化数据结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_InitDatas(Pcb _Pcb);
int vSDK::vSDK_MFGMPN_COMPONENT_InitDatas(void* Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_InitDatas)(void* Pcb);
    vSDK_MFGMPN_COMPONENT_InitDatas vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_InitDatas>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_InitDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb);
    }
    return result;
}

 //获取物料关联实物数据存储结构中物料的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(void* Pcb, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count)(void* Pcb, int &iCount);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, iCount);
    }
    return result;
}

 //根据序号获取对应的物料结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PNDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(void* Pcb, const int IIndex, void* &PNDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex)(void* Pcb, const int IIndex, void* &PNDATA);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, PNDATA);
    }
    return result;
}

 //根据物料名称获取对应的物料结构
 //const int _InBOM,传0：不在BOM，1：在BOM中
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(Pcb _Pcb, const char* _cPN_NAME, const int _InBOM, void* &_PNDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(void* Pcb, const char* CPNNAME, const int InBOM, void* &PNDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName)(void* Pcb, const char* CPNNAME, const int InBOM, void* &PNDATA);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CPNNAME, InBOM, PNDATA);
    }
    return result;
}

 //物料关联实物_COMP_INDEX，给物料设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* _BOMCOMP_PN_DATA, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* BOMCOMPPNDATA, const int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX)(void* BOMCOMPPNDATA, const int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, COMPINDEX);
    }
    return result;
}

 //给物料设置关联的实物名称
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME(void* _BOMCOMP_PN_DATA, const char* _cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME(void* BOMCOMPPNDATA, const char* CCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME)(void* BOMCOMPPNDATA, const char* CCOMPNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CCOMPNAME);
    }
    return result;
}

 //给主料设置关联的供应商料号，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME(void* _BOMCOMP_PN_DATA, const char* _cMPN_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME(void* BOMCOMPPNDATA, const char* CMPNNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME)(void* BOMCOMPPNDATA, const char* CMPNNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CMPNNAME);
    }
    return result;
}

 //给主料设置关联的供应商名称，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME(void* _BOMCOMP_PN_DATA, const char* _cMFG_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME(void* BOMCOMPPNDATA, const char* CMFGNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME)(void* BOMCOMPPNDATA, const char* CMFGNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CMFGNAME);
    }
    return result;
}

 //给主料设置关联的描述，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC(void* _BOMCOMP_PN_DATA, const char* _cDESC);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC(void* BOMCOMPPNDATA, const char* CDESC)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC)(void* BOMCOMPPNDATA, const char* CDESC);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CDESC);
    }
    return result;
}

 //给主料增加替代料，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN(void* _BOMCOMP_PN_DATA, const char* _cAlt_PN_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN(void* BOMCOMPPNDATA, const char* CAltPNNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN)(void* BOMCOMPPNDATA, const char* CAltPNNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CAltPNNAME);
    }
    return result;
}

 //获取物料基本参数值，从初始化等来
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* _BOMCOMP_PN_DATA, int &_iISBOM, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* BOMCOMPPNDATA, int &iISBOM, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor)(void* BOMCOMPPNDATA, int &iISBOM, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, iISBOM, cPNNAME, cMPNNAME, cMFGNAME, cDESC, COMPINDEX, cCOMPNAME);
    }
    return result;
}

 //给物料关联实物数据设置参数（Key-Value）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* _BOMCOMP_PN_DATA, const char* _cKey, const char* _cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* BOMCOMPPNDATA, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property)(void* BOMCOMPPNDATA, const char* CKey, const char* CValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount(void* _BOMCOMP_PN_DATA);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount(void* BOMCOMPPNDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount)(void* BOMCOMPPNDATA);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* BOMCOMPPNDATA, const int IIndex, char* &cKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex)(void* BOMCOMPPNDATA, const int IIndex, char* &cKey, char* &cValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, cKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* _BOMCOMP_PN_DATA, const char* _cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* BOMCOMPPNDATA, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey)(void* BOMCOMPPNDATA, const char* CKey, char* &cValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CKey, cValue);
    }
    return result;
}

 //物料关联的替代料
 //获取主物料关联的替代料数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* BOMCOMPPNDATA, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count)(void* BOMCOMPPNDATA, int &iCount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, iCount);
    }
    return result;
}

 //根据序号获取对应的替代料结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, void* &_AltPN);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* BOMCOMPPNDATA, const int IIndex, void* &AltPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex)(void* BOMCOMPPNDATA, const int IIndex, void* &AltPN);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, AltPN);
    }
    return result;
}

 //给替代料设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* _BOMCOMP_AltPN, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* BOMCOMPAltPN, const int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX)(void* BOMCOMPAltPN, const int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, COMPINDEX);
    }
    return result;
}

 //给替代料设置关联的实物名称
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME(void* _BOMCOMP_AltPN, const char* _cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME(void* BOMCOMPAltPN, const char* CCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME)(void* BOMCOMPAltPN, const char* CCOMPNAME);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CCOMPNAME);
    }
    return result;
}

 //给替代料设置关联的供应商料号，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME(void* _BOMCOMP_AltPN, const char* _cMPN_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME(void* BOMCOMPAltPN, const char* CMPNNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME)(void* BOMCOMPAltPN, const char* CMPNNAME);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CMPNNAME);
    }
    return result;
}

 //给替代料设置关联的供应商名称，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME(void* _BOMCOMP_AltPN, const char* _cMFG_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME(void* BOMCOMPAltPN, const char* CMFGNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME)(void* BOMCOMPAltPN, const char* CMFGNAME);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CMFGNAME);
    }
    return result;
}

 //给替代料设置关联的描述，获取客户库中替代料时使用
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC(void* _BOMCOMP_AltPN, const char* _cDESC);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC(void* BOMCOMPAltPN, const char* CDESC)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC)(void* BOMCOMPAltPN, const char* CDESC);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CDESC);
    }
    return result;
}

 //获取替代料基本参数值，从初始化等来
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* _BOMCOMP_AltPN, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* BOMCOMPAltPN, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor)(void* BOMCOMPAltPN, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME);
    vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, cPNNAME, cMPNNAME, cMFGNAME, cDESC, COMPINDEX, cCOMPNAME);
    }
    return result;
}

 //物料关联的元件序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* BOMCOMPPNDATA, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count)(void* BOMCOMPPNDATA, int &iCount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, iCount);
    }
    return result;
}

 //int &_PartIndex为PARTDATA结构中的序号，vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, int &_PartIndex);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* BOMCOMPPNDATA, const int IIndex, int &PartIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex)(void* BOMCOMPPNDATA, const int IIndex, int &PartIndex);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, PartIndex);
    }
    return result;
}

 //物料关联的外形名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* BOMCOMPPNDATA, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count)(void* BOMCOMPPNDATA, int &iCount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, iCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cShapeName);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* BOMCOMPPNDATA, const int IIndex, char* &cShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex)(void* BOMCOMPPNDATA, const int IIndex, char* &cShapeName);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, cShapeName);
    }
    return result;
}

 //--------
 //Part相关，偏移补偿都最终设置在元件上
 //获取关联实物结构中，元件的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PART_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PART_Count(void* Pcb, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PART_Count)(void* Pcb, int &iCount);
    vSDK_MFGMPN_COMPONENT_Get_PART_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PART_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PART_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, iCount);
    }
    return result;
}

 //根据序号获取对应的关联实物结构中元件结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PARTDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(void* Pcb, const int IIndex, void* &PARTDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex)(void* Pcb, const int IIndex, void* &PARTDATA);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, PARTDATA);
    }
    return result;
}

 //获取元件对应的元件编号和元件名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* _BOMCOMP_PART, int &PART_ID, char* &_cPART_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* BOMCOMPPART, int &PARTID, char* &cPARTNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor)(void* BOMCOMPPART, int &PARTID, char* &cPARTNAME);
    vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, PARTID, cPARTNAME);
    }
    return result;
}

 //给元件设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* BOMCOMPPART, const int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX)(void* BOMCOMPPART, const int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, COMPINDEX);
    }
    return result;
}

 //获取元件关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, int &_COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* BOMCOMPPART, int &COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX)(void* BOMCOMPPART, int &COMPINDEX);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, COMPINDEX);
    }
    return result;
}

 //给元件设置偏移量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* _BOMCOMP_PART, const double _OFFSET_X, const double _OFFSET_Y, const double _OFFSET_R);
int vSDK::vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* BOMCOMPPART, const double OFFSETX, const double OFFSETY, const double OFFSETR)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset)(void* BOMCOMPPART, const double OFFSETX, const double OFFSETY, const double OFFSETR);
    vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, OFFSETX, OFFSETY, OFFSETR);
    }
    return result;
}

 //获取元件的偏移量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* _BOMCOMP_PART, double &_OFFSET_X, double &_OFFSET_Y, double &_OFFSET_R);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* BOMCOMPPART, double &OFFSETX, double &OFFSETY, double &OFFSETR)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset)(void* BOMCOMPPART, double &OFFSETX, double &OFFSETY, double &OFFSETR);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, OFFSETX, OFFSETY, OFFSETR);
    }
    return result;
}

 //--------
 //MFG相关
 //根据供应商名称向物料关联实物数据存储结构中添加生成一个供应商结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Add_MFG(Pcb _Pcb, const char* _cMFG_NAME, void* &_BOMCOMP_MFG_DATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Add_MFG(void* Pcb, const char* CMFGNAME, void* &BOMCOMPMFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Add_MFG)(void* Pcb, const char* CMFGNAME, void* &BOMCOMPMFGDATA);
    vSDK_MFGMPN_COMPONENT_Add_MFG vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Add_MFG>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Add_MFG"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CMFGNAME, BOMCOMPMFGDATA);
    }
    return result;
}

 //获取物料关联实物数据存储结构中供应商的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFG_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFG_Count(void* Pcb, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFG_Count)(void* Pcb, int &iCount);
    vSDK_MFGMPN_COMPONENT_Get_MFG_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFG_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFG_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, iCount);
    }
    return result;
}

 //根据序号获取对应的供应商结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_MFGDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(void* Pcb, const int IIndex, void* &MFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex)(void* Pcb, const int IIndex, void* &MFGDATA);
    vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, MFGDATA);
    }
    return result;
}

 //根据供应商名称获取对应的供应商结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(Pcb _Pcb, const char* _cMFG_NAME, void* &_MFGDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(void* Pcb, const char* CMFGNAME, void* &MFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName)(void* Pcb, const char* CMFGNAME, void* &MFGDATA);
    vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CMFGNAME, MFGDATA);
    }
    return result;
}

 //设置供应商的别名（数据库中的主名）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME(void* _BOMCOMP_MFG_DATA, const char* _cALIAS_MFG_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME(void* BOMCOMPMFGDATA, const char* CALIASMFGNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME)(void* BOMCOMPMFGDATA, const char* CALIASMFGNAME);
    vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPMFGDATA, CALIASMFGNAME);
    }
    return result;
}

 //获取供应商对应的供应商名称和供应商别名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* _BOMCOMP_MFG_DATA, int &_iMFG_ID, char* &_cMFG_NAME, char* &_cALIAS_MFG_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* BOMCOMPMFGDATA, int &iMFGID, char* &cMFGNAME, char* &cALIASMFGNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor)(void* BOMCOMPMFGDATA, int &iMFGID, char* &cMFGNAME, char* &cALIASMFGNAME);
    vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPMFGDATA, iMFGID, cMFGNAME, cALIASMFGNAME);
    }
    return result;
}

 //--------
 //Component相关
 //根据实物名称向物料关联实物数据存储结构中添加生成一个实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Add_COMP(Pcb _Pcb, const char* _cCOMP_NAME, int &_COMP_INDEX, void* &_BOMCOMP_COMP_DATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Add_COMP(void* Pcb, const char* CCOMPNAME, int &COMPINDEX, void* &BOMCOMPCOMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Add_COMP)(void* Pcb, const char* CCOMPNAME, int &COMPINDEX, void* &BOMCOMPCOMPDATA);
    vSDK_MFGMPN_COMPONENT_Add_COMP vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Add_COMP>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Add_COMP"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CCOMPNAME, COMPINDEX, BOMCOMPCOMPDATA);
    }
    return result;
}

 //获取物料关联实物数据存储结构中实物的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMP_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMP_Count(void* Pcb, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMP_Count)(void* Pcb, int &iCount);
    vSDK_MFGMPN_COMPONENT_Get_COMP_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMP_Count>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMP_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, iCount);
    }
    return result;
}

 //根据序号获取对应的实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_COMPDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(void* Pcb, const int IIndex, void* &COMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex)(void* Pcb, const int IIndex, void* &COMPDATA);
    vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, COMPDATA);
    }
    return result;
}

 //根据实物名称获取对应的实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(Pcb _Pcb, const char* _cCOMP_NAME, void* &_COMPDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(void* Pcb, const char* CCOMPNAME, void* &COMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName)(void* Pcb, const char* CCOMPNAME, void* &COMPDATA);
    vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CCOMPNAME, COMPDATA);
    }
    return result;
}

 //给实物结构设置基本数据
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* _BOMCOMP_COMP_DATA, const char* _cPKG_AliasName, const int _PIN_COUNT, const double _PITCH, const double _PKG_LENGTH, const double _PKG_WIDTH, const double _PKG_HEIGHT);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* BOMCOMPCOMPDATA, const char* CPKGAliasName, const int PINCOUNT, const double PITCH, const double PKGLENGTH, const double PKGWIDTH, const double PKGHEIGHT)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData)(void* BOMCOMPCOMPDATA, const char* CPKGAliasName, const int PINCOUNT, const double PITCH, const double PKGLENGTH, const double PKGWIDTH, const double PKGHEIGHT);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CPKGAliasName, PINCOUNT, PITCH, PKGLENGTH, PKGWIDTH, PKGHEIGHT);
    }
    return result;
}

 //给实物结构设置COMPTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPTYPE_ID, const char* _cCOMPTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* BOMCOMPCOMPDATA, const int COMPTYPEID, const char* CCOMPTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE)(void* BOMCOMPCOMPDATA, const int COMPTYPEID, const char* CCOMPTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPTYPEID, CCOMPTYPENAME);
    }
    return result;
}

 //给实物结构设置COMPSUBTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPSUBTYPE_ID, const char* _cCOMPSUBTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* BOMCOMPCOMPDATA, const int COMPSUBTYPEID, const char* CCOMPSUBTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE)(void* BOMCOMPCOMPDATA, const int COMPSUBTYPEID, const char* CCOMPSUBTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPSUBTYPEID, CCOMPSUBTYPENAME);
    }
    return result;
}

 //给实物结构设置图形数据（加密字符串）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA(void* _BOMCOMP_COMP_DATA, const char* _cGRAPHICS_OUTLINE, const char* _cGRAPHICS_PINS, const char* _cGRAPHICS_POLARITY);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA(void* BOMCOMPCOMPDATA, const char* CGRAPHICSOUTLINE, const char* CGRAPHICSPINS, const char* CGRAPHICSPOLARITY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA)(void* BOMCOMPCOMPDATA, const char* CGRAPHICSOUTLINE, const char* CGRAPHICSPINS, const char* CGRAPHICSPOLARITY);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CGRAPHICSOUTLINE, CGRAPHICSPINS, CGRAPHICSPOLARITY);
    }
    return result;
}

 //给实物结构设置参数（Key-Value）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property(void* _BOMCOMP_COMP_DATA, const char* _cKey, const char* _cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property(void* BOMCOMPCOMPDATA, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property)(void* BOMCOMPCOMPDATA, const char* CKey, const char* CValue);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CKey, CValue);
    }
    return result;
}

 //------
 //从实物结构获取基本数据
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* _BOMCOMP_COMP_DATA, char* &_cPKG_AliasName, int &_PIN_COUNT, double &_PITCH, double &_PKG_LENGTH, double &_PKG_WIDTH, double &_PKG_HEIGHT);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* BOMCOMPCOMPDATA, char* &cPKGAliasName, int &PINCOUNT, double &PITCH, double &PKGLENGTH, double &PKGWIDTH, double &PKGHEIGHT)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData)(void* BOMCOMPCOMPDATA, char* &cPKGAliasName, int &PINCOUNT, double &PITCH, double &PKGLENGTH, double &PKGWIDTH, double &PKGHEIGHT);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, cPKGAliasName, PINCOUNT, PITCH, PKGLENGTH, PKGWIDTH, PKGHEIGHT);
    }
    return result;
}

 //从实物结构获取COMPTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPTYPE_ID, char* &_cCOMPTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* BOMCOMPCOMPDATA, int &COMPTYPEID, char* &cCOMPTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE)(void* BOMCOMPCOMPDATA, int &COMPTYPEID, char* &cCOMPTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPTYPEID, cCOMPTYPENAME);
    }
    return result;
}

 //从实物结构获取COMPSUBTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPSUBTYPE_ID, char* &_cCOMPSUBTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* BOMCOMPCOMPDATA, int &COMPSUBTYPEID, char* &cCOMPSUBTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE)(void* BOMCOMPCOMPDATA, int &COMPSUBTYPEID, char* &cCOMPSUBTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPSUBTYPEID, cCOMPSUBTYPENAME);
    }
    return result;
}

 //从实物结构获取图形数据（加密字符串）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* _BOMCOMP_COMP_DATA, char* &_cGRAPHICS_OUTLINE, char* &_cGRAPHICS_PINS, char* &_cGRAPHICS_POLARITY);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* BOMCOMPCOMPDATA, char* &cGRAPHICSOUTLINE, char* &cGRAPHICSPINS, char* &cGRAPHICSPOLARITY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA)(void* BOMCOMPCOMPDATA, char* &cGRAPHICSOUTLINE, char* &cGRAPHICSPINS, char* &cGRAPHICSPOLARITY);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, cGRAPHICSOUTLINE, cGRAPHICSPINS, cGRAPHICSPOLARITY);
    }
    return result;
}

 //从实物结构获取参数数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* _BOMCOMP_COMP_DATA, int &_PropertyCount);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* BOMCOMPCOMPDATA, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount)(void* BOMCOMPCOMPDATA, int &PropertyCount);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, PropertyCount);
    }
    return result;
}

 //根据序号从实物结构获取对应的参数（Key-Value）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* _BOMCOMP_COMP_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* BOMCOMPCOMPDATA, const int IIndex, char* &cKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex)(void* BOMCOMPCOMPDATA, const int IIndex, char* &cKey, char* &cValue);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, IIndex, cKey, cValue);
    }
    return result;
}

 //根据参数Key从实物结构获取对应的参数值Value
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* _BOMCOMP_COMP_DATA, const char* _cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* BOMCOMPCOMPDATA, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey)(void* BOMCOMPCOMPDATA, const char* CKey, char* &cValue);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey>(m_vSdkDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CKey, cValue);
    }
    return result;
}

 //------
// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void* &baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByCircle)(double X, double Y, double Diameter, bool PositiveNegative, void* &baseshape);
    vSDK_BaseShape_CreateShapeByCircle vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByCircle>(m_vSdkDllLib->resolve("vSDK_BaseShape_CreateShapeByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(X, Y, Diameter, PositiveNegative, baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByRectangle)(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &baseshape);
    vSDK_BaseShape_CreateShapeByRectangle vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByRectangle>(m_vSdkDllLib->resolve("vSDK_BaseShape_CreateShapeByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Length, Width, PositiveNegative, baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByLine)(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &baseshape);
    vSDK_BaseShape_CreateShapeByLine vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByLine>(m_vSdkDllLib->resolve("vSDK_BaseShape_CreateShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineWidth, PositiveNegative, baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByArc)(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &baseshape);
    vSDK_BaseShape_CreateShapeByArc vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByArc>(m_vSdkDllLib->resolve("vSDK_BaseShape_CreateShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Radius, StartAngle, AngleRotate, LineWidth, PositiveNegative, baseshape);
    }
    return result;
}

 //vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByPolygon(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, void* &baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByPolygon)(void* ArcOrPoints, int Count, bool PositiveNegative, void* &baseshape);
    vSDK_BaseShape_CreateShapeByPolygon vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByPolygon>(m_vSdkDllLib->resolve("vSDK_BaseShape_CreateShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count, PositiveNegative, baseshape);
    }
    return result;
}

 //------
 //实物扩展图形数据
 //清空整个数据扩展图形数据
// VSDK_EXPORT int vSDK_ComponentsShapes_ClearData(Pcb _Pcb);
int vSDK::vSDK_ComponentsShapes_ClearData(void* Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_ClearData)(void* Pcb);
    vSDK_ComponentsShapes_ClearData vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_ClearData>(m_vSdkDllLib->resolve("vSDK_ComponentsShapes_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb);
    }
    return result;
}

 //添加个实物图形存储结构
// VSDK_EXPORT int vSDK_ComponentsShapes_AddCompShape(Pcb _Pcb, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_AddCompShape(void* Pcb, void* &BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_AddCompShape)(void* Pcb, void* &BodyPinsShapes);
    vSDK_ComponentsShapes_AddCompShape vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_AddCompShape>(m_vSdkDllLib->resolve("vSDK_ComponentsShapes_AddCompShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BodyPinsShapes);
    }
    return result;
}

 //根据序号获取实物图形存储结构
// VSDK_EXPORT int vSDK_ComponentsShapes_GetCompShape(Pcb _Pcb, const int _iIndex, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_GetCompShape(void* Pcb, const int IIndex, void* &BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_GetCompShape)(void* Pcb, const int IIndex, void* &BodyPinsShapes);
    vSDK_ComponentsShapes_GetCompShape vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_GetCompShape>(m_vSdkDllLib->resolve("vSDK_ComponentsShapes_GetCompShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, BodyPinsShapes);
    }
    return result;
}

 //根据_iPartMaxID创建元件对应的扩展实物图形数据
// VSDK_EXPORT int vSDK_ComponentsShapes_CreatePartCompByPartMaxID(Pcb _Pcb, const int _iPartMaxID);
int vSDK::vSDK_ComponentsShapes_CreatePartCompByPartMaxID(void* Pcb, const int IPartMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_CreatePartCompByPartMaxID)(void* Pcb, const int IPartMaxID);
    vSDK_ComponentsShapes_CreatePartCompByPartMaxID vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_CreatePartCompByPartMaxID>(m_vSdkDllLib->resolve("vSDK_ComponentsShapes_CreatePartCompByPartMaxID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IPartMaxID);
    }
    return result;
}

 //根据PartID获取对应的实物图形存储结构,需先调用ComponentsShapes_CreatePartCompByPartMaxID
// VSDK_EXPORT int vSDK_ComponentsShapes_GetPartCompShapeByPartID(Pcb _Pcb, const int _iPartID, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_GetPartCompShapeByPartID(void* Pcb, const int IPartID, void* &BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_GetPartCompShapeByPartID)(void* Pcb, const int IPartID, void* &BodyPinsShapes);
    vSDK_ComponentsShapes_GetPartCompShapeByPartID vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_GetPartCompShapeByPartID>(m_vSdkDllLib->resolve("vSDK_ComponentsShapes_GetPartCompShapeByPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IPartID, BodyPinsShapes);
    }
    return result;
}

 //当前实物图形存储结构清空数据
// VSDK_EXPORT int vSDK_ComponentShape_ClearData(void* _BodyPinsShapes);
int vSDK::vSDK_ComponentShape_ClearData(void* BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_ClearData)(void* BodyPinsShapes);
    vSDK_ComponentShape_ClearData vSDK_function= reinterpret_cast<vSDK_ComponentShape_ClearData>(m_vSdkDllLib->resolve("vSDK_ComponentShape_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes);
    }
    return result;
}

 //给实物图形存储结构中添加Outline（只有一个）
// VSDK_EXPORT int vSDK_ComponentShape_SetOutline(void* _BodyPinsShapes, void* _base_shape);
int vSDK::vSDK_ComponentShape_SetOutline(void* BodyPinsShapes, void* Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetOutline)(void* BodyPinsShapes, void* Baseshape);
    vSDK_ComponentShape_SetOutline vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetOutline>(m_vSdkDllLib->resolve("vSDK_ComponentShape_SetOutline"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, Baseshape);
    }
    return result;
}

 //给实物图形存储结构中添加Bodys（可能有多个，3维的，不同高度区间不同图形）
// VSDK_EXPORT int vSDK_ComponentShape_SetBodys(void* _BodyPinsShapes, void* _base_shape);
int vSDK::vSDK_ComponentShape_SetBodys(void* BodyPinsShapes, void* Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetBodys)(void* BodyPinsShapes, void* Baseshape);
    vSDK_ComponentShape_SetBodys vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetBodys>(m_vSdkDllLib->resolve("vSDK_ComponentShape_SetBodys"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, Baseshape);
    }
    return result;
}

 //给实物图形存储结构中添加引脚，_iPinMaxID最大的引脚ID
// VSDK_EXPORT int vSDK_ComponentShape_CreatePinByPinMaxID(void* _BodyPinsShapes, const int _iPinMaxID);
int vSDK::vSDK_ComponentShape_CreatePinByPinMaxID(void* BodyPinsShapes, const int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_CreatePinByPinMaxID)(void* BodyPinsShapes, const int IPinMaxID);
    vSDK_ComponentShape_CreatePinByPinMaxID vSDK_function= reinterpret_cast<vSDK_ComponentShape_CreatePinByPinMaxID>(m_vSdkDllLib->resolve("vSDK_ComponentShape_CreatePinByPinMaxID"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinMaxID);
    }
    return result;
}

 //根据引脚ID给对应的引脚添加引脚图形数据
// VSDK_EXPORT int vSDK_ComponentShape_SetPinShape(void* _BodyPinsShapes, const int _iPinID, void* _base_shape);
int vSDK::vSDK_ComponentShape_SetPinShape(void* BodyPinsShapes, const int IPinID, void* Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinShape)(void* BodyPinsShapes, const int IPinID, void* Baseshape);
    vSDK_ComponentShape_SetPinShape vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinShape>(m_vSdkDllLib->resolve("vSDK_ComponentShape_SetPinShape"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ComponentShape_SetPinData(void* _BodyPinsShapes, const int _iPinID, char* _cPinName, char* _cPinNumber, double dPinX, double dPinY, double dPinAngle, char* _cPinType, char* _cPinAttribute, char* _cPinModel);
int vSDK::vSDK_ComponentShape_SetPinData(void* BodyPinsShapes, const int IPinID, char* CPinName, char* CPinNumber, double DPinX, double DPinY, double DPinAngle, char* CPinType, char* CPinAttribute, char* CPinModel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinData)(void* BodyPinsShapes, const int IPinID, char* CPinName, char* CPinNumber, double DPinX, double DPinY, double DPinAngle, char* CPinType, char* CPinAttribute, char* CPinModel);
    vSDK_ComponentShape_SetPinData vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinData>(m_vSdkDllLib->resolve("vSDK_ComponentShape_SetPinData"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, CPinName, CPinNumber, DPinX, DPinY, DPinAngle, CPinType, CPinAttribute, CPinModel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ComponentShape_SetPinKayValues(void* _BodyPinsShapes, const int _iPinID, char* _cKey, char* _cValue);
int vSDK::vSDK_ComponentShape_SetPinKayValues(void* BodyPinsShapes, const int IPinID, char* CKey, char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinKayValues)(void* BodyPinsShapes, const int IPinID, char* CKey, char* CValue);
    vSDK_ComponentShape_SetPinKayValues vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinKayValues>(m_vSdkDllLib->resolve("vSDK_ComponentShape_SetPinKayValues"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, CKey, CValue);
    }
    return result;
}

//----original file----vsdk_net.h
//Net相关
 //设置Net的NetName(网络名称)
// VSDK_EXPORT int vSDK_Net_SetNetName(Net _Net, const char* NetName);
int vSDK::vSDK_Net_SetNetName(void* Net, const char* NetName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_SetNetName)(void* Net, const char* NetName);
    vSDK_Net_SetNetName vSDK_function= reinterpret_cast<vSDK_Net_SetNetName>(m_vSdkDllLib->resolve("vSDK_Net_SetNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetName);
    }
    return result;
}

 //获取Net的NetName(网络名称)
// VSDK_EXPORT int vSDK_Net_GetNetName(Net _Net, char* &NetName);
int vSDK::vSDK_Net_GetNetName(void* Net, char* &NetName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetName)(void* Net, char* &NetName);
    vSDK_Net_GetNetName vSDK_function= reinterpret_cast<vSDK_Net_GetNetName>(m_vSdkDllLib->resolve("vSDK_Net_GetNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_SetNetID(Net _Net, const int NetId);
int vSDK::vSDK_Net_SetNetID(void* Net, const int NetId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_SetNetID)(void* Net, const int NetId);
    vSDK_Net_SetNetID vSDK_function= reinterpret_cast<vSDK_Net_SetNetID>(m_vSdkDllLib->resolve("vSDK_Net_SetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetNetID(Net _Net, int &NetId);
int vSDK::vSDK_Net_GetNetID(void* Net, int &NetId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetID)(void* Net, int &NetId);
    vSDK_Net_GetNetID vSDK_function= reinterpret_cast<vSDK_Net_GetNetID>(m_vSdkDllLib->resolve("vSDK_Net_GetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddPartPinID(Net _Net, const int _iPartID, const int _iPinID, const int _iTestpoint);
int vSDK::vSDK_Net_AddPartPinID(void* Net, const int IPartID, const int IPinID, const int ITestpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddPartPinID)(void* Net, const int IPartID, const int IPinID, const int ITestpoint);
    vSDK_Net_AddPartPinID vSDK_function= reinterpret_cast<vSDK_Net_AddPartPinID>(m_vSdkDllLib->resolve("vSDK_Net_AddPartPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IPartID, IPinID, ITestpoint);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddViaID(Net _Net, const int _iViaID);
int vSDK::vSDK_Net_AddViaID(void* Net, const int IViaID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddViaID)(void* Net, const int IViaID);
    vSDK_Net_AddViaID vSDK_function= reinterpret_cast<vSDK_Net_AddViaID>(m_vSdkDllLib->resolve("vSDK_Net_AddViaID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IViaID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddLayerObjectID(Net _Net, const int _iLayerID, const int _iObjectID);
int vSDK::vSDK_Net_AddLayerObjectID(void* Net, const int ILayerID, const int IObjectID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddLayerObjectID)(void* Net, const int ILayerID, const int IObjectID);
    vSDK_Net_AddLayerObjectID vSDK_function= reinterpret_cast<vSDK_Net_AddLayerObjectID>(m_vSdkDllLib->resolve("vSDK_Net_AddLayerObjectID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, ILayerID, IObjectID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_PinDatasCount(Net _Net, int &PinDatasCount);
int vSDK::vSDK_Net_PinDatasCount(void* Net, int &PinDatasCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_PinDatasCount)(void* Net, int &PinDatasCount);
    vSDK_Net_PinDatasCount vSDK_function= reinterpret_cast<vSDK_Net_PinDatasCount>(m_vSdkDllLib->resolve("vSDK_Net_PinDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, PinDatasCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_ViaDatasCount(Net _Net, int &ViaDatasCount);
int vSDK::vSDK_Net_ViaDatasCount(void* Net, int &ViaDatasCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_ViaDatasCount)(void* Net, int &ViaDatasCount);
    vSDK_Net_ViaDatasCount vSDK_function= reinterpret_cast<vSDK_Net_ViaDatasCount>(m_vSdkDllLib->resolve("vSDK_Net_ViaDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, ViaDatasCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_LayerObjectsCount(Net _Net, int &LayerObjectsCount);
int vSDK::vSDK_Net_LayerObjectsCount(void* Net, int &LayerObjectsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_LayerObjectsCount)(void* Net, int &LayerObjectsCount);
    vSDK_Net_LayerObjectsCount vSDK_function= reinterpret_cast<vSDK_Net_LayerObjectsCount>(m_vSdkDllLib->resolve("vSDK_Net_LayerObjectsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, LayerObjectsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetPartPinIDByIndex(Net _Net, const int _iIndex, int &_iPartID, int &_iPinID, int &_iTestpoint);
int vSDK::vSDK_Net_GetPartPinIDByIndex(void* Net, const int IIndex, int &iPartID, int &iPinID, int &iTestpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPartPinIDByIndex)(void* Net, const int IIndex, int &iPartID, int &iPinID, int &iTestpoint);
    vSDK_Net_GetPartPinIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetPartPinIDByIndex>(m_vSdkDllLib->resolve("vSDK_Net_GetPartPinIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, iPartID, iPinID, iTestpoint);
    }
    return result;
}

 //int &_iViaID;（vSDK_Board_AddVia）Via对应的下标+1
// VSDK_EXPORT int vSDK_Net_GetViaIDByIndex(Net _Net, const int _iIndex, int &_iViaID);
int vSDK::vSDK_Net_GetViaIDByIndex(void* Net, const int IIndex, int &iViaID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetViaIDByIndex)(void* Net, const int IIndex, int &iViaID);
    vSDK_Net_GetViaIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetViaIDByIndex>(m_vSdkDllLib->resolve("vSDK_Net_GetViaIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, iViaID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetLayerObjectIDByIndex(Net _Net, const int _iIndex, int &_iLayerID, int &_iObjectID);
int vSDK::vSDK_Net_GetLayerObjectIDByIndex(void* Net, const int IIndex, int &iLayerID, int &iObjectID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetLayerObjectIDByIndex)(void* Net, const int IIndex, int &iLayerID, int &iObjectID);
    vSDK_Net_GetLayerObjectIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetLayerObjectIDByIndex>(m_vSdkDllLib->resolve("vSDK_Net_GetLayerObjectIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, iLayerID, iObjectID);
    }
    return result;
}

 //给网络添加附加属性Key和值
// VSDK_EXPORT int vSDK_Net_AddProperty(Net _Net, const char* ckey, const char* cvalue);
int vSDK::vSDK_Net_AddProperty(void* Net, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddProperty)(void* Net, const char* Ckey, const char* Cvalue);
    vSDK_Net_AddProperty vSDK_function= reinterpret_cast<vSDK_Net_AddProperty>(m_vSdkDllLib->resolve("vSDK_Net_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Ckey, Cvalue);
    }
    return result;
}

 //查找获取网络附加属性Key所对用的值
// VSDK_EXPORT int vSDK_Net_FindPropertyVal(Net _Net, const char* ckey, char* &cvalue);
int vSDK::vSDK_Net_FindPropertyVal(void* Net, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_FindPropertyVal)(void* Net, const char* Ckey, char* &cvalue);
    vSDK_Net_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Net_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Net_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Ckey, cvalue);
    }
    return result;
}

 //获取网络附加属性的数量
// VSDK_EXPORT int vSDK_Net_GetPropertyCount(Net _Net, int &_PropertyCount);
int vSDK::vSDK_Net_GetPropertyCount(void* Net, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPropertyCount)(void* Net, int &PropertyCount);
    vSDK_Net_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Net_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Net_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, PropertyCount);
    }
    return result;
}

 //根据序号（0~n），获取网络附加属性对应的Key和值
// VSDK_EXPORT int vSDK_Net_GetPropertyByIndex(Net _Net, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Net_GetPropertyByIndex(void* Net, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPropertyByIndex)(void* Net, int Index, char* &ckey, char* &cvalue);
    vSDK_Net_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Net_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Index, ckey, cvalue);
    }
    return result;
}

 //获取网络的信息
// VSDK_EXPORT int vSDK_Net_GetNetData(Net _Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount);
int vSDK::vSDK_Net_GetNetData(void* Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetData)(void* Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount);
    vSDK_Net_GetNetData vSDK_function= reinterpret_cast<vSDK_Net_GetNetData>(m_vSdkDllLib->resolve("vSDK_Net_GetNetData"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId, NetName, PinDatasCount, ViaDatasCount, LayerObjectsCount);
    }
    return result;
}

//----original file----vsdk_package.h
//Package相关
// VSDK_EXPORT int vSDK_Package_SetPackageName(Package _Package, const char* PackageName);
int vSDK::vSDK_Package_SetPackageName(void* Package, const char* PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetPackageName)(void* Package, const char* PackageName);
    vSDK_Package_SetPackageName vSDK_function= reinterpret_cast<vSDK_Package_SetPackageName>(m_vSdkDllLib->resolve("vSDK_Package_SetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageName(Package _Package, char* &PackageName);
int vSDK::vSDK_Package_GetPackageName(void* Package, char* &PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageName)(void* Package, char* &PackageName);
    vSDK_Package_GetPackageName vSDK_function= reinterpret_cast<vSDK_Package_GetPackageName>(m_vSdkDllLib->resolve("vSDK_Package_GetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_SetCadShapeName(Package _Package, const char* PackageName);
int vSDK::vSDK_Package_SetCadShapeName(void* Package, const char* PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetCadShapeName)(void* Package, const char* PackageName);
    vSDK_Package_SetCadShapeName vSDK_function= reinterpret_cast<vSDK_Package_SetCadShapeName>(m_vSdkDllLib->resolve("vSDK_Package_SetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetCadShapeName(Package _Package, char* &PackageName);
int vSDK::vSDK_Package_GetCadShapeName(void* Package, char* &PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetCadShapeName)(void* Package, char* &PackageName);
    vSDK_Package_GetCadShapeName vSDK_function= reinterpret_cast<vSDK_Package_GetCadShapeName>(m_vSdkDllLib->resolve("vSDK_Package_GetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_SetPackageID(Package _Package, const int PackageId);
int vSDK::vSDK_Package_SetPackageID(void* Package, const int PackageId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetPackageID)(void* Package, const int PackageId);
    vSDK_Package_SetPackageID vSDK_function= reinterpret_cast<vSDK_Package_SetPackageID>(m_vSdkDllLib->resolve("vSDK_Package_SetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageID(Package _Package, int &PackageId);
int vSDK::vSDK_Package_GetPackageID(void* Package, int &PackageId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageID)(void* Package, int &PackageId);
    vSDK_Package_GetPackageID vSDK_function= reinterpret_cast<vSDK_Package_GetPackageID>(m_vSdkDllLib->resolve("vSDK_Package_GetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_SetBound(Package _Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax);
int vSDK::vSDK_Package_SetBound(void* Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetBound)(void* Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax);
    vSDK_Package_SetBound vSDK_function= reinterpret_cast<vSDK_Package_SetBound>(m_vSdkDllLib->resolve("vSDK_Package_SetBound"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, BoundXMin, BoundYMin, BoundXMax, BoundYMax);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetBound(Package _Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax);
int vSDK::vSDK_Package_GetBound(void* Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetBound)(void* Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax);
    vSDK_Package_GetBound vSDK_function= reinterpret_cast<vSDK_Package_GetBound>(m_vSdkDllLib->resolve("vSDK_Package_GetBound"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, BoundXMin, BoundYMin, BoundXMax, BoundYMax);
    }
    return result;
}

 //给封装添加附加属性Key和值
// VSDK_EXPORT int vSDK_Package_AddProperty(Package _Package, const char* ckey, const char* cvalue);
int vSDK::vSDK_Package_AddProperty(void* Package, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddProperty)(void* Package, const char* Ckey, const char* Cvalue);
    vSDK_Package_AddProperty vSDK_function= reinterpret_cast<vSDK_Package_AddProperty>(m_vSdkDllLib->resolve("vSDK_Package_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Ckey, Cvalue);
    }
    return result;
}

 //查找获取封装附加属性Key所对用的值
// VSDK_EXPORT int vSDK_Package_FindPropertyVal(Package _Package, const char* ckey, char* &cvalue);
int vSDK::vSDK_Package_FindPropertyVal(void* Package, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_FindPropertyVal)(void* Package, const char* Ckey, char* &cvalue);
    vSDK_Package_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Package_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Package_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Ckey, cvalue);
    }
    return result;
}

 //获取封装附加属性的数量
// VSDK_EXPORT int vSDK_Package_GetPropertyCount(Package _Package, int &_PropertyCount);
int vSDK::vSDK_Package_GetPropertyCount(void* Package, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPropertyCount)(void* Package, int &PropertyCount);
    vSDK_Package_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Package_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Package_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PropertyCount);
    }
    return result;
}

 //根据序号（0~n），获取封装附加属性对应的Key和值
// VSDK_EXPORT int vSDK_Package_GetPropertyByIndex(Package _Package, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Package_GetPropertyByIndex(void* Package, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPropertyByIndex)(void* Package, int Index, char* &ckey, char* &cvalue);
    vSDK_Package_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Package_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, ckey, cvalue);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackagePin(Package _Package, Pin &_Pin);
int vSDK::vSDK_Package_AddPackagePin(void* Package, void* &Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePin)(void* Package, void* &Pin);
    vSDK_Package_AddPackagePin vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePin>(m_vSdkDllLib->resolve("vSDK_Package_AddPackagePin"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Pin);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_AddPackagePin2(Package _Package, const int PinID, const char* PinName, Pin &_Pin);
int vSDK::vSDK_Package_AddPackagePin2(void* Package, const int PinID, const char* PinName, void* &Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePin2)(void* Package, const int PinID, const char* PinName, void* &Pin);
    vSDK_Package_AddPackagePin2 vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePin2>(m_vSdkDllLib->resolve("vSDK_Package_AddPackagePin2"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinID, PinName, Pin);
    }
    return result;
}

 //获取封装最大的PINID
// VSDK_EXPORT int vSDK_Package_GetPackageMaxPinID(Package _Package, int &_iMaxPinID);
int vSDK::vSDK_Package_GetPackageMaxPinID(void* Package, int &iMaxPinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageMaxPinID)(void* Package, int &iMaxPinID);
    vSDK_Package_GetPackageMaxPinID vSDK_function= reinterpret_cast<vSDK_Package_GetPackageMaxPinID>(m_vSdkDllLib->resolve("vSDK_Package_GetPackageMaxPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, iMaxPinID);
    }
    return result;
}

 //获取封装的引脚数量
// VSDK_EXPORT int vSDK_Package_GetPackagePinListCount(Package _Package, int &_PinCount);
int vSDK::vSDK_Package_GetPackagePinListCount(void* Package, int &PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinListCount)(void* Package, int &PinCount);
    vSDK_Package_GetPackagePinListCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinListCount>(m_vSdkDllLib->resolve("vSDK_Package_GetPackagePinListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的引脚Pin
// VSDK_EXPORT int vSDK_Package_GetPackagePinByIndex(Package _Package, int _PinIndex, Pin &_Pin);
int vSDK::vSDK_Package_GetPackagePinByIndex(void* Package, int PinIndex, void* &Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinByIndex)(void* Package, int PinIndex, void* &Pin);
    vSDK_Package_GetPackagePinByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinByIndex>(m_vSdkDllLib->resolve("vSDK_Package_GetPackagePinByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinIndex, Pin);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackageLayerShape(Package _Package, const char* LayerName, LayerShape &_LayerShape);
int vSDK::vSDK_Package_AddPackageLayerShape(void* Package, const char* LayerName, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackageLayerShape)(void* Package, const char* LayerName, void* &LayerShape);
    vSDK_Package_AddPackageLayerShape vSDK_function= reinterpret_cast<vSDK_Package_AddPackageLayerShape>(m_vSdkDllLib->resolve("vSDK_Package_AddPackageLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, LayerName, LayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeCount(Package _Package, int &_LayerShapeCount);
int vSDK::vSDK_Package_GetPackageLayerShapeCount(void* Package, int &LayerShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageLayerShapeCount)(void* Package, int &LayerShapeCount);
    vSDK_Package_GetPackageLayerShapeCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackageLayerShapeCount>(m_vSdkDllLib->resolve("vSDK_Package_GetPackageLayerShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, LayerShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的LayerShape
// VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeByIndex(Package _Package, int _Index, LayerShape &_LayerShape);
int vSDK::vSDK_Package_GetPackageLayerShapeByIndex(void* Package, int Index, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageLayerShapeByIndex)(void* Package, int Index, void* &LayerShape);
    vSDK_Package_GetPackageLayerShapeByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackageLayerShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Package_GetPackageLayerShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, LayerShape);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackagePinLayerShape(Package _Package, const int PinID, PinLayerShape &_PinLayerShape);
int vSDK::vSDK_Package_AddPackagePinLayerShape(void* Package, const int PinID, void* &PinLayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePinLayerShape)(void* Package, const int PinID, void* &PinLayerShape);
    vSDK_Package_AddPackagePinLayerShape vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePinLayerShape>(m_vSdkDllLib->resolve("vSDK_Package_AddPackagePinLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinID, PinLayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeCount(Package _Package, int &_PinLayerShapeCount);
int vSDK::vSDK_Package_GetPackagePinLayerShapeCount(void* Package, int &PinLayerShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinLayerShapeCount)(void* Package, int &PinLayerShapeCount);
    vSDK_Package_GetPackagePinLayerShapeCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinLayerShapeCount>(m_vSdkDllLib->resolve("vSDK_Package_GetPackagePinLayerShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的PinLayerShape
// VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeByIndex(Package _Package, int _Index, PinLayerShape &_PinLayerShape);
int vSDK::vSDK_Package_GetPackagePinLayerShapeByIndex(void* Package, int Index, void* &PinLayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinLayerShapeByIndex)(void* Package, int Index, void* &PinLayerShape);
    vSDK_Package_GetPackagePinLayerShapeByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinLayerShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Package_GetPackagePinLayerShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, PinLayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_SetPinID(Package _Package, PinLayerShape _PinLayerShape, const int PinID);
int vSDK::vSDK_Package_PinLayerShape_SetPinID(void* Package, void* PinLayerShape, const int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_SetPinID)(void* Package, void* PinLayerShape, const int PinID);
    vSDK_Package_PinLayerShape_SetPinID vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_SetPinID>(m_vSdkDllLib->resolve("vSDK_Package_PinLayerShape_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetPinID(Package _Package, PinLayerShape _PinLayerShape, int &PinID);
int vSDK::vSDK_Package_PinLayerShape_GetPinID(void* Package, void* PinLayerShape, int &PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetPinID)(void* Package, void* PinLayerShape, int &PinID);
    vSDK_Package_PinLayerShape_GetPinID vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetPinID>(m_vSdkDllLib->resolve("vSDK_Package_PinLayerShape_GetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_SetLayerName(Package _Package, PinLayerShape _PinLayerShape, const char* LayerName);
int vSDK::vSDK_Package_PinLayerShape_SetLayerName(void* Package, void* PinLayerShape, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_SetLayerName)(void* Package, void* PinLayerShape, const char* LayerName);
    vSDK_Package_PinLayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_SetLayerName>(m_vSdkDllLib->resolve("vSDK_Package_PinLayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerName(Package _Package, PinLayerShape _PinLayerShape, char* &LayerName);
int vSDK::vSDK_Package_PinLayerShape_GetLayerName(void* Package, void* PinLayerShape, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetLayerName)(void* Package, void* PinLayerShape, char* &LayerName);
    vSDK_Package_PinLayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetLayerName>(m_vSdkDllLib->resolve("vSDK_Package_PinLayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerShape(Package _Package, PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
int vSDK::vSDK_Package_PinLayerShape_GetLayerShape(void* Package, void* PinLayerShape, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetLayerShape)(void* Package, void* PinLayerShape, void* &LayerShape);
    vSDK_Package_PinLayerShape_GetLayerShape vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetLayerShape>(m_vSdkDllLib->resolve("vSDK_Package_PinLayerShape_GetLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerShape);
    }
    return result;
}

int vSDK::vSDK_Package_ClearData(void* Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_ClearData)(void* Package);
    vSDK_Package_ClearData vSDK_function= reinterpret_cast<vSDK_Package_ClearData>(m_vSdkDllLib->resolve("vSDK_Package_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(Package);
    }
    return result;
}

int vSDK::vSDK_Package_SetOutline(void* _Package, void* _Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetOutline)(void* _Package, void* _Shape);
    vSDK_Package_SetOutline vSDK_function= reinterpret_cast<vSDK_Package_SetOutline>(m_vSdkDllLib->resolve("vSDK_Package_SetOutline"));
    if(vSDK_function)
    {
        result = vSDK_function(_Package, _Shape);
    }
    return result;
}


//----original file----vsdk_packageorpart_shapes.h
 //--------获取封装或元件组织好的图形数据
 //PackageShapes _PackageShapes可以用以下两个函数获取
 //1、vSDK_Board_Package_GetPackageShapesByID，根据PackageID获取封装的图形集
 //2、vSDK_Board_Part_GetPackageShapesByID，根据PartID获取元件的图形集（经过元件中心坐标，角度，正反面转换过的图形集）
 //注意Shape* &_Shape用完必须删除（释放内存）
 //获取Outline的图形数据根据顺序号
// VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeCount(PackageShapes _PackageShapes, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetOutlineShapeCount(void* PackageShapes, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOutlineShapeCount)(void* PackageShapes, int &ShapeCount);
    vSDK_PackageShapes_GetOutlineShapeCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOutlineShapeCount>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetOutlineShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Outline的图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeByIndex(PackageShapes _PackageShapes, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetOutlineShapeByIndex(void* PackageShapes, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOutlineShapeByIndex)(void* PackageShapes, const int IShapeIndex, void* &Shape);
    vSDK_PackageShapes_GetOutlineShapeByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOutlineShapeByIndex>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetOutlineShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IShapeIndex, Shape);
    }
    return result;
}

 //获取PackageShapes非引脚图形数据的层数量，如SILKSCREEN层
// VSDK_EXPORT int vSDK_PackageShapes_GetLayerShapes_LayerCount(PackageShapes _PackageShapes, int &_LayerCount);
int vSDK::vSDK_PackageShapes_GetLayerShapes_LayerCount(void* PackageShapes, int &LayerCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetLayerShapes_LayerCount)(void* PackageShapes, int &LayerCount);
    vSDK_PackageShapes_GetLayerShapes_LayerCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetLayerShapes_LayerCount>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetLayerShapes_LayerCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, LayerCount);
    }
    return result;
}

 //根据层序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据数量
// VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_ShapesCount(PackageShapes _PackageShapes, const int _iLayer_Index, char* &_cLayerName, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetOneLayer_ShapesCount(void* PackageShapes, const int ILayerIndex, char* &cLayerName, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOneLayer_ShapesCount)(void* PackageShapes, const int ILayerIndex, char* &cLayerName, int &ShapeCount);
    vSDK_PackageShapes_GetOneLayer_ShapesCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOneLayer_ShapesCount>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetOneLayer_ShapesCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ILayerIndex, cLayerName, ShapeCount);
    }
    return result;
}

 //根据层序号（0~n）和图形序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(PackageShapes _PackageShapes, const int _iLayer_Index, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(void* PackageShapes, const int ILayerIndex, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOneLayer_OneShapesByIndex)(void* PackageShapes, const int ILayerIndex, const int IShapeIndex, void* &Shape);
    vSDK_PackageShapes_GetOneLayer_OneShapesByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOneLayer_OneShapesByIndex>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetOneLayer_OneShapesByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ILayerIndex, IShapeIndex, Shape);
    }
    return result;
}

 //根据引脚编号获取对应引脚的图形数据数量
 //const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeCount(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetPinShapeCount(void* PackageShapes, const int IPinID, const int ITopBotDrill, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeCount)(void* PackageShapes, const int IPinID, const int ITopBotDrill, int &ShapeCount);
    vSDK_PackageShapes_GetPinShapeCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeCount>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetPinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetPinShapeByIndex(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeByIndex)(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);
    vSDK_PackageShapes_GetPinShapeByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeByIndex>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetPinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形Box
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeBoxByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_PackageShapes_GetPinShapeBoxByIndex(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeBoxByIndex)(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY);
    vSDK_PackageShapes_GetPinShapeBoxByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeBoxByIndex>(m_vSdkDllLib->resolve("vSDK_PackageShapes_GetPinShapeBoxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, IShapeIndex, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

//----original file----vsdk_padgroup.h
 //设置PadGroup的PadGroupName
// VSDK_EXPORT int vSDK_PadGroup_SetPadGroupName(PadGroup _PadGroup, const char* _PadGroupName);
int vSDK::vSDK_PadGroup_SetPadGroupName(void* PadGroup, const char* PadGroupName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_SetPadGroupName)(void* PadGroup, const char* PadGroupName);
    vSDK_PadGroup_SetPadGroupName vSDK_function= reinterpret_cast<vSDK_PadGroup_SetPadGroupName>(m_vSdkDllLib->resolve("vSDK_PadGroup_SetPadGroupName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupName);
    }
    return result;
}

 //获取PadGroup的PadGroupName
// VSDK_EXPORT int vSDK_PadGroup_GetPadGroupName(PadGroup _PadGroup, char* &_PadGroupName);
int vSDK::vSDK_PadGroup_GetPadGroupName(void* PadGroup, char* &PadGroupName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadGroupName)(void* PadGroup, char* &PadGroupName);
    vSDK_PadGroup_GetPadGroupName vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadGroupName>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPadGroupName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_SetPadGroupID(PadGroup _PadGroup, const int _PadGroupID);
int vSDK::vSDK_PadGroup_SetPadGroupID(void* PadGroup, const int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_SetPadGroupID)(void* PadGroup, const int PadGroupID);
    vSDK_PadGroup_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_PadGroup_SetPadGroupID>(m_vSdkDllLib->resolve("vSDK_PadGroup_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPadGroupID(PadGroup _PadGroup, int &_PadGroupID);
int vSDK::vSDK_PadGroup_GetPadGroupID(void* PadGroup, int &PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadGroupID)(void* PadGroup, int &PadGroupID);
    vSDK_PadGroup_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadGroupID>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_AddPadSymbol(PadGroup _PadGroup, const char* _LayerName, const int _SymbolID, const char* _SymbolName, PadSymbol &_PadSymbol);
int vSDK::vSDK_PadGroup_AddPadSymbol(void* PadGroup, const char* LayerName, const int SymbolID, const char* SymbolName, void* &PadSymbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_AddPadSymbol)(void* PadGroup, const char* LayerName, const int SymbolID, const char* SymbolName, void* &PadSymbol);
    vSDK_PadGroup_AddPadSymbol vSDK_function= reinterpret_cast<vSDK_PadGroup_AddPadSymbol>(m_vSdkDllLib->resolve("vSDK_PadGroup_AddPadSymbol"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, LayerName, SymbolID, SymbolName, PadSymbol);
    }
    return result;
}

 //获取PadGroup中PadSymbol数量
// VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolListCount(PadGroup _PadGroup, int &_PadSymbolCount);
int vSDK::vSDK_PadGroup_GetPadSymbolListCount(void* PadGroup, int &PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadSymbolListCount)(void* PadGroup, int &PadSymbolCount);
    vSDK_PadGroup_GetPadSymbolListCount vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadSymbolListCount>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPadSymbolListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadSymbolCount);
    }
    return result;
}

 //根据序号（0~n），获取PadGroup中序号对应的PadSymbol
// VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolByIndex(PadGroup _PadGroup, int _PadSymbolIndex, PadSymbol &_PadSymbol);
int vSDK::vSDK_PadGroup_GetPadSymbolByIndex(void* PadGroup, int PadSymbolIndex, void* &PadSymbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadSymbolByIndex)(void* PadGroup, int PadSymbolIndex, void* &PadSymbol);
    vSDK_PadGroup_GetPadSymbolByIndex vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadSymbolByIndex>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPadSymbolByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadSymbolIndex, PadSymbol);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_AddProperty(PadGroup _PadGroup, const char* ckey, const char* cvalue);
int vSDK::vSDK_PadGroup_AddProperty(void* PadGroup, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_AddProperty)(void* PadGroup, const char* Ckey, const char* Cvalue);
    vSDK_PadGroup_AddProperty vSDK_function= reinterpret_cast<vSDK_PadGroup_AddProperty>(m_vSdkDllLib->resolve("vSDK_PadGroup_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_FindPropertyVal(PadGroup _PadGroup, const char* ckey, char* &cvalue);
int vSDK::vSDK_PadGroup_FindPropertyVal(void* PadGroup, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_FindPropertyVal)(void* PadGroup, const char* Ckey, char* &cvalue);
    vSDK_PadGroup_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_PadGroup_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_PadGroup_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPropertyCount(PadGroup _PadGroup, int &_PropertyCount);
int vSDK::vSDK_PadGroup_GetPropertyCount(void* PadGroup, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPropertyCount)(void* PadGroup, int &PropertyCount);
    vSDK_PadGroup_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPropertyByIndex(PadGroup _PadGroup, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_PadGroup_GetPropertyByIndex(void* PadGroup, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPropertyByIndex)(void* PadGroup, int Index, char* &ckey, char* &cvalue);
    vSDK_PadGroup_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_PadGroup_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Index, ckey, cvalue);
    }
    return result;
}

//----original file----vsdk_padsymbol.h
 //设置PadSymbol的LayerName
// VSDK_EXPORT int vSDK_PadSymbol_SetLayerName(PadSymbol _PadSymbol, const char* _LayerName);
int vSDK::vSDK_PadSymbol_SetLayerName(void* PadSymbol, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetLayerName)(void* PadSymbol, const char* LayerName);
    vSDK_PadSymbol_SetLayerName vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetLayerName>(m_vSdkDllLib->resolve("vSDK_PadSymbol_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName);
    }
    return result;
}

 //获取PadSymbol的LayerName
// VSDK_EXPORT int vSDK_PadSymbol_GetLayerName(PadSymbol _PadSymbol, char* &_LayerName);
int vSDK::vSDK_PadSymbol_GetLayerName(void* PadSymbol, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetLayerName)(void* PadSymbol, char* &LayerName);
    vSDK_PadSymbol_GetLayerName vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetLayerName>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetSymbolID(PadSymbol _PadSymbol, const int _SymbolID);
int vSDK::vSDK_PadSymbol_SetSymbolID(void* PadSymbol, const int SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetSymbolID)(void* PadSymbol, const int SymbolID);
    vSDK_PadSymbol_SetSymbolID vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetSymbolID>(m_vSdkDllLib->resolve("vSDK_PadSymbol_SetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetSymbolID(PadSymbol _PadSymbol, int &_SymbolID);
int vSDK::vSDK_PadSymbol_GetSymbolID(void* PadSymbol, int &SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetSymbolID)(void* PadSymbol, int &SymbolID);
    vSDK_PadSymbol_GetSymbolID vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetSymbolID>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolPos(PadSymbol _PadSymbol, const double _PadSymbolPosX, const double _PadSymbolPosY);
int vSDK::vSDK_PadSymbol_SetPadSymbolPos(void* PadSymbol, const double PadSymbolPosX, const double PadSymbolPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolPos)(void* PadSymbol, const double PadSymbolPosX, const double PadSymbolPosY);
    vSDK_PadSymbol_SetPadSymbolPos vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolPos>(m_vSdkDllLib->resolve("vSDK_PadSymbol_SetPadSymbolPos"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolPosX, PadSymbolPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolPos(PadSymbol _PadSymbol, double &_PadSymbolPosX, double &_PadSymbolPosY);
int vSDK::vSDK_PadSymbol_GetPadSymbolPos(void* PadSymbol, double &PadSymbolPosX, double &PadSymbolPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolPos)(void* PadSymbol, double &PadSymbolPosX, double &PadSymbolPosY);
    vSDK_PadSymbol_GetPadSymbolPos vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolPos>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetPadSymbolPos"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolPosX, PadSymbolPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolMirror(PadSymbol _PadSymbol, const int _Mirror);
int vSDK::vSDK_PadSymbol_SetPadSymbolMirror(void* PadSymbol, const int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolMirror)(void* PadSymbol, const int Mirror);
    vSDK_PadSymbol_SetPadSymbolMirror vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolMirror>(m_vSdkDllLib->resolve("vSDK_PadSymbol_SetPadSymbolMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolMirror(PadSymbol _PadSymbol, int &_Mirror);
int vSDK::vSDK_PadSymbol_GetPadSymbolMirror(void* PadSymbol, int &Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolMirror)(void* PadSymbol, int &Mirror);
    vSDK_PadSymbol_GetPadSymbolMirror vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolMirror>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetPadSymbolMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolAngle(PadSymbol _PadSymbol, const double _PadSymbolAngle);
int vSDK::vSDK_PadSymbol_SetPadSymbolAngle(void* PadSymbol, const double PadSymbolAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolAngle)(void* PadSymbol, const double PadSymbolAngle);
    vSDK_PadSymbol_SetPadSymbolAngle vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolAngle>(m_vSdkDllLib->resolve("vSDK_PadSymbol_SetPadSymbolAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolAngle(PadSymbol _PadSymbol, double &_PadSymbolAngle);
int vSDK::vSDK_PadSymbol_GetPadSymbolAngle(void* PadSymbol, double &PadSymbolAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolAngle)(void* PadSymbol, double &PadSymbolAngle);
    vSDK_PadSymbol_GetPadSymbolAngle vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolAngle>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetPadSymbolAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolData(PadSymbol _PadSymbol, char* &_LayerName, int &_SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror);
int vSDK::vSDK_PadSymbol_GetPadSymbolData(void* PadSymbol, char* &LayerName, int &SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolData)(void* PadSymbol, char* &LayerName, int &SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror);
    vSDK_PadSymbol_GetPadSymbolData vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolData>(m_vSdkDllLib->resolve("vSDK_PadSymbol_GetPadSymbolData"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName, SymbolID, PadSymbolPosX, PadSymbolPosY, PadSymbolAngle, Mirror);
    }
    return result;
}

//----original file----vsdk_panel.h
//Panel相关
 //设置Panel的PcbName(基板名称)
// VSDK_EXPORT int vSDK_Panel_SetPcbName(Panel _Panel, const char* PcbName);
int vSDK::vSDK_Panel_SetPcbName(void* Panel, const char* PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetPcbName)(void* Panel, const char* PcbName);
    vSDK_Panel_SetPcbName vSDK_function= reinterpret_cast<vSDK_Panel_SetPcbName>(m_vSdkDllLib->resolve("vSDK_Panel_SetPcbName"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName);
    }
    return result;
}

 //获取Panel的PcbName(基板名称)
// VSDK_EXPORT int vSDK_Panel_GetPcbName(Panel _Panel, char* &PcbName);
int vSDK::vSDK_Panel_GetPcbName(void* Panel, char* &PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetPcbName)(void* Panel, char* &PcbName);
    vSDK_Panel_GetPcbName vSDK_function= reinterpret_cast<vSDK_Panel_GetPcbName>(m_vSdkDllLib->resolve("vSDK_Panel_GetPcbName"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetStepPos(Panel _Panel, const double X, const double Y);
int vSDK::vSDK_Panel_SetStepPos(void* Panel, const double X, const double Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepPos)(void* Panel, const double X, const double Y);
    vSDK_Panel_SetStepPos vSDK_function= reinterpret_cast<vSDK_Panel_SetStepPos>(m_vSdkDllLib->resolve("vSDK_Panel_SetStepPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, X, Y);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepPos(Panel _Panel, double &X, double &Y);
int vSDK::vSDK_Panel_GetStepPos(void* Panel, double &X, double &Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepPos)(void* Panel, double &X, double &Y);
    vSDK_Panel_GetStepPos vSDK_function= reinterpret_cast<vSDK_Panel_GetStepPos>(m_vSdkDllLib->resolve("vSDK_Panel_GetStepPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, X, Y);
    }
    return result;
}

 //矩阵拼，每步X，Y偏移量
// VSDK_EXPORT int vSDK_Panel_SetStepOffset(Panel _Panel, const double DX, const double DY);
int vSDK::vSDK_Panel_SetStepOffset(void* Panel, const double DX, const double DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepOffset)(void* Panel, const double DX, const double DY);
    vSDK_Panel_SetStepOffset vSDK_function= reinterpret_cast<vSDK_Panel_SetStepOffset>(m_vSdkDllLib->resolve("vSDK_Panel_SetStepOffset"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, DX, DY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepOffset(Panel _Panel, double &DX, double &DY);
int vSDK::vSDK_Panel_GetStepOffset(void* Panel, double &DX, double &DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepOffset)(void* Panel, double &DX, double &DY);
    vSDK_Panel_GetStepOffset vSDK_function= reinterpret_cast<vSDK_Panel_GetStepOffset>(m_vSdkDllLib->resolve("vSDK_Panel_GetStepOffset"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, DX, DY);
    }
    return result;
}

 //矩阵拼X，Y板数量
// VSDK_EXPORT int vSDK_Panel_SetStepXYCount(Panel _Panel, const int CountX, const int CountY);
int vSDK::vSDK_Panel_SetStepXYCount(void* Panel, const int CountX, const int CountY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepXYCount)(void* Panel, const int CountX, const int CountY);
    vSDK_Panel_SetStepXYCount vSDK_function= reinterpret_cast<vSDK_Panel_SetStepXYCount>(m_vSdkDllLib->resolve("vSDK_Panel_SetStepXYCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, CountX, CountY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepXYCount(Panel _Panel, int &CountX, int &CountY);
int vSDK::vSDK_Panel_GetStepXYCount(void* Panel, int &CountX, int &CountY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepXYCount)(void* Panel, int &CountX, int &CountY);
    vSDK_Panel_GetStepXYCount vSDK_function= reinterpret_cast<vSDK_Panel_GetStepXYCount>(m_vSdkDllLib->resolve("vSDK_Panel_GetStepXYCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, CountX, CountY);
    }
    return result;
}

 //矩阵拼角度
// VSDK_EXPORT int vSDK_Panel_SetStepAngle(Panel _Panel, const double Angle);
int vSDK::vSDK_Panel_SetStepAngle(void* Panel, const double Angle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepAngle)(void* Panel, const double Angle);
    vSDK_Panel_SetStepAngle vSDK_function= reinterpret_cast<vSDK_Panel_SetStepAngle>(m_vSdkDllLib->resolve("vSDK_Panel_SetStepAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Angle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepAngle(Panel _Panel, double &Angle);
int vSDK::vSDK_Panel_GetStepAngle(void* Panel, double &Angle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepAngle)(void* Panel, double &Angle);
    vSDK_Panel_GetStepAngle vSDK_function= reinterpret_cast<vSDK_Panel_GetStepAngle>(m_vSdkDllLib->resolve("vSDK_Panel_GetStepAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Angle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetStepMirror(Panel _Panel, const int Mirror);
int vSDK::vSDK_Panel_SetStepMirror(void* Panel, const int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepMirror)(void* Panel, const int Mirror);
    vSDK_Panel_SetStepMirror vSDK_function= reinterpret_cast<vSDK_Panel_SetStepMirror>(m_vSdkDllLib->resolve("vSDK_Panel_SetStepMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepMirror(Panel _Panel, int &Mirror);
int vSDK::vSDK_Panel_GetStepMirror(void* Panel, int &Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepMirror)(void* Panel, int &Mirror);
    vSDK_Panel_GetStepMirror vSDK_function= reinterpret_cast<vSDK_Panel_GetStepMirror>(m_vSdkDllLib->resolve("vSDK_Panel_GetStepMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetPanelData(Panel _Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror);
int vSDK::vSDK_Panel_SetPanelData(void* Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetPanelData)(void* Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror);
    vSDK_Panel_SetPanelData vSDK_function= reinterpret_cast<vSDK_Panel_SetPanelData>(m_vSdkDllLib->resolve("vSDK_Panel_SetPanelData"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName, X, Y, CountX, CountY, DX, DY, Angle, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetPanelData(Panel PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName);
int vSDK::vSDK_Panel_GetPanelData(void* PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetPanelData)(void* PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName);
    vSDK_Panel_GetPanelData vSDK_function= reinterpret_cast<vSDK_Panel_GetPanelData>(m_vSdkDllLib->resolve("vSDK_Panel_GetPanelData"));
    if(vSDK_function)
    {
        result = vSDK_function(PanelData, PanelId, X, Y, DX, DY, CountX, CountY, Angle, Flip, Mirror, PcbName);
    }
    return result;
}

//----original file----vsdk_parameters.h
//Parameter相关
// VSDK_EXPORT int vSDK_Parameter_GetAllMachineCount(Board _Board, int &_iCount);
int vSDK::vSDK_Parameter_GetAllMachineCount(void* Board, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetAllMachineCount)(void* Board, int &iCount);
    vSDK_Parameter_GetAllMachineCount vSDK_function= reinterpret_cast<vSDK_Parameter_GetAllMachineCount>(m_vSdkDllLib->resolve("vSDK_Parameter_GetAllMachineCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, iCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetMachineByIndex(Board _Board, const int _Index, char* &_cMachineName);
int vSDK::vSDK_Parameter_GetMachineByIndex(void* Board, const int Index, char* &cMachineName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetMachineByIndex)(void* Board, const int Index, char* &cMachineName);
    vSDK_Parameter_GetMachineByIndex vSDK_function= reinterpret_cast<vSDK_Parameter_GetMachineByIndex>(m_vSdkDllLib->resolve("vSDK_Parameter_GetMachineByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, cMachineName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetAllKeyCount(Board _Board, int &_iCount);
int vSDK::vSDK_Parameter_GetAllKeyCount(void* Board, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetAllKeyCount)(void* Board, int &iCount);
    vSDK_Parameter_GetAllKeyCount vSDK_function= reinterpret_cast<vSDK_Parameter_GetAllKeyCount>(m_vSdkDllLib->resolve("vSDK_Parameter_GetAllKeyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, iCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetKeyByIndex(Board _Board, const int _Index, char* &_cKey);
int vSDK::vSDK_Parameter_GetKeyByIndex(void* Board, const int Index, char* &cKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetKeyByIndex)(void* Board, const int Index, char* &cKey);
    vSDK_Parameter_GetKeyByIndex vSDK_function= reinterpret_cast<vSDK_Parameter_GetKeyByIndex>(m_vSdkDllLib->resolve("vSDK_Parameter_GetKeyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, cKey);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValueByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPN>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByBOMPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByBOMPN>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValueByBOMPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPackage)(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPackage>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, CKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPart)(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPart>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByPNAndPackage(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByPNAndPackage)(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValueByPNAndPackage vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByPNAndPackage>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValueByPNAndPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, BIsInBOM, CPN, CPackageName, CMachineName, CKey, cValue);
    }
    return result;
}

 //const bool _bIsBomPN;获取于int vSDK_Part_GetInBomStatus(Part _Part, int &_InBom);
 //int &_InBom
 // 0:表示不在BOM中:_bIsBomPN为false;const char* _cPNName获取于int vSDK_Part_GetCadPN(Part _Part, char* &_CadPN);
 // 1:表示在BOM中: _bIsBomPN为true ;const char* _cPNName获取于int vSDK_Part_GetBomPN(Part _Part, char* &_BomPN);
 //const char* _cPackageName:来源于vSDK_Part_GetPackageName，vSDK_Package_GetPackageName
// VSDK_EXPORT int vSDK_Parameter_GetParameterValue(Board _Board, const char* _cPartName, const bool _bIsBomPN, const char* _cPNName, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValue(void* Board, const char* CPartName, const bool BIsBomPN, const char* CPNName, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValue)(void* Board, const char* CPartName, const bool BIsBomPN, const char* CPNName, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);
    vSDK_Parameter_GetParameterValue vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValue>(m_vSdkDllLib->resolve("vSDK_Parameter_GetParameterValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, BIsBomPN, CPNName, CPackageName, CMachineName, CKey, cValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByCADPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPN>(m_vSdkDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByBOMPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByBOMPN>(m_vSdkDllLib->resolve("vSDK_Parameter_AddParameterValueByBOMPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByCADPackage)(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPackage>(m_vSdkDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByCADPart)(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPart>(m_vSdkDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByPNAndPackage(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByPNAndPackage)(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByPNAndPackage vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByPNAndPackage>(m_vSdkDllLib->resolve("vSDK_Parameter_AddParameterValueByPNAndPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, BIsInBOM, CPN, CPackageName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_DeleteParameterByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey);
int vSDK::vSDK_Parameter_DeleteParameterByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_DeleteParameterByCADPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey);
    vSDK_Parameter_DeleteParameterByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterByCADPN>(m_vSdkDllLib->resolve("vSDK_Parameter_DeleteParameterByCADPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey);
int vSDK::vSDK_Parameter_DeleteParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_DeleteParameterValueByBOMPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey);
    vSDK_Parameter_DeleteParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByBOMPN>(m_vSdkDllLib->resolve("vSDK_Parameter_DeleteParameterValueByBOMPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey);
int vSDK::vSDK_Parameter_DeleteParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_DeleteParameterValueByCADPackage)(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey);
    vSDK_Parameter_DeleteParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByCADPackage>(m_vSdkDllLib->resolve("vSDK_Parameter_DeleteParameterValueByCADPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, CKey);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey);
int vSDK::vSDK_Parameter_DeleteParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_DeleteParameterValueByCADPart)(void* Board, const char* CPartName, const char* CMachineName, const char* CKey);
    vSDK_Parameter_DeleteParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByCADPart>(m_vSdkDllLib->resolve("vSDK_Parameter_DeleteParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey);
    }
    return result;
}

 //获取图形操作类型及主指针int &_ModeType, void* &_EditShape
// VSDK_EXPORT int vSDK_Parameter_Part_GetEditShape(Board _Board, const char* _cPartName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_Part_GetEditShape(void* Board, const char* CPartName, const char* CMachineName, int &ModeType, void* &EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Part_GetEditShape)(void* Board, const char* CPartName, const char* CMachineName, int &ModeType, void* &EditShape);
    vSDK_Parameter_Part_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_Part_GetEditShape>(m_vSdkDllLib->resolve("vSDK_Parameter_Part_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, ModeType, EditShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_PNAndPackage_GetEditShape(Board _Board, const char* _cPN, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_PNAndPackage_GetEditShape(void* Board, const char* CPN, const bool BIsBomPN, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_PNAndPackage_GetEditShape)(void* Board, const char* CPN, const bool BIsBomPN, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape);
    vSDK_Parameter_PNAndPackage_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_PNAndPackage_GetEditShape>(m_vSdkDllLib->resolve("vSDK_Parameter_PNAndPackage_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, BIsBomPN, CPackageName, CMachineName, ModeType, EditShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_Package_GetEditShape(Board _Board, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_Package_GetEditShape(void* Board, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Package_GetEditShape)(void* Board, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape);
    vSDK_Parameter_Package_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_Package_GetEditShape>(m_vSdkDllLib->resolve("vSDK_Parameter_Package_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, ModeType, EditShape);
    }
    return result;
}

 //注意Shape* &_Shape使用完要释放
// VSDK_EXPORT int vSDK_Parameter_SetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Parameter_SetEditShape_OutlineShape(void* Board, void* EditShape, const int ModeType, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_SetEditShape_OutlineShape)(void* Board, void* EditShape, const int ModeType, void* Shape);
    vSDK_Parameter_SetEditShape_OutlineShape vSDK_function= reinterpret_cast<vSDK_Parameter_SetEditShape_OutlineShape>(m_vSdkDllLib->resolve("vSDK_Parameter_SetEditShape_OutlineShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Parameter_GetEditShape_OutlineShape(void* Board, void* EditShape, const int ModeType, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetEditShape_OutlineShape)(void* Board, void* EditShape, const int ModeType, void* &Shape);
    vSDK_Parameter_GetEditShape_OutlineShape vSDK_function= reinterpret_cast<vSDK_Parameter_GetEditShape_OutlineShape>(m_vSdkDllLib->resolve("vSDK_Parameter_GetEditShape_OutlineShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_Delete_OutlineShape(Board _Board, const char* _cPartName, const char* _cPNName, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName);
int vSDK::vSDK_Parameter_Delete_OutlineShape(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Delete_OutlineShape)(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName);
    vSDK_Parameter_Delete_OutlineShape vSDK_function= reinterpret_cast<vSDK_Parameter_Delete_OutlineShape>(m_vSdkDllLib->resolve("vSDK_Parameter_Delete_OutlineShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CPNName, BIsBomPN, CPackageName, CMachineName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_SetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_Parameter_SetEditShape_PolarityShape(void* Board, void* EditShape, const int ModeType, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_SetEditShape_PolarityShape)(void* Board, void* EditShape, const int ModeType, void* Shape);
    vSDK_Parameter_SetEditShape_PolarityShape vSDK_function= reinterpret_cast<vSDK_Parameter_SetEditShape_PolarityShape>(m_vSdkDllLib->resolve("vSDK_Parameter_SetEditShape_PolarityShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Parameter_GetEditShape_PolarityShape(void* Board, void* EditShape, const int ModeType, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetEditShape_PolarityShape)(void* Board, void* EditShape, const int ModeType, void* &Shape);
    vSDK_Parameter_GetEditShape_PolarityShape vSDK_function= reinterpret_cast<vSDK_Parameter_GetEditShape_PolarityShape>(m_vSdkDllLib->resolve("vSDK_Parameter_GetEditShape_PolarityShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_Delete_PolarityShape(Board _Board, const char* _cPartName, const char* _cPNName, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName);
int vSDK::vSDK_Parameter_Delete_PolarityShape(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Delete_PolarityShape)(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName);
    vSDK_Parameter_Delete_PolarityShape vSDK_function= reinterpret_cast<vSDK_Parameter_Delete_PolarityShape>(m_vSdkDllLib->resolve("vSDK_Parameter_Delete_PolarityShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CPNName, BIsBomPN, CPackageName, CMachineName);
    }
    return result;
}

 //PinOffset
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount)(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount)(void* Board, void* EditShape, const int ModeType, int &iPinCount);
    vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, iPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);
    vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

 //SENSOR
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount)(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount)(void* Board, void* EditShape, const int ModeType, int &iPinCount);
    vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, iPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);
    vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

 //INSPECTION
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount)(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount)(void* Board, void* EditShape, const int ModeType, int &iPinCount);
    vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, iPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID)(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);
    vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

 //删除
// VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins(Board _Board, void* _EditShape, const int _ModeType);
int vSDK::vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins(void* Board, void* EditShape, const int ModeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins)(void* Board, void* EditShape, const int ModeType);
    vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins vSDK_function= reinterpret_cast<vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins(Board _Board, void* _EditShape, const int _ModeType);
int vSDK::vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins(void* Board, void* EditShape, const int ModeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins)(void* Board, void* EditShape, const int ModeType);
    vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins vSDK_function= reinterpret_cast<vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins(Board _Board, void* _EditShape, const int _ModeType);
int vSDK::vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins(void* Board, void* EditShape, const int ModeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins)(void* Board, void* EditShape, const int ModeType);
    vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins vSDK_function= reinterpret_cast<vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins>(m_vSdkDllLib->resolve("vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType);
    }
    return result;
}

//----original file----vsdk_part.h
//Part相关
 //设置Part的PartName
// VSDK_EXPORT int vSDK_Part_SetPartName(Part _Part, const char* _PartName);
int vSDK::vSDK_Part_SetPartName(void* Part, const char* PartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartName)(void* Part, const char* PartName);
    vSDK_Part_SetPartName vSDK_function= reinterpret_cast<vSDK_Part_SetPartName>(m_vSdkDllLib->resolve("vSDK_Part_SetPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartName);
    }
    return result;
}

 //获取Part的PartName
// VSDK_EXPORT int vSDK_Part_GetPartName(Part _Part, char* &_PartName);
int vSDK::vSDK_Part_GetPartName(void* Part, char* &PartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartName)(void* Part, char* &PartName);
    vSDK_Part_GetPartName vSDK_function= reinterpret_cast<vSDK_Part_GetPartName>(m_vSdkDllLib->resolve("vSDK_Part_GetPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartID(Part _Part, const int _PartID);
int vSDK::vSDK_Part_SetPartID(void* Part, const int PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartID)(void* Part, const int PartID);
    vSDK_Part_SetPartID vSDK_function= reinterpret_cast<vSDK_Part_SetPartID>(m_vSdkDllLib->resolve("vSDK_Part_SetPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartID(Part _Part, int &_PartID);
int vSDK::vSDK_Part_GetPartID(void* Part, int &PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartID)(void* Part, int &PartID);
    vSDK_Part_GetPartID vSDK_function= reinterpret_cast<vSDK_Part_GetPartID>(m_vSdkDllLib->resolve("vSDK_Part_GetPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartPos(Part _Part, const double _PartPosX, const double _PartPosY);
int vSDK::vSDK_Part_SetPartPos(void* Part, const double PartPosX, const double PartPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartPos)(void* Part, const double PartPosX, const double PartPosY);
    vSDK_Part_SetPartPos vSDK_function= reinterpret_cast<vSDK_Part_SetPartPos>(m_vSdkDllLib->resolve("vSDK_Part_SetPartPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartPosX, PartPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartPos(Part _Part, double &_PartPosX, double &_PartPosY);
int vSDK::vSDK_Part_GetPartPos(void* Part, double &PartPosX, double &PartPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartPos)(void* Part, double &PartPosX, double &PartPosY);
    vSDK_Part_GetPartPos vSDK_function= reinterpret_cast<vSDK_Part_GetPartPos>(m_vSdkDllLib->resolve("vSDK_Part_GetPartPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartPosX, PartPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartAngle(Part _Part, const double _PartAngle);
int vSDK::vSDK_Part_SetPartAngle(void* Part, const double PartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartAngle)(void* Part, const double PartAngle);
    vSDK_Part_SetPartAngle vSDK_function= reinterpret_cast<vSDK_Part_SetPartAngle>(m_vSdkDllLib->resolve("vSDK_Part_SetPartAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartAngle(Part _Part, double &_PartAngle);
int vSDK::vSDK_Part_GetPartAngle(void* Part, double &PartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartAngle)(void* Part, double &PartAngle);
    vSDK_Part_GetPartAngle vSDK_function= reinterpret_cast<vSDK_Part_GetPartAngle>(m_vSdkDllLib->resolve("vSDK_Part_GetPartAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetMirror(Part _Part, const int _Mirror);
int vSDK::vSDK_Part_SetMirror(void* Part, const int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetMirror)(void* Part, const int Mirror);
    vSDK_Part_SetMirror vSDK_function= reinterpret_cast<vSDK_Part_SetMirror>(m_vSdkDllLib->resolve("vSDK_Part_SetMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetMirror(Part _Part, int &_Mirror);
int vSDK::vSDK_Part_GetMirror(void* Part, int &Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetMirror)(void* Part, int &Mirror);
    vSDK_Part_GetMirror vSDK_function= reinterpret_cast<vSDK_Part_GetMirror>(m_vSdkDllLib->resolve("vSDK_Part_GetMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPinCount(Part _Part, const int _PinCount);
int vSDK::vSDK_Part_SetPinCount(void* Part, const int PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPinCount)(void* Part, const int PinCount);
    vSDK_Part_SetPinCount vSDK_function= reinterpret_cast<vSDK_Part_SetPinCount>(m_vSdkDllLib->resolve("vSDK_Part_SetPinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPinCount(Part _Part, int &_PinCount);
int vSDK::vSDK_Part_GetPinCount(void* Part, int &PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPinCount)(void* Part, int &PinCount);
    vSDK_Part_GetPinCount vSDK_function= reinterpret_cast<vSDK_Part_GetPinCount>(m_vSdkDllLib->resolve("vSDK_Part_GetPinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPackageID(Part _Part, const int _PackageID);
int vSDK::vSDK_Part_SetPackageID(void* Part, const int PackageID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPackageID)(void* Part, const int PackageID);
    vSDK_Part_SetPackageID vSDK_function= reinterpret_cast<vSDK_Part_SetPackageID>(m_vSdkDllLib->resolve("vSDK_Part_SetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackageID(Part _Part, int &_PackageID);
int vSDK::vSDK_Part_GetPackageID(void* Part, int &PackageID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackageID)(void* Part, int &PackageID);
    vSDK_Part_GetPackageID vSDK_function= reinterpret_cast<vSDK_Part_GetPackageID>(m_vSdkDllLib->resolve("vSDK_Part_GetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackage(Part _Part, Package &_Package);
int vSDK::vSDK_Part_GetPackage(void* Part, void* &Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackage)(void* Part, void* &Package);
    vSDK_Part_GetPackage vSDK_function= reinterpret_cast<vSDK_Part_GetPackage>(m_vSdkDllLib->resolve("vSDK_Part_GetPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Package);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPackageName(Part _Part, const char* _PackageName);
int vSDK::vSDK_Part_SetPackageName(void* Part, const char* PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPackageName)(void* Part, const char* PackageName);
    vSDK_Part_SetPackageName vSDK_function= reinterpret_cast<vSDK_Part_SetPackageName>(m_vSdkDllLib->resolve("vSDK_Part_SetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackageName(Part _Part, char* &_PackageName);
int vSDK::vSDK_Part_GetPackageName(void* Part, char* &PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackageName)(void* Part, char* &PackageName);
    vSDK_Part_GetPackageName vSDK_function= reinterpret_cast<vSDK_Part_GetPackageName>(m_vSdkDllLib->resolve("vSDK_Part_GetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPkgType(Part _Part, const char* _PkgType);
int vSDK::vSDK_Part_SetPkgType(void* Part, const char* PkgType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPkgType)(void* Part, const char* PkgType);
    vSDK_Part_SetPkgType vSDK_function= reinterpret_cast<vSDK_Part_SetPkgType>(m_vSdkDllLib->resolve("vSDK_Part_SetPkgType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PkgType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPkgType(Part _Part, char* &_PkgType);
int vSDK::vSDK_Part_GetPkgType(void* Part, char* &PkgType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPkgType)(void* Part, char* &PkgType);
    vSDK_Part_GetPkgType vSDK_function= reinterpret_cast<vSDK_Part_GetPkgType>(m_vSdkDllLib->resolve("vSDK_Part_GetPkgType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PkgType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetLayerName(Part _Part, const char* _LayerName);
int vSDK::vSDK_Part_SetLayerName(void* Part, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetLayerName)(void* Part, const char* LayerName);
    vSDK_Part_SetLayerName vSDK_function= reinterpret_cast<vSDK_Part_SetLayerName>(m_vSdkDllLib->resolve("vSDK_Part_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetLayerName(Part _Part, char* &_LayerName);
int vSDK::vSDK_Part_GetLayerName(void* Part, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetLayerName)(void* Part, char* &LayerName);
    vSDK_Part_GetLayerName vSDK_function= reinterpret_cast<vSDK_Part_GetLayerName>(m_vSdkDllLib->resolve("vSDK_Part_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetLayerSide(Part _Part, const int _LayerSide);
int vSDK::vSDK_Part_SetLayerSide(void* Part, const int LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetLayerSide)(void* Part, const int LayerSide);
    vSDK_Part_SetLayerSide vSDK_function= reinterpret_cast<vSDK_Part_SetLayerSide>(m_vSdkDllLib->resolve("vSDK_Part_SetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetLayerSide(Part _Part, int &_LayerSide);
int vSDK::vSDK_Part_GetLayerSide(void* Part, int &LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetLayerSide)(void* Part, int &LayerSide);
    vSDK_Part_GetLayerSide vSDK_function= reinterpret_cast<vSDK_Part_GetLayerSide>(m_vSdkDllLib->resolve("vSDK_Part_GetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetInBomStatus(Part _Part, const int _InBom);
int vSDK::vSDK_Part_SetInBomStatus(void* Part, const int InBom)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetInBomStatus)(void* Part, const int InBom);
    vSDK_Part_SetInBomStatus vSDK_function= reinterpret_cast<vSDK_Part_SetInBomStatus>(m_vSdkDllLib->resolve("vSDK_Part_SetInBomStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, InBom);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetInBomStatus(Part _Part, int &_InBom);
int vSDK::vSDK_Part_GetInBomStatus(void* Part, int &InBom)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetInBomStatus)(void* Part, int &InBom);
    vSDK_Part_GetInBomStatus vSDK_function= reinterpret_cast<vSDK_Part_GetInBomStatus>(m_vSdkDllLib->resolve("vSDK_Part_GetInBomStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, InBom);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPlaceMode(Part _Part, const int _PlaceMode);
int vSDK::vSDK_Part_SetPlaceMode(void* Part, const int PlaceMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPlaceMode)(void* Part, const int PlaceMode);
    vSDK_Part_SetPlaceMode vSDK_function= reinterpret_cast<vSDK_Part_SetPlaceMode>(m_vSdkDllLib->resolve("vSDK_Part_SetPlaceMode"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PlaceMode);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPlaceMode(Part _Part, int &_PlaceMode);
int vSDK::vSDK_Part_GetPlaceMode(void* Part, int &PlaceMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPlaceMode)(void* Part, int &PlaceMode);
    vSDK_Part_GetPlaceMode vSDK_function= reinterpret_cast<vSDK_Part_GetPlaceMode>(m_vSdkDllLib->resolve("vSDK_Part_GetPlaceMode"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PlaceMode);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetCadShapeName(Part _Part, const char* _CadShapeName);
int vSDK::vSDK_Part_SetCadShapeName(void* Part, const char* CadShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetCadShapeName)(void* Part, const char* CadShapeName);
    vSDK_Part_SetCadShapeName vSDK_function= reinterpret_cast<vSDK_Part_SetCadShapeName>(m_vSdkDllLib->resolve("vSDK_Part_SetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadShapeName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetCadShapeName(Part _Part, char* &_CadShapeName);
int vSDK::vSDK_Part_GetCadShapeName(void* Part, char* &CadShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetCadShapeName)(void* Part, char* &CadShapeName);
    vSDK_Part_GetCadShapeName vSDK_function= reinterpret_cast<vSDK_Part_GetCadShapeName>(m_vSdkDllLib->resolve("vSDK_Part_GetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadShapeName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetCadPN(Part _Part, const char* _CadPN);
int vSDK::vSDK_Part_SetCadPN(void* Part, const char* CadPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetCadPN)(void* Part, const char* CadPN);
    vSDK_Part_SetCadPN vSDK_function= reinterpret_cast<vSDK_Part_SetCadPN>(m_vSdkDllLib->resolve("vSDK_Part_SetCadPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetCadPN(Part _Part, char* &_CadPN);
int vSDK::vSDK_Part_GetCadPN(void* Part, char* &CadPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetCadPN)(void* Part, char* &CadPN);
    vSDK_Part_GetCadPN vSDK_function= reinterpret_cast<vSDK_Part_GetCadPN>(m_vSdkDllLib->resolve("vSDK_Part_GetCadPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomPN(Part _Part, const char* _BomPN);
int vSDK::vSDK_Part_SetBomPN(void* Part, const char* BomPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomPN)(void* Part, const char* BomPN);
    vSDK_Part_SetBomPN vSDK_function= reinterpret_cast<vSDK_Part_SetBomPN>(m_vSdkDllLib->resolve("vSDK_Part_SetBomPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomPN(Part _Part, char* &_BomPN);
int vSDK::vSDK_Part_GetBomPN(void* Part, char* &BomPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomPN)(void* Part, char* &BomPN);
    vSDK_Part_GetBomPN vSDK_function= reinterpret_cast<vSDK_Part_GetBomPN>(m_vSdkDllLib->resolve("vSDK_Part_GetBomPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomPartName(Part _Part, const char* _BomPartName);
int vSDK::vSDK_Part_SetBomPartName(void* Part, const char* BomPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomPartName)(void* Part, const char* BomPartName);
    vSDK_Part_SetBomPartName vSDK_function= reinterpret_cast<vSDK_Part_SetBomPartName>(m_vSdkDllLib->resolve("vSDK_Part_SetBomPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomPartName(Part _Part, char* &_BomPartName);
int vSDK::vSDK_Part_GetBomPartName(void* Part, char* &BomPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomPartName)(void* Part, char* &BomPartName);
    vSDK_Part_GetBomPartName vSDK_function= reinterpret_cast<vSDK_Part_GetBomPartName>(m_vSdkDllLib->resolve("vSDK_Part_GetBomPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomCheckType(Part _Part, const int _CheckType);
int vSDK::vSDK_Part_SetBomCheckType(void* Part, const int CheckType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomCheckType)(void* Part, const int CheckType);
    vSDK_Part_SetBomCheckType vSDK_function= reinterpret_cast<vSDK_Part_SetBomCheckType>(m_vSdkDllLib->resolve("vSDK_Part_SetBomCheckType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CheckType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomCheckType(Part _Part, int &_CheckType);
int vSDK::vSDK_Part_GetBomCheckType(void* Part, int &CheckType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomCheckType)(void* Part, int &CheckType);
    vSDK_Part_GetBomCheckType vSDK_function= reinterpret_cast<vSDK_Part_GetBomCheckType>(m_vSdkDllLib->resolve("vSDK_Part_GetBomCheckType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CheckType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomMainPNIndex(Part _Part, const int _MainPNIndex);
int vSDK::vSDK_Part_SetBomMainPNIndex(void* Part, const int MainPNIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomMainPNIndex)(void* Part, const int MainPNIndex);
    vSDK_Part_SetBomMainPNIndex vSDK_function= reinterpret_cast<vSDK_Part_SetBomMainPNIndex>(m_vSdkDllLib->resolve("vSDK_Part_SetBomMainPNIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, MainPNIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomMainPNIndex(Part _Part, int &_MainPNIndex);
int vSDK::vSDK_Part_GetBomMainPNIndex(void* Part, int &MainPNIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomMainPNIndex)(void* Part, int &MainPNIndex);
    vSDK_Part_GetBomMainPNIndex vSDK_function= reinterpret_cast<vSDK_Part_GetBomMainPNIndex>(m_vSdkDllLib->resolve("vSDK_Part_GetBomMainPNIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, MainPNIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_AddProperty(Part _Part, const char* ckey, const char* cvalue);
int vSDK::vSDK_Part_AddProperty(void* Part, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_AddProperty)(void* Part, const char* Ckey, const char* Cvalue);
    vSDK_Part_AddProperty vSDK_function= reinterpret_cast<vSDK_Part_AddProperty>(m_vSdkDllLib->resolve("vSDK_Part_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_FindPropertyVal(Part _Part, const char* ckey, char* &cvalue);
int vSDK::vSDK_Part_FindPropertyVal(void* Part, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_FindPropertyVal)(void* Part, const char* Ckey, char* &cvalue);
    vSDK_Part_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Part_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Part_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPropertyCount(Part _Part, int &_PropertyCount);
int vSDK::vSDK_Part_GetPropertyCount(void* Part, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPropertyCount)(void* Part, int &PropertyCount);
    vSDK_Part_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Part_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Part_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPropertyByIndex(Part _Part, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Part_GetPropertyByIndex(void* Part, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPropertyByIndex)(void* Part, int Index, char* &ckey, char* &cvalue);
    vSDK_Part_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Part_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Part_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Index, ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartData(Part _Part, int &_PartID, char* &_PartName, double &_PartPosX, double &_PartPosY, double &_PartAngle, int &_Mirror, int &_PinCount, int &_PackageID, char* &_PackageName, char* &_PkgType, char* &_LayerName, int &_LayerSide, char* &_CadPN, char* &_BomPN, int &_InBom, int &_PlaceMode, char* &_CadShapeName, char* &_BomPartName, int &_BomCheckType, int &_BomMainPnIndex);
int vSDK::vSDK_Part_GetPartData(void* Part, int &PartID, char* &PartName, double &PartPosX, double &PartPosY, double &PartAngle, int &Mirror, int &PinCount, int &PackageID, char* &PackageName, char* &PkgType, char* &LayerName, int &LayerSide, char* &CadPN, char* &BomPN, int &InBom, int &PlaceMode, char* &CadShapeName, char* &BomPartName, int &BomCheckType, int &BomMainPnIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartData)(void* Part, int &PartID, char* &PartName, double &PartPosX, double &PartPosY, double &PartAngle, int &Mirror, int &PinCount, int &PackageID, char* &PackageName, char* &PkgType, char* &LayerName, int &LayerSide, char* &CadPN, char* &BomPN, int &InBom, int &PlaceMode, char* &CadShapeName, char* &BomPartName, int &BomCheckType, int &BomMainPnIndex);
    vSDK_Part_GetPartData vSDK_function= reinterpret_cast<vSDK_Part_GetPartData>(m_vSdkDllLib->resolve("vSDK_Part_GetPartData"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID, PartName, PartPosX, PartPosY, PartAngle, Mirror, PinCount, PackageID, PackageName, PkgType, LayerName, LayerSide, CadPN, BomPN, InBom, PlaceMode, CadShapeName, BomPartName, BomCheckType, BomMainPnIndex);
    }
    return result;
}

//----original file----vsdk_pin.h
//Pin相关
 //设置Pin的PinName
// VSDK_EXPORT int vSDK_Pin_SetPinName(Pin _Pin, const char* _PinName);
int vSDK::vSDK_Pin_SetPinName(void* Pin, const char* PinName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinName)(void* Pin, const char* PinName);
    vSDK_Pin_SetPinName vSDK_function= reinterpret_cast<vSDK_Pin_SetPinName>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinName);
    }
    return result;
}

 //获取Pin的PinName
// VSDK_EXPORT int vSDK_Pin_GetPinName(Pin _Pin, char* &_PinName);
int vSDK::vSDK_Pin_GetPinName(void* Pin, char* &PinName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinName)(void* Pin, char* &PinName);
    vSDK_Pin_GetPinName vSDK_function= reinterpret_cast<vSDK_Pin_GetPinName>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinNumber(Pin _Pin, const char* _PinNumber);
int vSDK::vSDK_Pin_SetPinNumber(void* Pin, const char* PinNumber)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinNumber)(void* Pin, const char* PinNumber);
    vSDK_Pin_SetPinNumber vSDK_function= reinterpret_cast<vSDK_Pin_SetPinNumber>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinNumber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinNumber);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinNumber(Pin _Pin, char* &_PinNumber);
int vSDK::vSDK_Pin_GetPinNumber(void* Pin, char* &PinNumber)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinNumber)(void* Pin, char* &PinNumber);
    vSDK_Pin_GetPinNumber vSDK_function= reinterpret_cast<vSDK_Pin_GetPinNumber>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinNumber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinNumber);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinID(Pin _Pin, const int _PinID);
int vSDK::vSDK_Pin_SetPinID(void* Pin, const int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinID)(void* Pin, const int PinID);
    vSDK_Pin_SetPinID vSDK_function= reinterpret_cast<vSDK_Pin_SetPinID>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinID(Pin _Pin, int &_PinID);
int vSDK::vSDK_Pin_GetPinID(void* Pin, int &PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinID)(void* Pin, int &PinID);
    vSDK_Pin_GetPinID vSDK_function= reinterpret_cast<vSDK_Pin_GetPinID>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinPos(Pin _Pin, const double _PinPosX, const double _PinPosY);
int vSDK::vSDK_Pin_SetPinPos(void* Pin, const double PinPosX, const double PinPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinPos)(void* Pin, const double PinPosX, const double PinPosY);
    vSDK_Pin_SetPinPos vSDK_function= reinterpret_cast<vSDK_Pin_SetPinPos>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinPosX, PinPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinPos(Pin _Pin, double &_PinPosX, double &_PinPosY);
int vSDK::vSDK_Pin_GetPinPos(void* Pin, double &PinPosX, double &PinPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinPos)(void* Pin, double &PinPosX, double &PinPosY);
    vSDK_Pin_GetPinPos vSDK_function= reinterpret_cast<vSDK_Pin_GetPinPos>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinPosX, PinPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinSide(Pin _Pin, const int _PinSide);
int vSDK::vSDK_Pin_SetPinSide(void* Pin, const int PinSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinSide)(void* Pin, const int PinSide);
    vSDK_Pin_SetPinSide vSDK_function= reinterpret_cast<vSDK_Pin_SetPinSide>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinSide(Pin _Pin, int &_PinSide);
int vSDK::vSDK_Pin_GetPinSide(void* Pin, int &PinSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinSide)(void* Pin, int &PinSide);
    vSDK_Pin_GetPinSide vSDK_function= reinterpret_cast<vSDK_Pin_GetPinSide>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinAngle(Pin _Pin, const double _PinAngle);
int vSDK::vSDK_Pin_SetPinAngle(void* Pin, const double PinAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinAngle)(void* Pin, const double PinAngle);
    vSDK_Pin_SetPinAngle vSDK_function= reinterpret_cast<vSDK_Pin_SetPinAngle>(m_vSdkDllLib->resolve("vSDK_Pin_SetPinAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinAngle(Pin _Pin, double &_PinAngle);
int vSDK::vSDK_Pin_GetPinAngle(void* Pin, double &PinAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinAngle)(void* Pin, double &PinAngle);
    vSDK_Pin_GetPinAngle vSDK_function= reinterpret_cast<vSDK_Pin_GetPinAngle>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPadName(Pin _Pin, const char* PadName);
int vSDK::vSDK_Pin_SetPadName(void* Pin, const char* PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPadName)(void* Pin, const char* PadName);
    vSDK_Pin_SetPadName vSDK_function= reinterpret_cast<vSDK_Pin_SetPadName>(m_vSdkDllLib->resolve("vSDK_Pin_SetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPadName(Pin _Pin, char* &PadName);
int vSDK::vSDK_Pin_GetPadName(void* Pin, char* &PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPadName)(void* Pin, char* &PadName);
    vSDK_Pin_GetPadName vSDK_function= reinterpret_cast<vSDK_Pin_GetPadName>(m_vSdkDllLib->resolve("vSDK_Pin_GetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPadGroupID(Pin _Pin, const int PadGroupID);
int vSDK::vSDK_Pin_SetPadGroupID(void* Pin, const int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPadGroupID)(void* Pin, const int PadGroupID);
    vSDK_Pin_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_Pin_SetPadGroupID>(m_vSdkDllLib->resolve("vSDK_Pin_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPadGroupID(Pin _Pin, int &PadGroupID);
int vSDK::vSDK_Pin_GetPadGroupID(void* Pin, int &PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPadGroupID)(void* Pin, int &PadGroupID);
    vSDK_Pin_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_Pin_GetPadGroupID>(m_vSdkDllLib->resolve("vSDK_Pin_GetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_AddProperty(Pin _Pin, const char* ckey, const char* cvalue);
int vSDK::vSDK_Pin_AddProperty(void* Pin, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_AddProperty)(void* Pin, const char* Ckey, const char* Cvalue);
    vSDK_Pin_AddProperty vSDK_function= reinterpret_cast<vSDK_Pin_AddProperty>(m_vSdkDllLib->resolve("vSDK_Pin_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_FindPropertyVal(Pin _Pin, const char* ckey, char* &cvalue);
int vSDK::vSDK_Pin_FindPropertyVal(void* Pin, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_FindPropertyVal)(void* Pin, const char* Ckey, char* &cvalue);
    vSDK_Pin_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Pin_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Pin_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPropertyCount(Pin _Pin, int &_PropertyCount);
int vSDK::vSDK_Pin_GetPropertyCount(void* Pin, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPropertyCount)(void* Pin, int &PropertyCount);
    vSDK_Pin_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Pin_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Pin_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPropertyByIndex(Pin _Pin, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Pin_GetPropertyByIndex(void* Pin, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPropertyByIndex)(void* Pin, int Index, char* &ckey, char* &cvalue);
    vSDK_Pin_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Pin_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Pin_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Index, ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinData(Pin _Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName);
int vSDK::vSDK_Pin_GetPinData(void* Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinData)(void* Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName);
    vSDK_Pin_GetPinData vSDK_function= reinterpret_cast<vSDK_Pin_GetPinData>(m_vSdkDllLib->resolve("vSDK_Pin_GetPinData"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID, PinSide, SymbMaxId, PadGroupId, PinNumber, PinName, PinPosX, PinPosY, PinAngle, PadName);
    }
    return result;
}

//----original file----vsdk_pinlayershape.h
//PinLayerShape相关相关
//PinLayerShape来自于函数vSDK_Package_GetPackagePinLayerShapeByIndex
// VSDK_EXPORT int vSDK_PinLayerShape_SetPinID(PinLayerShape _PinLayerShape, const int PinID);
int vSDK::vSDK_PinLayerShape_SetPinID(void* PinLayerShape, const int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_SetPinID)(void* PinLayerShape, const int PinID);
    vSDK_PinLayerShape_SetPinID vSDK_function= reinterpret_cast<vSDK_PinLayerShape_SetPinID>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetPinID(PinLayerShape _PinLayerShape, int &PinID);
int vSDK::vSDK_PinLayerShape_GetPinID(void* PinLayerShape, int &PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetPinID)(void* PinLayerShape, int &PinID);
    vSDK_PinLayerShape_GetPinID vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetPinID>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_GetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_SetLayerName(PinLayerShape _PinLayerShape, const char* LayerName);
int vSDK::vSDK_PinLayerShape_SetLayerName(void* PinLayerShape, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_SetLayerName)(void* PinLayerShape, const char* LayerName);
    vSDK_PinLayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_PinLayerShape_SetLayerName>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetLayerName(PinLayerShape _PinLayerShape, char* &LayerName);
int vSDK::vSDK_PinLayerShape_GetLayerName(void* PinLayerShape, char* &LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetLayerName)(void* PinLayerShape, char* &LayerName);
    vSDK_PinLayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetLayerName>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetLayerShape(PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
int vSDK::vSDK_PinLayerShape_GetLayerShape(void* PinLayerShape, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetLayerShape)(void* PinLayerShape, void* &LayerShape);
    vSDK_PinLayerShape_GetLayerShape vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetLayerShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_GetLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetPinLayerShapeData(PinLayerShape _PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, LayerShape &_LayerShape);
int vSDK::vSDK_PinLayerShape_GetPinLayerShapeData(void* PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, void* &LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetPinLayerShapeData)(void* PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, void* &LayerShape);
    vSDK_PinLayerShape_GetPinLayerShapeData vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetPinLayerShapeData>(m_vSdkDllLib->resolve("vSDK_PinLayerShape_GetPinLayerShapeData"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, PinID, LayerName, OffsetX, OffsetY, LayerShape);
    }
    return result;
}

//----original file----vsdk_pinshape.h
//获取封装元件引脚图形数据
//const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
// VSDK_EXPORT int vSDK_Board_GetPackagePinShapeCount(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_Board_GetPackagePinShapeCount(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackagePinShapeCount)(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, int &ShapeCount);
    vSDK_Board_GetPackagePinShapeCount vSDK_function= reinterpret_cast<vSDK_Board_GetPackagePinShapeCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPackagePinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPackageID, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPackagePinShapeByIndex(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Board_GetPackagePinShapeByIndex(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackagePinShapeByIndex)(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);
    vSDK_Board_GetPackagePinShapeByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPackagePinShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPackagePinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPackageID, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeCount(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_Board_GetPartPinShapeCount(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeCount)(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, int &ShapeCount);
    vSDK_Board_GetPartPinShapeCount vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeCount>(m_vSdkDllLib->resolve("vSDK_Board_GetPartPinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Board_GetPartPinShapeByIndex(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeByIndex)(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);
    vSDK_Board_GetPartPinShapeByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPartPinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeBoxByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_Board_GetPartPinShapeBoxByIndex(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeBoxByIndex)(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY);
    vSDK_Board_GetPartPinShapeBoxByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeBoxByIndex>(m_vSdkDllLib->resolve("vSDK_Board_GetPartPinShapeBoxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, IShapeIndex, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

//----original file----vsdk_smtmachinepds_datas.h
 //const char* _cMachineName，不同加速器模式机器型号类名，由Vayo规定
 //const char* _cKey1, const char* _cKey2暂时都穿传空字符串
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas(Pcb _Pcb, const char* _cMachineName, const char* _cKey1, const char* _cKey2, void* &_MACHINEPD_Datas);
int vSDK::vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas(void* Pcb, const char* CMachineName, const char* CKey1, const char* CKey2, void* &MACHINEPDDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas)(void* Pcb, const char* CMachineName, const char* CKey1, const char* CKey2, void* &MACHINEPDDatas);
    vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CMachineName, CKey1, CKey2, MACHINEPDDatas);
    }
    return result;
}

 //给MACHINEPD添加附加属性Key和值
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_AddProperty(void* _MACHINEPD_Datas, const char* ckey, const char* cvalue);
int vSDK::vSDK_SMT_MACHINEPD_AddProperty(void* MACHINEPDDatas, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_AddProperty)(void* MACHINEPDDatas, const char* Ckey, const char* Cvalue);
    vSDK_SMT_MACHINEPD_AddProperty vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_AddProperty>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, Ckey, Cvalue);
    }
    return result;
}

 //查找获取MACHINEPD附加属性Key所对用的值
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_FindPropertyVal(void* _MACHINEPD_Datas, const char* ckey, char* &cvalue);
int vSDK::vSDK_SMT_MACHINEPD_FindPropertyVal(void* MACHINEPDDatas, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_FindPropertyVal)(void* MACHINEPDDatas, const char* Ckey, char* &cvalue);
    vSDK_SMT_MACHINEPD_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, Ckey, cvalue);
    }
    return result;
}

//清空当前的MACHINEPD_Datas数据下的PDShape和Part
int vSDK::vSDK_SMT_MACHINEPD_ClearData(void *_MACHINEPD_Datas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_ClearData)(void* MACHINEPDDatas);
    vSDK_SMT_MACHINEPD_ClearData vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_ClearData>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(_MACHINEPD_Datas);
    }
    return result;
}

 //设置对应的MACHINEPD被变化，影响保存等
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Set_Changed(void* _MACHINEPD_Datas);
int vSDK::vSDK_SMT_MACHINEPD_Set_Changed(void* MACHINEPDDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Set_Changed)(void* MACHINEPDDatas);
    vSDK_SMT_MACHINEPD_Set_Changed vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Set_Changed>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Set_Changed"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas);
    }
    return result;
}

 //-----------------------------------------------------------------------
 //PDShape相关
 //根据PDShape名称向关联PDShape数据存储结构中添加生成一个PDShape结构
 //增加PD外形
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Add_PDShape(void* _MACHINEPD_Datas, const char* _cPDShapeName, int &_iPDShapeID, void* &_PDShape_Data);
int vSDK::vSDK_SMT_MACHINEPD_Add_PDShape(void* MACHINEPDDatas, const char* CPDShapeName, int &iPDShapeID, void* &PDShapeData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Add_PDShape)(void* MACHINEPDDatas, const char* CPDShapeName, int &iPDShapeID, void* &PDShapeData);
    vSDK_SMT_MACHINEPD_Add_PDShape vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Add_PDShape>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Add_PDShape"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, CPDShapeName, iPDShapeID, PDShapeData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeCount(void* _MACHINEPD_Datas, int &_iPDShapeCount);
int vSDK::vSDK_SMT_MACHINEPD_Get_PDShapeCount(void* MACHINEPDDatas, int &iPDShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PDShapeCount)(void* MACHINEPDDatas, int &iPDShapeCount);
    vSDK_SMT_MACHINEPD_Get_PDShapeCount vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PDShapeCount>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PDShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, iPDShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeByIndex(void* _MACHINEPD_Datas, const int _iPDShapeIndex, void* &_PDShape_Data);
int vSDK::vSDK_SMT_MACHINEPD_Get_PDShapeByIndex(void* MACHINEPDDatas, const int IPDShapeIndex, void* &PDShapeData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PDShapeByIndex)(void* MACHINEPDDatas, const int IPDShapeIndex, void* &PDShapeData);
    vSDK_SMT_MACHINEPD_Get_PDShapeByIndex vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PDShapeByIndex>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PDShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, IPDShapeIndex, PDShapeData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeByName(void* _MACHINEPD_Datas, const char* _cPDShapeName, void* &_PDShape_Data);
int vSDK::vSDK_SMT_MACHINEPD_Get_PDShapeByName(void* MACHINEPDDatas, const char* CPDShapeName, void* &PDShapeData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PDShapeByName)(void* MACHINEPDDatas, const char* CPDShapeName, void* &PDShapeData);
    vSDK_SMT_MACHINEPD_Get_PDShapeByName vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PDShapeByName>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PDShapeByName"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, CPDShapeName, PDShapeData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeInfo(void* _PDShape_Data, int &_iPDShapeIndex, char* &_cPDShapeName);
int vSDK::vSDK_SMT_MACHINEPD_Get_PDShapeInfo(void* PDShapeData, int &iPDShapeIndex, char* &cPDShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PDShapeInfo)(void* PDShapeData, int &iPDShapeIndex, char* &cPDShapeName);
    vSDK_SMT_MACHINEPD_Get_PDShapeInfo vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PDShapeInfo>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PDShapeInfo"));
    if(vSDK_function)
    {
        result = vSDK_function(PDShapeData, iPDShapeIndex, cPDShapeName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PDShape_AddProperty(void* _PDShape_Data, const char* ckey, const char* cvalue);
int vSDK::vSDK_SMT_MACHINEPD_PDShape_AddProperty(void* PDShapeData, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PDShape_AddProperty)(void* PDShapeData, const char* Ckey, const char* Cvalue);
    vSDK_SMT_MACHINEPD_PDShape_AddProperty vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PDShape_AddProperty>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PDShape_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(PDShapeData, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal(void* _PDShape_Data, const char* ckey, char* &cvalue);
int vSDK::vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal(void* PDShapeData, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal)(void* PDShapeData, const char* Ckey, char* &cvalue);
    vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(PDShapeData, Ckey, cvalue);
    }
    return result;
}

 //获取PD的外形数据
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes(void* _PDShape_Data, void* &_PinLayerShapes);
int vSDK::vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes(void* PDShapeData, void* &PinLayerShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes)(void* PDShapeData, void* &PinLayerShapes);
    vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes"));
    if(vSDK_function)
    {
        result = vSDK_function(PDShapeData, PinLayerShapes);
    }
    return result;
}

 //往外形数据中设置引脚数量
 //const int _iTopBotDrill;1:正面，2:反面，3:孔
// VSDK_EXPORT int vSDK_PinLayerShapes_Add_PinCount(void* _PinLayerShapes, const int _iTopBotDrill, const int _iPinCount);
int vSDK::vSDK_PinLayerShapes_Add_PinCount(void* PinLayerShapes, const int ITopBotDrill, const int IPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Add_PinCount)(void* PinLayerShapes, const int ITopBotDrill, const int IPinCount);
    vSDK_PinLayerShapes_Add_PinCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Add_PinCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Add_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShapes, ITopBotDrill, IPinCount);
    }
    return result;
}

 //void* &_vayobase_shape用接口生成vSDK_BaseShape_CreateShapeByCircle
 //_iPinID:往里加时，序号+1
// VSDK_EXPORT int vSDK_PinLayerShapes_Add_PinShape(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, void* _vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Add_PinShape(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, void* Vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Add_PinShape)(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, void* Vayobaseshape);
    vSDK_PinLayerShapes_Add_PinShape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Add_PinShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Add_PinShape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ITopBotDrill, IPinID, Vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Add_Outline(void* sub_PinLayerShapes, void* _vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Add_Outline(void* SubPinLayerShapes, void* Vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Add_Outline)(void* SubPinLayerShapes, void* Vayobaseshape);
    vSDK_PinLayerShapes_Add_Outline vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Add_Outline>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Add_Outline"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, Vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Add_LayerOutline(void* sub_PinLayerShapes, const char* _cLayerName, void* _vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Add_LayerOutline(void* SubPinLayerShapes, const char* CLayerName, void* Vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Add_LayerOutline)(void* SubPinLayerShapes, const char* CLayerName, void* Vayobaseshape);
    vSDK_PinLayerShapes_Add_LayerOutline vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Add_LayerOutline>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Add_LayerOutline"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, CLayerName, Vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Add_Polarity_Shape(void* sub_PinLayerShapes, void* _vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Add_Polarity_Shape(void* SubPinLayerShapes, void* Vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Add_Polarity_Shape)(void* SubPinLayerShapes, void* Vayobaseshape);
    vSDK_PinLayerShapes_Add_Polarity_Shape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Add_Polarity_Shape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Add_Polarity_Shape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, Vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_PinCount(void* sub_PinLayerShapes, const int _iTopBotDrill, int &_iPinCount);
int vSDK::vSDK_PinLayerShapes_Get_PinCount(void* SubPinLayerShapes, const int ITopBotDrill, int &iPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_PinCount)(void* SubPinLayerShapes, const int ITopBotDrill, int &iPinCount);
    vSDK_PinLayerShapes_Get_PinCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_PinCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ITopBotDrill, iPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_PinShapeCount(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, int &_ShapeCount);
int vSDK::vSDK_PinLayerShapes_Get_PinShapeCount(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_PinShapeCount)(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, int &ShapeCount);
    vSDK_PinLayerShapes_Get_PinShapeCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_PinShapeCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_PinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ITopBotDrill, IPinID, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_Pin_OneShape(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, const int _iShapeIndex, void* &_vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Get_Pin_OneShape(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, const int IShapeIndex, void* &vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_Pin_OneShape)(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, const int IShapeIndex, void* &vayobaseshape);
    vSDK_PinLayerShapes_Get_Pin_OneShape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_Pin_OneShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_Pin_OneShape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ITopBotDrill, IPinID, IShapeIndex, vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_Outline_ShapeCount(void* sub_PinLayerShapes, int &_ShapeCount);
int vSDK::vSDK_PinLayerShapes_Get_Outline_ShapeCount(void* SubPinLayerShapes, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_Outline_ShapeCount)(void* SubPinLayerShapes, int &ShapeCount);
    vSDK_PinLayerShapes_Get_Outline_ShapeCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_Outline_ShapeCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_Outline_ShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_Outline_OneShape(void* sub_PinLayerShapes, int _iShapeIndex, void* &_vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Get_Outline_OneShape(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_Outline_OneShape)(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape);
    vSDK_PinLayerShapes_Get_Outline_OneShape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_Outline_OneShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_Outline_OneShape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, IShapeIndex, vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_LayerCount(void* sub_PinLayerShapes, int &_iLayerCount);
int vSDK::vSDK_PinLayerShapes_Get_LayerOutline_LayerCount(void* SubPinLayerShapes, int &iLayerCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_LayerOutline_LayerCount)(void* SubPinLayerShapes, int &iLayerCount);
    vSDK_PinLayerShapes_Get_LayerOutline_LayerCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_LayerOutline_LayerCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_LayerOutline_LayerCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, iLayerCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount(void* sub_PinLayerShapes, int _iLayerIndex, char* &_cLayerName, int &_ShapeCount);
int vSDK::vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount(void* SubPinLayerShapes, int ILayerIndex, char* &cLayerName, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount)(void* SubPinLayerShapes, int ILayerIndex, char* &cLayerName, int &ShapeCount);
    vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ILayerIndex, cLayerName, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_OneShape(void* sub_PinLayerShapes, const char* _cLayerName, int _iShapeIndex, void* &_vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Get_LayerOutline_OneShape(void* SubPinLayerShapes, const char* CLayerName, int IShapeIndex, void* &vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_LayerOutline_OneShape)(void* SubPinLayerShapes, const char* CLayerName, int IShapeIndex, void* &vayobaseshape);
    vSDK_PinLayerShapes_Get_LayerOutline_OneShape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_LayerOutline_OneShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_LayerOutline_OneShape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, CLayerName, IShapeIndex, vayobaseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_Polarity_ShapeCount(void* sub_PinLayerShapes, int &_ShapeCount);
int vSDK::vSDK_PinLayerShapes_Get_Polarity_ShapeCount(void* SubPinLayerShapes, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_Polarity_ShapeCount)(void* SubPinLayerShapes, int &ShapeCount);
    vSDK_PinLayerShapes_Get_Polarity_ShapeCount vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_Polarity_ShapeCount>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_Polarity_ShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShapes_Get_Polarity_OneShape(void* sub_PinLayerShapes, int _iShapeIndex, void* &_vayobase_shape);
int vSDK::vSDK_PinLayerShapes_Get_Polarity_OneShape(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShapes_Get_Polarity_OneShape)(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape);
    vSDK_PinLayerShapes_Get_Polarity_OneShape vSDK_function= reinterpret_cast<vSDK_PinLayerShapes_Get_Polarity_OneShape>(m_vSdkDllLib->resolve("vSDK_PinLayerShapes_Get_Polarity_OneShape"));
    if(vSDK_function)
    {
        result = vSDK_function(SubPinLayerShapes, IShapeIndex, vayobaseshape);
    }
    return result;
}

 //1:Round;2:Rectangle;24:Line;14:Arc;16:Polygon;71:TRIANGLE;8:CROSS
// VSDK_EXPORT int vSDK_VBaseShape_Get_ShapeType(void* _vayobase_shape, int &_ShapeType);
int vSDK::vSDK_VBaseShape_Get_ShapeType(void* Vayobaseshape, int &ShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_ShapeType)(void* Vayobaseshape, int &ShapeType);
    vSDK_VBaseShape_Get_ShapeType vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_ShapeType>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_ShapeType"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, ShapeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_VBaseShape_Get_Round(void* _vayobase_shape, double &_dX, double &_dY, double &_dia);
int vSDK::vSDK_VBaseShape_Get_Round(void* Vayobaseshape, double &dX, double &dY, double &dia)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_Round)(void* Vayobaseshape, double &dX, double &dY, double &dia);
    vSDK_VBaseShape_Get_Round vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_Round>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_Round"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, dX, dY, dia);
    }
    return result;
}

// VSDK_EXPORT int vSDK_VBaseShape_Get_Rectangle(void* _vayobase_shape, double &_dX, double &_dY, double &_dWidth, double &_dHeight);
int vSDK::vSDK_VBaseShape_Get_Rectangle(void* Vayobaseshape, double &dX, double &dY, double &dWidth, double &dHeight)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_Rectangle)(void* Vayobaseshape, double &dX, double &dY, double &dWidth, double &dHeight);
    vSDK_VBaseShape_Get_Rectangle vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_Rectangle>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_Rectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, dX, dY, dWidth, dHeight);
    }
    return result;
}

// VSDK_EXPORT int vSDK_VBaseShape_Get_Line(void* _vayobase_shape, double &_dFromX, double &_dFromY, double &_dToX, double &_dToY, double &_dLineWidth);
int vSDK::vSDK_VBaseShape_Get_Line(void* Vayobaseshape, double &dFromX, double &dFromY, double &dToX, double &dToY, double &dLineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_Line)(void* Vayobaseshape, double &dFromX, double &dFromY, double &dToX, double &dToY, double &dLineWidth);
    vSDK_VBaseShape_Get_Line vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_Line>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_Line"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, dFromX, dFromY, dToX, dToY, dLineWidth);
    }
    return result;
}

// VSDK_EXPORT int vSDK_VBaseShape_Get_Arc(void* _vayobase_shape, double &_dX, double &_dY, double &_radius, double &_angle_start, double &_angle_Rot, double &_dLineWidth);
int vSDK::vSDK_VBaseShape_Get_Arc(void* Vayobaseshape, double &dX, double &dY, double &radius, double &anglestart, double &angleRot, double &dLineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_Arc)(void* Vayobaseshape, double &dX, double &dY, double &radius, double &anglestart, double &angleRot, double &dLineWidth);
    vSDK_VBaseShape_Get_Arc vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_Arc>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_Arc"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, dX, dY, radius, anglestart, angleRot, dLineWidth);
    }
    return result;
}

 //vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
// VSDK_EXPORT int vSDK_VBaseShape_Get_Polygon(void* _vayobase_shape, ArcOrPoints* &_ArcOrPoints, int &_iArcPoint_Count);
int vSDK::vSDK_VBaseShape_Get_Polygon(void* Vayobaseshape, void* &ArcOrPoints, int &iArcPointCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_VBaseShape_Get_Polygon)(void* Vayobaseshape, void* &ArcOrPoints, int &iArcPointCount);
    vSDK_VBaseShape_Get_Polygon vSDK_function= reinterpret_cast<vSDK_VBaseShape_Get_Polygon>(m_vSdkDllLib->resolve("vSDK_VBaseShape_Get_Polygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Vayobaseshape, ArcOrPoints, iArcPointCount);
    }
    return result;
}

 //-----------------------------------------------------------------------
 //MachinePD中的元件
 //const char* _cPartName对应CAD读入的元件名
 //const int _iPartID对应CAD读入的元件编号
// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Add_Part(void* _MACHINEPD_Datas, const char* _cPartName, const int _iPartID, void* &_PDPart_Data);
int vSDK::vSDK_SMT_MACHINEPD_Add_Part(void* MACHINEPDDatas, const char* CPartName, const int IPartID, void* &PDPartData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Add_Part)(void* MACHINEPDDatas, const char* CPartName, const int IPartID, void* &PDPartData);
    vSDK_SMT_MACHINEPD_Add_Part vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Add_Part>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Add_Part"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, CPartName, IPartID, PDPartData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartCount(void* _MACHINEPD_Datas, int &_iPartCount);
int vSDK::vSDK_SMT_MACHINEPD_Get_PartCount(void* MACHINEPDDatas, int &iPartCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PartCount)(void* MACHINEPDDatas, int &iPartCount);
    vSDK_SMT_MACHINEPD_Get_PartCount vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PartCount>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PartCount"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, iPartCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartByIndex(void* _MACHINEPD_Datas, const int _iPartIndex, void* &_PDPart_Data);
int vSDK::vSDK_SMT_MACHINEPD_Get_PartByIndex(void* MACHINEPDDatas, const int IPartIndex, void* &PDPartData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PartByIndex)(void* MACHINEPDDatas, const int IPartIndex, void* &PDPartData);
    vSDK_SMT_MACHINEPD_Get_PartByIndex vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PartByIndex>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PartByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, IPartIndex, PDPartData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartByName(void* _MACHINEPD_Datas, const char* _cPartName, void* &_PDPart_Data);
int vSDK::vSDK_SMT_MACHINEPD_Get_PartByName(void* MACHINEPDDatas, const char* CPartName, void* &PDPartData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_Get_PartByName)(void* MACHINEPDDatas, const char* CPartName, void* &PDPartData);
    vSDK_SMT_MACHINEPD_Get_PartByName vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_Get_PartByName>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_Get_PartByName"));
    if(vSDK_function)
    {
        result = vSDK_function(MACHINEPDDatas, CPartName, PDPartData);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex(void* _PDPart_Data, const int _iPDShapeIndex);
int vSDK::vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex(void* PDPartData, const int IPDShapeIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex)(void* PDPartData, const int IPDShapeIndex);
    vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, IPDShapeIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Set_Offset(void* _PDPart_Data, const double _dOffsetX, const double _dOffsetY, const double _dOffsetAngle);
int vSDK::vSDK_SMT_MACHINEPD_PartData_Set_Offset(void* PDPartData, const double DOffsetX, const double DOffsetY, const double DOffsetAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_Set_Offset)(void* PDPartData, const double DOffsetX, const double DOffsetY, const double DOffsetAngle);
    vSDK_SMT_MACHINEPD_PartData_Set_Offset vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_Set_Offset>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_Set_Offset"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, DOffsetX, DOffsetY, DOffsetAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex(void* _PDPart_Data, int &_iPDShapeIndex);
int vSDK::vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex(void* PDPartData, int &iPDShapeIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex)(void* PDPartData, int &iPDShapeIndex);
    vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, iPDShapeIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Get_Offset(void* _PDPart_Data, double &_dOffsetX, double &_dOffsetY, double &_dOffsetAngle);
int vSDK::vSDK_SMT_MACHINEPD_PartData_Get_Offset(void* PDPartData, double &dOffsetX, double &dOffsetY, double &dOffsetAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_Get_Offset)(void* PDPartData, double &dOffsetX, double &dOffsetY, double &dOffsetAngle);
    vSDK_SMT_MACHINEPD_PartData_Get_Offset vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_Get_Offset>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_Get_Offset"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, dOffsetX, dOffsetY, dOffsetAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_AddProperty(void* _PDPart_Data, const char* ckey, const char* cvalue);
int vSDK::vSDK_SMT_MACHINEPD_PartData_AddProperty(void* PDPartData, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_AddProperty)(void* PDPartData, const char* Ckey, const char* Cvalue);
    vSDK_SMT_MACHINEPD_PartData_AddProperty vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_AddProperty>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_FindPropertyVal(void* _PDPart_Data, const char* ckey, char* &cvalue);
int vSDK::vSDK_SMT_MACHINEPD_PartData_FindPropertyVal(void* PDPartData, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SMT_MACHINEPD_PartData_FindPropertyVal)(void* PDPartData, const char* Ckey, char* &cvalue);
    vSDK_SMT_MACHINEPD_PartData_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_SMT_MACHINEPD_PartData_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_SMT_MACHINEPD_PartData_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(PDPartData, Ckey, cvalue);
    }
    return result;
}

//----original file----vsdk_symbol.h
 //设置Symbol的SymbolName
// VSDK_EXPORT int vSDK_Symbol_SetSymbolName(Symbol _Symbol, const char* _SymbolName);
int vSDK::vSDK_Symbol_SetSymbolName(void* Symbol, const char* SymbolName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_SetSymbolName)(void* Symbol, const char* SymbolName);
    vSDK_Symbol_SetSymbolName vSDK_function= reinterpret_cast<vSDK_Symbol_SetSymbolName>(m_vSdkDllLib->resolve("vSDK_Symbol_SetSymbolName"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolName);
    }
    return result;
}

 //获取Symbol的SymbolName
// VSDK_EXPORT int vSDK_Symbol_GetSymbolName(Symbol _Symbol, char* &_SymbolName);
int vSDK::vSDK_Symbol_GetSymbolName(void* Symbol, char* &SymbolName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetSymbolName)(void* Symbol, char* &SymbolName);
    vSDK_Symbol_GetSymbolName vSDK_function= reinterpret_cast<vSDK_Symbol_GetSymbolName>(m_vSdkDllLib->resolve("vSDK_Symbol_GetSymbolName"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_SetSymbolID(Symbol _Symbol, const int _SymbolID);
int vSDK::vSDK_Symbol_SetSymbolID(void* Symbol, const int SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_SetSymbolID)(void* Symbol, const int SymbolID);
    vSDK_Symbol_SetSymbolID vSDK_function= reinterpret_cast<vSDK_Symbol_SetSymbolID>(m_vSdkDllLib->resolve("vSDK_Symbol_SetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetSymbolID(Symbol _Symbol, int &_SymbolID);
int vSDK::vSDK_Symbol_GetSymbolID(void* Symbol, int &SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetSymbolID)(void* Symbol, int &SymbolID);
    vSDK_Symbol_GetSymbolID vSDK_function= reinterpret_cast<vSDK_Symbol_GetSymbolID>(m_vSdkDllLib->resolve("vSDK_Symbol_GetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_AddProperty(Symbol _Symbol, const char* ckey, const char* cvalue);
int vSDK::vSDK_Symbol_AddProperty(void* Symbol, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_AddProperty)(void* Symbol, const char* Ckey, const char* Cvalue);
    vSDK_Symbol_AddProperty vSDK_function= reinterpret_cast<vSDK_Symbol_AddProperty>(m_vSdkDllLib->resolve("vSDK_Symbol_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_FindPropertyVal(Symbol _Symbol, const char* ckey, char* &cvalue);
int vSDK::vSDK_Symbol_FindPropertyVal(void* Symbol, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_FindPropertyVal)(void* Symbol, const char* Ckey, char* &cvalue);
    vSDK_Symbol_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Symbol_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Symbol_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_AddShape(VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, Symbol &_Symbol);
int vSDK::vSDK_Symbol_AddShape(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_AddShape)(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &Symbol);
    vSDK_Symbol_AddShape vSDK_function= reinterpret_cast<vSDK_Symbol_AddShape>(m_vSdkDllLib->resolve("vSDK_Symbol_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Symbol);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetShapeCount(Symbol _Symbol, int &_ShapeCount);
int vSDK::vSDK_Symbol_GetShapeCount(void* Symbol, int &ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetShapeCount)(void* Symbol, int &ShapeCount);
    vSDK_Symbol_GetShapeCount vSDK_function= reinterpret_cast<vSDK_Symbol_GetShapeCount>(m_vSdkDllLib->resolve("vSDK_Symbol_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetShapeByIndex(Symbol _Symbol, const int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, VSDK_SHAPE_LIB::Shape* &_Shape);
int vSDK::vSDK_Symbol_GetShapeByIndex(void* Symbol, const int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetShapeByIndex)(void* Symbol, const int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape);
    vSDK_Symbol_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_Symbol_GetShapeByIndex>(m_vSdkDllLib->resolve("vSDK_Symbol_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Index, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Shape);
    }
    return result;
}

//----original file----vsdk_texttolines.h
// VSDK_EXPORT int vSDK_Text_GetLineFromBGI(char* ch,char* fontname,double fonthight,double x0,double y0,double angle_deg,double xk,double yk,double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromBGI(char* Ch, char* Fontname, double Fonthight, double X0, double Y0, double Angledeg, double Xk, double Yk, double* &ps, int &pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromBGI)(char* Ch, char* Fontname, double Fonthight, double X0, double Y0, double Angledeg, double Xk, double Yk, double* &ps, int &pointcount);
    vSDK_Text_GetLineFromBGI vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromBGI>(m_vSdkDllLib->resolve("vSDK_Text_GetLineFromBGI"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, Fontname, Fonthight, X0, Y0, Angledeg, Xk, Yk, ps, pointcount);
    }
    return result;
}

 //Cadence使用，double xk,double yk为x,y镜像
// VSDK_EXPORT int vSDK_Text_GetLineFromVFPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double fontWidth,double fontSpace, double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromVFPS(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double FontWidth, double FontSpace, double* &ps, int &pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromVFPS)(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double FontWidth, double FontSpace, double* &ps, int &pointcount);
    vSDK_Text_GetLineFromVFPS vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromVFPS>(m_vSdkDllLib->resolve("vSDK_Text_GetLineFromVFPS"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, X0, Y0, Angledeg, Align, Xk, Yk, FontHeight, FontWidth, FontSpace, ps, pointcount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Text_GetLineFromADPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromADPS(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double* &ps, int &pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromADPS)(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double* &ps, int &pointcount);
    vSDK_Text_GetLineFromADPS vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromADPS>(m_vSdkDllLib->resolve("vSDK_Text_GetLineFromADPS"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, X0, Y0, Angledeg, Align, Xk, Yk, FontHeight, ps, pointcount);
    }
    return result;
}

//----original file----vsdk_via.h
//Via相关
// VSDK_EXPORT int vSDK_Via_SetNetID(Via _Via, const int _NetID);
int vSDK::vSDK_Via_SetNetID(void* Via, const int NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetNetID)(void* Via, const int NetID);
    vSDK_Via_SetNetID vSDK_function= reinterpret_cast<vSDK_Via_SetNetID>(m_vSdkDllLib->resolve("vSDK_Via_SetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetNetID(Via _Via, int &_NetID);
int vSDK::vSDK_Via_GetNetID(void* Via, int &NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetNetID)(void* Via, int &NetID);
    vSDK_Via_GetNetID vSDK_function= reinterpret_cast<vSDK_Via_GetNetID>(m_vSdkDllLib->resolve("vSDK_Via_GetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaPos(Via _Via, const double _ViaPosX, const double _ViaPosY);
int vSDK::vSDK_Via_SetViaPos(void* Via, const double ViaPosX, const double ViaPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaPos)(void* Via, const double ViaPosX, const double ViaPosY);
    vSDK_Via_SetViaPos vSDK_function= reinterpret_cast<vSDK_Via_SetViaPos>(m_vSdkDllLib->resolve("vSDK_Via_SetViaPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaPosX, ViaPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaPos(Via _Via, double &_ViaPosX, double &_ViaPosY);
int vSDK::vSDK_Via_GetViaPos(void* Via, double &ViaPosX, double &ViaPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaPos)(void* Via, double &ViaPosX, double &ViaPosY);
    vSDK_Via_GetViaPos vSDK_function= reinterpret_cast<vSDK_Via_GetViaPos>(m_vSdkDllLib->resolve("vSDK_Via_GetViaPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaPosX, ViaPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaMirror(Via _Via, const int _Mirror);
int vSDK::vSDK_Via_SetViaMirror(void* Via, const int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaMirror)(void* Via, const int Mirror);
    vSDK_Via_SetViaMirror vSDK_function= reinterpret_cast<vSDK_Via_SetViaMirror>(m_vSdkDllLib->resolve("vSDK_Via_SetViaMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaMirror(Via _Via, int &_Mirror);
int vSDK::vSDK_Via_GetViaMirror(void* Via, int &Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaMirror)(void* Via, int &Mirror);
    vSDK_Via_GetViaMirror vSDK_function= reinterpret_cast<vSDK_Via_GetViaMirror>(m_vSdkDllLib->resolve("vSDK_Via_GetViaMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaSide(Via _Via, const int _ViaSide);
int vSDK::vSDK_Via_SetViaSide(void* Via, const int ViaSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaSide)(void* Via, const int ViaSide);
    vSDK_Via_SetViaSide vSDK_function= reinterpret_cast<vSDK_Via_SetViaSide>(m_vSdkDllLib->resolve("vSDK_Via_SetViaSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaSide(Via _Via, int &_ViaSide);
int vSDK::vSDK_Via_GetViaSide(void* Via, int &ViaSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaSide)(void* Via, int &ViaSide);
    vSDK_Via_GetViaSide vSDK_function= reinterpret_cast<vSDK_Via_GetViaSide>(m_vSdkDllLib->resolve("vSDK_Via_GetViaSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaAngle(Via _Via, const double _ViaAngle);
int vSDK::vSDK_Via_SetViaAngle(void* Via, const double ViaAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaAngle)(void* Via, const double ViaAngle);
    vSDK_Via_SetViaAngle vSDK_function= reinterpret_cast<vSDK_Via_SetViaAngle>(m_vSdkDllLib->resolve("vSDK_Via_SetViaAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaAngle(Via _Via, double &_ViaAngle);
int vSDK::vSDK_Via_GetViaAngle(void* Via, double &ViaAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaAngle)(void* Via, double &ViaAngle);
    vSDK_Via_GetViaAngle vSDK_function= reinterpret_cast<vSDK_Via_GetViaAngle>(m_vSdkDllLib->resolve("vSDK_Via_GetViaAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetTestPointSide(Via _Via, const int _TestPointSide);
int vSDK::vSDK_Via_SetTestPointSide(void* Via, const int TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetTestPointSide)(void* Via, const int TestPointSide);
    vSDK_Via_SetTestPointSide vSDK_function= reinterpret_cast<vSDK_Via_SetTestPointSide>(m_vSdkDllLib->resolve("vSDK_Via_SetTestPointSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, TestPointSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetTestPointSide(Via _Via, int &_TestPointSide);
int vSDK::vSDK_Via_GetTestPointSide(void* Via, int &TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetTestPointSide)(void* Via, int &TestPointSide);
    vSDK_Via_GetTestPointSide vSDK_function= reinterpret_cast<vSDK_Via_GetTestPointSide>(m_vSdkDllLib->resolve("vSDK_Via_GetTestPointSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, TestPointSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetPadName(Via _Via, const char* PadName);
int vSDK::vSDK_Via_SetPadName(void* Via, const char* PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetPadName)(void* Via, const char* PadName);
    vSDK_Via_SetPadName vSDK_function= reinterpret_cast<vSDK_Via_SetPadName>(m_vSdkDllLib->resolve("vSDK_Via_SetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPadName(Via _Via, char* &PadName);
int vSDK::vSDK_Via_GetPadName(void* Via, char* &PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPadName)(void* Via, char* &PadName);
    vSDK_Via_GetPadName vSDK_function= reinterpret_cast<vSDK_Via_GetPadName>(m_vSdkDllLib->resolve("vSDK_Via_GetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetPadGroupID(Via _Via, const int PadGroupID);
int vSDK::vSDK_Via_SetPadGroupID(void* Via, const int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetPadGroupID)(void* Via, const int PadGroupID);
    vSDK_Via_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_Via_SetPadGroupID>(m_vSdkDllLib->resolve("vSDK_Via_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPadGroupID(Via _Via, int &PadGroupID);
int vSDK::vSDK_Via_GetPadGroupID(void* Via, int &PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPadGroupID)(void* Via, int &PadGroupID);
    vSDK_Via_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_Via_GetPadGroupID>(m_vSdkDllLib->resolve("vSDK_Via_GetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_AddProperty(Via _Via, const char* ckey, const char* cvalue);
int vSDK::vSDK_Via_AddProperty(void* Via, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_AddProperty)(void* Via, const char* Ckey, const char* Cvalue);
    vSDK_Via_AddProperty vSDK_function= reinterpret_cast<vSDK_Via_AddProperty>(m_vSdkDllLib->resolve("vSDK_Via_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_FindPropertyVal(Via _Via, const char* ckey, char* &cvalue);
int vSDK::vSDK_Via_FindPropertyVal(void* Via, const char* Ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_FindPropertyVal)(void* Via, const char* Ckey, char* &cvalue);
    vSDK_Via_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Via_FindPropertyVal>(m_vSdkDllLib->resolve("vSDK_Via_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPropertyCount(Via _Via, int &_PropertyCount);
int vSDK::vSDK_Via_GetPropertyCount(void* Via, int &PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPropertyCount)(void* Via, int &PropertyCount);
    vSDK_Via_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Via_GetPropertyCount>(m_vSdkDllLib->resolve("vSDK_Via_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPropertyByIndex(Via _Via, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Via_GetPropertyByIndex(void* Via, int Index, char* &ckey, char* &cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPropertyByIndex)(void* Via, int Index, char* &ckey, char* &cvalue);
    vSDK_Via_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Via_GetPropertyByIndex>(m_vSdkDllLib->resolve("vSDK_Via_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Index, ckey, cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaData(Via _Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide);
int vSDK::vSDK_Via_GetViaData(void* Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaData)(void* Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide);
    vSDK_Via_GetViaData vSDK_function= reinterpret_cast<vSDK_Via_GetViaData>(m_vSdkDllLib->resolve("vSDK_Via_GetViaData"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID, PadGroupID, PadName, ViaPosX, ViaPosY, ViaAngle, Mirror, ViaSide, TestPointSide);
    }
    return result;
}

//----original file----vsdk_vshape.h
//所有的基础单位都是mm
//注意_ArcOrPoints与_ArcOrPoint是不同的
// VSDK_EXPORT int vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByCircle)(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByCircle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByCircle>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(X, Y, Diameter, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByRectangle)(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByRectangle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByRectangle>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Length, Width, PositiveNegative, Filled, Shape);
    }
    return result;
}

 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
// VSDK_EXPORT int vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByLine)(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByLine vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByLine>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
/**
 * @brief 通过圆弧参数创建图形对象
 *
 * 根据给定的圆心、半径、角度等几何参数，创建圆弧或扇形图形。
 * 此函数通过动态加载 vSDK.dll 中的对应函数实现。
 *
 * @param CenterX       圆心 X 坐标
 * @param CenterY       圆心 Y 坐标
 * @param Radius        圆弧半径
 * @param StartAngle    起始角度（度）
 * @param AngleRotate   旋转角度（度），正值为逆时针
 * @param LineLength    线长（用于线段端点）
 * @param LineWidth     线宽
 * @param IsRectangle   端点是否为矩形（true=矩形，false=圆形）
 * @param PositiveNegative 正负方向标志
 * @param Filled        是否填充（true=填充，false=仅轮廓）
 * @param Shape         [输出] 创建的图形对象指针引用
 *
 * @return int 操作结果，0 表示成功，非零表示失败
 *
 * @note 如果 vSDK.dll 未加载或函数不存在，返回 0
 * @see vSDK_Shape_CreateShapeByLine, vSDK_Shape_CreateShapeByCircle
 *
 * @example
 *   void* shape = nullptr;
 *   int ret = vSDK_Shape_CreateShapeByArc(100.0, 100.0, 50.0, 0.0, 90.0, 
 *                                         0.0, 0.5, false, true, false, shape);
 */
int vSDK::vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByArc)(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByArc vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByArc>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByArcThreeDrop)(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByArcThreeDrop>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_Shape_CreateArcOrPoints(void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateArcOrPoints)(void* &ArcOrPoints);
    vSDK_Shape_CreateArcOrPoints vSDK_function= reinterpret_cast<vSDK_Shape_CreateArcOrPoints>(m_vSdkDllLib->resolve("vSDK_Shape_CreateArcOrPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_DestroyArcOrPoints(ArcOrPoints* _ArcOrPoints);
int vSDK::vSDK_Shape_DestroyArcOrPoints(void* ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_DestroyArcOrPoints)(void* ArcOrPoints);
    vSDK_Shape_DestroyArcOrPoints vSDK_function= reinterpret_cast<vSDK_Shape_DestroyArcOrPoints>(m_vSdkDllLib->resolve("vSDK_Shape_DestroyArcOrPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArc(ArcOrPoints* _ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);
int vSDK::vSDK_Shape_AddArcOrPointByArc(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPointByArc)(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);
    vSDK_Shape_AddArcOrPointByArc vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPointByArc>(m_vSdkDllLib->resolve("vSDK_Shape_AddArcOrPointByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, CenterX, CenterY, Radius, StartAngle, AngleRotate, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArcThreeDrop(ArcOrPoints* _ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count);
int vSDK::vSDK_Shape_AddArcOrPointByArcThreeDrop(void* ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPointByArcThreeDrop)(void* ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count);
    vSDK_Shape_AddArcOrPointByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPointByArcThreeDrop>(m_vSdkDllLib->resolve("vSDK_Shape_AddArcOrPointByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPoint(ArcOrPoints* _ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count);
int vSDK::vSDK_Shape_AddArcOrPoint(void* ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPoint)(void* ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count);
    vSDK_Shape_AddArcOrPoint vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPoint>(m_vSdkDllLib->resolve("vSDK_Shape_AddArcOrPoint"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, ArcOrPointX, ArcOrPointY, ArcRadius, ArcStartAngle, ArcAngleRotate, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetArcOrPointCount(ArcOrPoints* _ArcOrPoints, int &Count);
int vSDK::vSDK_Shape_GetArcOrPointCount(void* ArcOrPoints, int &Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointCount)(void* ArcOrPoints, int &Count);
    vSDK_Shape_GetArcOrPointCount vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointCount>(m_vSdkDllLib->resolve("vSDK_Shape_GetArcOrPointCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, int Index, ArcOrPoint &_ArcOrPoint);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, const int _Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
int vSDK::vSDK_Shape_GetArcOrPointByIndex(void* ArcOrPoints, const int Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointByIndex)(void* ArcOrPoints, const int Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
    vSDK_Shape_GetArcOrPointByIndex vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointByIndex>(m_vSdkDllLib->resolve("vSDK_Shape_GetArcOrPointByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Index, ArcOrPointX, ArcOrPointY, ArcOrPointRadius, ArcOrPointStartAngle, ArcOrPointAngleRotate, ArcOrPointType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByPolygon(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByPolygon)(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByPolygon vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByPolygon>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByContinuousLine(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double _Width, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByContinuousLine(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double Width, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByContinuousLine)(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double Width, void* &Shape);
    vSDK_Shape_CreateShapeByContinuousLine vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByContinuousLine>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByContinuousLine"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count, PositiveNegative, Filled, Width, Shape);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_AddArcOrPoint2(ArcOrPoints* _ArcOrPoints, ArcOrPoint _ArcOrPoint, const int _iCount);
 //void* _Points,三角形3个顶点坐标,vSDK_Shape_CreatePoints
 //三角形,现仅仅用于参数设置，极性标志图形
// VSDK_EXPORT int vSDK_Shape_CreateShapeByTriangle(void* _Points, int Count, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByTriangle(void* Points, int Count, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByTriangle)(void* Points, int Count, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByTriangle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByTriangle>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByTriangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, Count, PositiveNegative, Filled, Shape);
    }
    return result;
}

 //十字线,现仅仅用于参数设置，极性标志图形
// VSDK_EXPORT int vSDK_Shape_CreateShapeByCross(double _dx, double _dy, double _dSize, double _dLinewidth, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByCross(double Dx, double Dy, double DSize, double DLinewidth, bool PositiveNegative, bool Filled, void* &Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByCross)(double Dx, double Dy, double DSize, double DLinewidth, bool PositiveNegative, bool Filled, void* &Shape);
    vSDK_Shape_CreateShapeByCross vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByCross>(m_vSdkDllLib->resolve("vSDK_Shape_CreateShapeByCross"));
    if(vSDK_function)
    {
        result = vSDK_function(Dx, Dy, DSize, DLinewidth, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_DestroyShape(Shape* _Shape);
int vSDK::vSDK_Shape_DestroyShape(void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_DestroyShape)(void* Shape);
    vSDK_Shape_DestroyShape vSDK_function= reinterpret_cast<vSDK_Shape_DestroyShape>(m_vSdkDllLib->resolve("vSDK_Shape_DestroyShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape);
    }
    return result;
}

 //----------------------------------------------------------
 //ArcOrPoints* &_ArcOrPoints使用完需使用vSDK_Shape_DestroyArcOrPoint释放
 //菱形
// VSDK_EXPORT int vSDK_GetArcOrPointsByDiamond(double _dWidth, double _dHeight, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByDiamond(double DWidth, double DHeight, void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByDiamond)(double DWidth, double DHeight, void* &ArcOrPoints);
    vSDK_GetArcOrPointsByDiamond vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByDiamond>(m_vSdkDllLib->resolve("vSDK_GetArcOrPointsByDiamond"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, ArcOrPoints);
    }
    return result;
}

 //切角矩形
// VSDK_EXPORT int vSDK_GetArcOrPointsByRectCham(double _dWidth, double _dHeight, double _dChamfer, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByRectCham(double DWidth, double DHeight, double DChamfer, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByRectCham)(double DWidth, double DHeight, double DChamfer, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints);
    vSDK_GetArcOrPointsByRectCham vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByRectCham>(m_vSdkDllLib->resolve("vSDK_GetArcOrPointsByRectCham"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, DChamfer, UpperRight, UpperLeft, LowerLeft, LowerRight, ArcOrPoints);
    }
    return result;
}

 //圆角矩形
// VSDK_EXPORT int vSDK_GetArcOrPointsByRectRound(double _dWidth, double _dHeight, double _dRadius, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByRectRound(double DWidth, double DHeight, double DRadius, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByRectRound)(double DWidth, double DHeight, double DRadius, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints);
    vSDK_GetArcOrPointsByRectRound vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByRectRound>(m_vSdkDllLib->resolve("vSDK_GetArcOrPointsByRectRound"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, DRadius, UpperRight, UpperLeft, LowerLeft, LowerRight, ArcOrPoints);
    }
    return result;
}

 //六边形
// VSDK_EXPORT int vSDK_GetArcOrPointsByHexagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByHexagon(double DLength, void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByHexagon)(double DLength, void* &ArcOrPoints);
    vSDK_GetArcOrPointsByHexagon vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByHexagon>(m_vSdkDllLib->resolve("vSDK_GetArcOrPointsByHexagon"));
    if(vSDK_function)
    {
        result = vSDK_function(DLength, ArcOrPoints);
    }
    return result;
}

 //八边形
// VSDK_EXPORT int vSDK_GetArcOrPointsByOctagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByOctagon(double DLength, void* &ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByOctagon)(double DLength, void* &ArcOrPoints);
    vSDK_GetArcOrPointsByOctagon vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByOctagon>(m_vSdkDllLib->resolve("vSDK_GetArcOrPointsByOctagon"));
    if(vSDK_function)
    {
        result = vSDK_function(DLength, ArcOrPoints);
    }
    return result;
}

 //----------------------------------------------------------
 //"Circle","Rectangle","Line","ContinuousLine","Arc","Polygon"
// VSDK_EXPORT int vSDK_Shape_GetShapeType(Shape* _Shape, char* &_ShapeType);
int vSDK::vSDK_Shape_GetShapeType(void* Shape, char* &ShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeType)(void* Shape, char* &ShapeType);
    vSDK_Shape_GetShapeType vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeType>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeType"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, ShapeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByCircle(Shape* _Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByCircle(void* Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByCircle)(void* Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByCircle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByCircle>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, X, Y, Diameter, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByRectangle(Shape* _Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByRectangle(void* Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByRectangle)(void* Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByRectangle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByRectangle>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, CenterX, CenterY, Length, Width, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByLine(Shape* _Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByLine(void* Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByLine)(void* Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByLine vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByLine>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, StartX, StartY, EndX, EndY, LineLength, LineWidth, isRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByContinuousLine(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByContinuousLine(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetArcOrPointsByContinuousLine(void* Shape, void* &ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointsByContinuousLine)(void* Shape, void* &ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetArcOrPointsByContinuousLine vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointsByContinuousLine>(m_vSdkDllLib->resolve("vSDK_Shape_GetArcOrPointsByContinuousLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, ArcOrPoints, Count, LineLength, LineWidth, isRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //圆弧起始弧度：StartAngle,起始角度除以180.0乘以PI
 //圆弧旋转弧度：AngleRotate,旋转角度除以180.0乘以PI，正值代表逆时针，负值代表顺时针
// VSDK_EXPORT int vSDK_Shape_GetShapeDataByArc(Shape* _Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByArc(void* Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByArc)(void* Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByArc vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByArc>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, isRectangle, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByArcThreeDrop(Shape* _Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByArcThreeDrop(void* Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByArcThreeDrop)(void* Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByArcThreeDrop>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, LineLength, LineWidth, isRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByPolygon(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, bool &PositiveNegative, bool &Filled);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByPolygon(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetArcOrPointsByPolygon(void* Shape, void* &ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointsByPolygon)(void* Shape, void* &ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetArcOrPointsByPolygon vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointsByPolygon>(m_vSdkDllLib->resolve("vSDK_Shape_GetArcOrPointsByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, ArcOrPoints, Count, PositiveNegative, Filled);
    }
    return result;
}

 //与vSDK_Shape_GetArcOrPointByIndex相似
 //VSDK_EXPORT int vSDK_Shape_GetArcOrPoint(ArcOrPoint _ArcOrPoint, const int PointIndex, // double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
 //void* &_Points,三角形3个顶点坐标,vSDK_Shape_CreatePoints
// VSDK_EXPORT int vSDK_Shape_GetShapeDataByTriangle(Shape* _Shape, void* &_Points, int &Count, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByTriangle(void* Shape, void* &Points, int &Count, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByTriangle)(void* Shape, void* &Points, int &Count, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByTriangle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByTriangle>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByTriangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, Points, Count, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByCross(Shape* _Shape, double &_dX, double &_dY, double &_dSize, double &LineWidth, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByCross(void* Shape, double &dX, double &dY, double &dSize, double &LineWidth, bool &PositiveNegative, bool &Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByCross)(void* Shape, double &dX, double &dY, double &dSize, double &LineWidth, bool &PositiveNegative, bool &Filled);
    vSDK_Shape_GetShapeDataByCross vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByCross>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeDataByCross"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, dX, dY, dSize, LineWidth, PositiveNegative, Filled);
    }
    return result;
}

 //创建线段点集合
// VSDK_EXPORT int vSDK_Shape_CreatePoints(void* &_Points);
int vSDK::vSDK_Shape_CreatePoints(void* &Points)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreatePoints)(void* &Points);
    vSDK_Shape_CreatePoints vSDK_function= reinterpret_cast<vSDK_Shape_CreatePoints>(m_vSdkDllLib->resolve("vSDK_Shape_CreatePoints"));
    if(vSDK_function)
    {
        result = vSDK_function(Points);
    }
    return result;
}

 //销毁线段点集合
// VSDK_EXPORT int vSDK_Shape_DestroyPoints(void* _Points);
int vSDK::vSDK_Shape_DestroyPoints(void* Points)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_DestroyPoints)(void* Points);
    vSDK_Shape_DestroyPoints vSDK_function= reinterpret_cast<vSDK_Shape_DestroyPoints>(m_vSdkDllLib->resolve("vSDK_Shape_DestroyPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(Points);
    }
    return result;
}

 //加点坐标
// VSDK_EXPORT int vSDK_Shape_SetPointsData(void* _Points, double _dX, double _dY);
int vSDK::vSDK_Shape_SetPointsData(void* Points, double DX, double DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_SetPointsData)(void* Points, double DX, double DY);
    vSDK_Shape_SetPointsData vSDK_function= reinterpret_cast<vSDK_Shape_SetPointsData>(m_vSdkDllLib->resolve("vSDK_Shape_SetPointsData"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, DX, DY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetPointsCount(void* _Points, int &_PointsCount);
int vSDK::vSDK_Shape_GetPointsCount(void* Points, int &PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetPointsCount)(void* Points, int &PointsCount);
    vSDK_Shape_GetPointsCount vSDK_function= reinterpret_cast<vSDK_Shape_GetPointsCount>(m_vSdkDllLib->resolve("vSDK_Shape_GetPointsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, PointsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetPointByIndex(void* _Points, const int _iIndex, double &_dX, double &_dY);
int vSDK::vSDK_Shape_GetPointByIndex(void* Points, const int IIndex, double &dX, double &dY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetPointByIndex)(void* Points, const int IIndex, double &dX, double &dY);
    vSDK_Shape_GetPointByIndex vSDK_function= reinterpret_cast<vSDK_Shape_GetPointByIndex>(m_vSdkDllLib->resolve("vSDK_Shape_GetPointByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, IIndex, dX, dY);
    }
    return result;
}

 //连续线（含圆弧），多边形（含圆弧）转线段
// VSDK_EXPORT int vSDK_ContinuousLineOrPolygon_To_Points(Shape* _Shape, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
int vSDK::vSDK_ContinuousLineOrPolygon_To_Points(void* Shape, const double Degreeofaccuracy, void* Points, int &PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ContinuousLineOrPolygon_To_Points)(void* Shape, const double Degreeofaccuracy, void* Points, int &PointsCount);
    vSDK_ContinuousLineOrPolygon_To_Points vSDK_function= reinterpret_cast<vSDK_ContinuousLineOrPolygon_To_Points>(m_vSdkDllLib->resolve("vSDK_ContinuousLineOrPolygon_To_Points"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, Degreeofaccuracy, Points, PointsCount);
    }
    return result;
}

 //圆弧转线段
 //ArcOrPoints* _ArcOrPoints, 带圆弧的连续结点; const int _iCount, 结点个数；
 //const double _degree_of_accuracy精度，一般圆弧只拆分360份
 //void* _Points, 拆分的结点; int &_PointsCount, 拆分的结点个数
// VSDK_EXPORT int vSDK_ArcOrPoints_To_Points(ArcOrPoints* _ArcOrPoints, const int _iCount, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
int vSDK::vSDK_ArcOrPoints_To_Points(void* ArcOrPoints, const int ICount, const double Degreeofaccuracy, void* Points, int &PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcOrPoints_To_Points)(void* ArcOrPoints, const int ICount, const double Degreeofaccuracy, void* Points, int &PointsCount);
    vSDK_ArcOrPoints_To_Points vSDK_function= reinterpret_cast<vSDK_ArcOrPoints_To_Points>(m_vSdkDllLib->resolve("vSDK_ArcOrPoints_To_Points"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, ICount, Degreeofaccuracy, Points, PointsCount);
    }
    return result;
}

 //--------
 //vSDK_Shape_GetShapeDataByContinuousLine，vSDK_Shape_GetShapeDataByPolygon获取的 ArcOrPoint &_ArcOrPoint, int &Count
 //注意ArcOrPoints与ArcOrPoint是不同的
 //VSDK_EXPORT int vSDK_ContinuousArcOrPoint_To_Points(ArcOrPoint _ArcOrPoint, const int _iCount, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
 //获取Shape的BOX值
// VSDK_EXPORT int vSDK_Shape_GetShapeBox(Shape* _Shape, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_Shape_GetShapeBox(void* Shape, double &MinX, double &MinY, double &MaxX, double &MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeBox)(void* Shape, double &MinX, double &MinY, double &MaxX, double &MaxY);
    vSDK_Shape_GetShapeBox vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeBox>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeBox"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

 //获取Shape的面积
// VSDK_EXPORT int vSDK_Shape_GetShapeArea(Shape* _Shape, double &_Area);
int vSDK::vSDK_Shape_GetShapeArea(void* Shape, double &Area)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeArea)(void* Shape, double &Area);
    vSDK_Shape_GetShapeArea vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeArea>(m_vSdkDllLib->resolve("vSDK_Shape_GetShapeArea"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, Area);
    }
    return result;
}

 //Shape的变化函数
 //_iMirror:镜像，1:相对X轴镜像（上下），2:相对Y轴镜像（左右）
 //_dAngle_Rot:旋转角度
 //double _dOffsetX, double _dOffsetY:X,Y偏移
// VSDK_EXPORT int vSDK_Shape_Transform(Shape* _Shape, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, Shape* &_tf_Shape);
int vSDK::vSDK_Shape_Transform(void* Shape, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, void* &tfShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_Transform)(void* Shape, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, void* &tfShape);
    vSDK_Shape_Transform vSDK_function= reinterpret_cast<vSDK_Shape_Transform>(m_vSdkDllLib->resolve("vSDK_Shape_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, IMirror, DAngleRot, DOffsetX, DOffsetY, tfShape);
    }
    return result;
}

 //单点变换,double &_dX, double &_dY：需变换的坐标值，变换后的坐标值
// VSDK_EXPORT int vSDK_Point_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double &_dNewX, double &_dNewY);
int vSDK::vSDK_Point_Transform(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double &dNewX, double &dNewY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Point_Transform)(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double &dNewX, double &dNewY);
    vSDK_Point_Transform vSDK_function= reinterpret_cast<vSDK_Point_Transform>(m_vSdkDllLib->resolve("vSDK_Point_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(IMirror, DAngleRot, DOffsetX, DOffsetY, DX, DY, dNewX, dNewY);
    }
    return result;
}

 //double _dX, double _dY //圆弧中心坐标
 //double _angle_start; //圆弧结点起始弧度;
 //double _angle_Rot; //圆弧旋转弧度（正值：逆时针;负值：顺时针）;
 //double _radius; //圆弧半径
// VSDK_EXPORT int vSDK_ArcPoint_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double _angle_start, double _angle_Rot, double _radius, double &_dNewX, double &_dNewY, double &_New_angle_start, double &_New_angle_Rot);
int vSDK::vSDK_ArcPoint_Transform(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double Anglestart, double AngleRot, double Radius, double &dNewX, double &dNewY, double &Newanglestart, double &NewangleRot)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcPoint_Transform)(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double Anglestart, double AngleRot, double Radius, double &dNewX, double &dNewY, double &Newanglestart, double &NewangleRot);
    vSDK_ArcPoint_Transform vSDK_function= reinterpret_cast<vSDK_ArcPoint_Transform>(m_vSdkDllLib->resolve("vSDK_ArcPoint_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(IMirror, DAngleRot, DOffsetX, DOffsetY, DX, DY, Anglestart, AngleRot, Radius, dNewX, dNewY, Newanglestart, NewangleRot);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Points_Transform(void* _Points, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
int vSDK::vSDK_Points_Transform(void* Points, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Points_Transform)(void* Points, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);
    vSDK_Points_Transform vSDK_function= reinterpret_cast<vSDK_Points_Transform>(m_vSdkDllLib->resolve("vSDK_Points_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, ICount, IMirror, DAngleRot, DOffsetX, DOffsetY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ArcPoints_Transform(ArcOrPoints* _ArcOrPoints, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
int vSDK::vSDK_ArcPoints_Transform(void* ArcOrPoints, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcPoints_Transform)(void* ArcOrPoints, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);
    vSDK_ArcPoints_Transform vSDK_function= reinterpret_cast<vSDK_ArcPoints_Transform>(m_vSdkDllLib->resolve("vSDK_ArcPoints_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, ICount, IMirror, DAngleRot, DOffsetX, DOffsetY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CheckPointsIsRect(void* _Points, const int _iCount, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
int vSDK::vSDK_CheckPointsIsRect(void* Points, const int ICount, bool &IsRect, double &cx, double &cy, double &Length, double &Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CheckPointsIsRect)(void* Points, const int ICount, bool &IsRect, double &cx, double &cy, double &Length, double &Width);
    vSDK_CheckPointsIsRect vSDK_function= reinterpret_cast<vSDK_CheckPointsIsRect>(m_vSdkDllLib->resolve("vSDK_CheckPointsIsRect"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, ICount, IsRect, cx, cy, Length, Width);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CheckShapeIsRect(Shape* _Shape, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
int vSDK::vSDK_Shape_CheckShapeIsRect(void* Shape, bool &IsRect, double &cx, double &cy, double &Length, double &Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CheckShapeIsRect)(void* Shape, bool &IsRect, double &cx, double &cy, double &Length, double &Width);
    vSDK_Shape_CheckShapeIsRect vSDK_function= reinterpret_cast<vSDK_Shape_CheckShapeIsRect>(m_vSdkDllLib->resolve("vSDK_Shape_CheckShapeIsRect"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, IsRect, cx, cy, Length, Width);
    }
    return result;
}

 //线转连续的轮廓化点
 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
// VSDK_EXPORT int vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, void* _Points, int &_iCount);
int vSDK::vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, void* Points, int &iCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LineToContinuousPoints)(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, void* Points, int &iCount);
    vSDK_LineToContinuousPoints vSDK_function= reinterpret_cast<vSDK_LineToContinuousPoints>(m_vSdkDllLib->resolve("vSDK_LineToContinuousPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, Points, iCount);
    }
    return result;
}

//----original file----vsdkdisplay.h
    //设置获取显示对象回调函数
//VSDK_EXPORT int vSDK_Display_DisplayObjectCallBack(void *pDisplayObjectCallBack);
int vSDK::vSDK_Display_DisplayObjectCallBack(void *pDisplayObjectCallBack)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_DisplayObjectCallBack)(void *pDisplayObjectCallBack);
    vSDK_Display_DisplayObjectCallBack vSDK_function= reinterpret_cast<vSDK_Display_DisplayObjectCallBack>(m_vSdkDllLib->resolve("vSDK_Display_DisplayObjectCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(pDisplayObjectCallBack);
    }
    return result;
}

    //设置起点显示状态
//VSDK_EXPORT int vSDK_Display_SetOrign(bool bIsDisplayIn);
int vSDK::vSDK_Display_SetOrign(bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetOrign)(bool BIsDisplayIn);
    vSDK_Display_SetOrign vSDK_function= reinterpret_cast<vSDK_Display_SetOrign>(m_vSdkDllLib->resolve("vSDK_Display_SetOrign"));
    if(vSDK_function)
    {
        result = vSDK_function(BIsDisplayIn);
    }
    return result;
}

    //获取起点显示状态
//VSDK_EXPORT int vSDK_Display_GetOrign(bool *pbIsDisplayout);
int vSDK::vSDK_Display_GetOrign(bool *pbIsDisplayout)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetOrign)(bool *pbIsDisplayout);
    vSDK_Display_GetOrign vSDK_function= reinterpret_cast<vSDK_Display_GetOrign>(m_vSdkDllLib->resolve("vSDK_Display_GetOrign"));
    if(vSDK_function)
    {
        result = vSDK_function(pbIsDisplayout);
    }
    return result;
}

    //设置起点大小
//VSDK_EXPORT int vSDK_Display_SetOriginSize(int nValueIn);
int vSDK::vSDK_Display_SetOriginSize(int NValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetOriginSize)(int NValueIn);
    vSDK_Display_SetOriginSize vSDK_function= reinterpret_cast<vSDK_Display_SetOriginSize>(m_vSdkDllLib->resolve("vSDK_Display_SetOriginSize"));
    if(vSDK_function)
    {
        result = vSDK_function(NValueIn);
    }
    return result;
}

    //获取起点大小
//VSDK_EXPORT int vSDK_Display_GetOriginSize(int *pnValueIn);
int vSDK::vSDK_Display_GetOriginSize(int *pnValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetOriginSize)(int *pnValueIn);
    vSDK_Display_GetOriginSize vSDK_function= reinterpret_cast<vSDK_Display_GetOriginSize>(m_vSdkDllLib->resolve("vSDK_Display_GetOriginSize"));
    if(vSDK_function)
    {
        result = vSDK_function(pnValueIn);
    }
    return result;
}

    //设置起点颜色
//VSDK_EXPORT int vSDK_Display_SetOriginColor(TAG_COLOR tagColorIn);
int vSDK::vSDK_Display_SetOriginColor(TAG_COLOR TagColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetOriginColor)(TAG_COLOR TagColorIn);
    vSDK_Display_SetOriginColor vSDK_function= reinterpret_cast<vSDK_Display_SetOriginColor>(m_vSdkDllLib->resolve("vSDK_Display_SetOriginColor"));
    if(vSDK_function)
    {
        result = vSDK_function(TagColorIn);
    }
    return result;
}

    //获取起点颜色
//VSDK_EXPORT int vSDK_Display_GetOriginColor(PTAG_COLOR ptagColorOut);
int vSDK::vSDK_Display_GetOriginColor(void* PtagColorOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetOriginColor)(void* PtagColorOut);
    vSDK_Display_GetOriginColor vSDK_function= reinterpret_cast<vSDK_Display_GetOriginColor>(m_vSdkDllLib->resolve("vSDK_Display_GetOriginColor"));
    if(vSDK_function)
    {
        result = vSDK_function(PtagColorOut);
    }
    return result;
}

    //设置光标大小
//VSDK_EXPORT int vSDK_Display_SetCurrorSize(int nValueIn);
int vSDK::vSDK_Display_SetCurrorSize(int NValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetCurrorSize)(int NValueIn);
    vSDK_Display_SetCurrorSize vSDK_function= reinterpret_cast<vSDK_Display_SetCurrorSize>(m_vSdkDllLib->resolve("vSDK_Display_SetCurrorSize"));
    if(vSDK_function)
    {
        result = vSDK_function(NValueIn);
    }
    return result;
}

    //获取光标大小
//VSDK_EXPORT int vSDK_Display_GetCurrorSize(int *pnValueIn);
int vSDK::vSDK_Display_GetCurrorSize(int *pnValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetCurrorSize)(int *pnValueIn);
    vSDK_Display_GetCurrorSize vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorSize>(m_vSdkDllLib->resolve("vSDK_Display_GetCurrorSize"));
    if(vSDK_function)
    {
        result = vSDK_function(pnValueIn);
    }
    return result;
}

    //设置光标颜色
//VSDK_EXPORT int vSDK_Display_SetCurrorColor(TAG_COLOR tagColorIn);
int vSDK::vSDK_Display_SetCurrorColor(TAG_COLOR TagColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetCurrorColor)(TAG_COLOR TagColorIn);
    vSDK_Display_SetCurrorColor vSDK_function= reinterpret_cast<vSDK_Display_SetCurrorColor>(m_vSdkDllLib->resolve("vSDK_Display_SetCurrorColor"));
    if(vSDK_function)
    {
        result = vSDK_function(TagColorIn);
    }
    return result;
}

    //获取光标颜色
//VSDK_EXPORT int vSDK_Display_GetCurrorColor(PTAG_COLOR ptagColorOut);
int vSDK::vSDK_Display_GetCurrorColor(void* PtagColorOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetCurrorColor)(void* PtagColorOut);
    vSDK_Display_GetCurrorColor vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorColor>(m_vSdkDllLib->resolve("vSDK_Display_GetCurrorColor"));
    if(vSDK_function)
    {
        result = vSDK_function(PtagColorOut);
    }
    return result;
}

    //0# 元件ID 元件引脚数量， 元件引脚ID 1# 主体颜色，和显示状态 2# 外框颜色，和显示状态 3# 元件名称颜色，和显示状态 4# 极性颜色，和显示状态 5# 引脚颜色，和显示状态 6# 引脚名称颜色，和显示状态 7# 第一脚颜色，和显示状态 8# 引脚孔，和显示状态
//VSDK_EXPORT int vSDK_Display_Highlight2Parts(int nPartCountIn, int *aryPartIdsIn, TAG_COLOR tagBodyColorIn, bool bIsBodyDisplayIn, TAG_COLOR tagOutlineColorIn, bool bIsOutlineDisplayIn, TAG_COLOR tagPartTextColorIn, bool bIsPartTextDisplayIn, TAG_COLOR tagPolarityColor, bool bIsPolarityDisplayIn, TAG_COLOR tagPinColorIn, bool bIsPinDisplay, TAG_COLOR tagPinTextColorIn, bool bIsTextDisplayIn, TAG_COLOR tagFirstPinColorIn, bool bIsFirstPinDisplayIn, TAG_COLOR tagPinDrillColorIn, bool bIsPinDrillDisplayIn);
int vSDK::vSDK_Display_Highlight2Parts(int NPartCountIn, int *aryPartIdsIn, TAG_COLOR TagBodyColorIn, bool BIsBodyDisplayIn, TAG_COLOR TagOutlineColorIn, bool BIsOutlineDisplayIn, TAG_COLOR TagPartTextColorIn, bool BIsPartTextDisplayIn, TAG_COLOR TagPolarityColor, bool BIsPolarityDisplayIn, TAG_COLOR TagPinColorIn, bool BIsPinDisplay, TAG_COLOR TagPinTextColorIn, bool BIsTextDisplayIn, TAG_COLOR TagFirstPinColorIn, bool BIsFirstPinDisplayIn, TAG_COLOR TagPinDrillColorIn, bool BIsPinDrillDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Parts)(int NPartCountIn, int *aryPartIdsIn, TAG_COLOR TagBodyColorIn, bool BIsBodyDisplayIn, TAG_COLOR TagOutlineColorIn, bool BIsOutlineDisplayIn, TAG_COLOR TagPartTextColorIn, bool BIsPartTextDisplayIn, TAG_COLOR TagPolarityColor, bool BIsPolarityDisplayIn, TAG_COLOR TagPinColorIn, bool BIsPinDisplay, TAG_COLOR TagPinTextColorIn, bool BIsTextDisplayIn, TAG_COLOR TagFirstPinColorIn, bool BIsFirstPinDisplayIn, TAG_COLOR TagPinDrillColorIn, bool BIsPinDrillDisplayIn);
    vSDK_Display_Highlight2Parts vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Parts>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2Parts"));
    if(vSDK_function)
    {
        result = vSDK_function(NPartCountIn, aryPartIdsIn, TagBodyColorIn, BIsBodyDisplayIn, TagOutlineColorIn, BIsOutlineDisplayIn, TagPartTextColorIn, BIsPartTextDisplayIn, TagPolarityColor, BIsPolarityDisplayIn, TagPinColorIn, BIsPinDisplay, TagPinTextColorIn, BIsTextDisplayIn, TagFirstPinColorIn, BIsFirstPinDisplayIn, TagPinDrillColorIn, BIsPinDrillDisplayIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Parts();
int vSDK::vSDK_Display_UnHighlight2Parts()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Parts)();
    vSDK_Display_UnHighlight2Parts vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Parts>(m_vSdkDllLib->resolve("vSDK_Display_UnHighlight2Parts"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 1# 通过拼接信息查询到元件 元件.引脚
//VSDK_EXPORT int vSDK_Display_Highlight2PinsByFind(int nLayerIdIn, char *pcPartPinIdIn,TAG_COLOR tagPinColorIn);
int vSDK::vSDK_Display_Highlight2PinsByFind(int NLayerIdIn, char *pcPartPinIdIn, TAG_COLOR TagPinColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2PinsByFind)(int NLayerIdIn, char *pcPartPinIdIn, TAG_COLOR TagPinColorIn);
    vSDK_Display_Highlight2PinsByFind vSDK_function= reinterpret_cast<vSDK_Display_Highlight2PinsByFind>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2PinsByFind"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, pcPartPinIdIn, TagPinColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_Highlight2Pins(int nLayerIdIn, int nPartIdIn, int nHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR tagPartPinColorIn);
int vSDK::vSDK_Display_Highlight2Pins(int NLayerIdIn, int NPartIdIn, int NHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR TagPartPinColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Pins)(int NLayerIdIn, int NPartIdIn, int NHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR TagPartPinColorIn);
    vSDK_Display_Highlight2Pins vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Pins>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2Pins"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NPartIdIn, NHightPartPinIdCountIn, aryPartPinIdsIn, TagPartPinColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Pins();
int vSDK::vSDK_Display_UnHighlight2Pins()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Pins)();
    vSDK_Display_UnHighlight2Pins vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Pins>(m_vSdkDllLib->resolve("vSDK_Display_UnHighlight2Pins"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 1# 高亮网络数量，信号网络ID 2# 高亮颜色
//VSDK_EXPORT int vSDK_Display_Highlight2Signals(int nLayerIdIn, int nNetIdCountIn, int *aryNetIds, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2Signals(int NLayerIdIn, int NNetIdCountIn, int *aryNetIds, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Signals)(int NLayerIdIn, int NNetIdCountIn, int *aryNetIds, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2Signals vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Signals>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2Signals"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NNetIdCountIn, aryNetIds, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Signals();
int vSDK::vSDK_Display_UnHighlight2Signals()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Signals)();
    vSDK_Display_UnHighlight2Signals vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Signals>(m_vSdkDllLib->resolve("vSDK_Display_UnHighlight2Signals"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 层ID 1# 高亮特征数量 2# 3# 高亮特征下标，和颜色
//VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectIndex(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2FeaturesByObjectIndex(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2FeaturesByObjectIndex)(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2FeaturesByObjectIndex vSDK_function= reinterpret_cast<vSDK_Display_Highlight2FeaturesByObjectIndex>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2FeaturesByObjectIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NFeatureIndexCountIn, aryFeatureIndexs, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectId(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2FeaturesByObjectId(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2FeaturesByObjectId)(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2FeaturesByObjectId vSDK_function= reinterpret_cast<vSDK_Display_Highlight2FeaturesByObjectId>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2FeaturesByObjectId"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NFeatureIndexCountIn, aryFeatureIndexs, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Features();
int vSDK::vSDK_Display_UnHighlight2Features()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Features)();
    vSDK_Display_UnHighlight2Features vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Features>(m_vSdkDllLib->resolve("vSDK_Display_UnHighlight2Features"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //跳转到（板子物理坐标，非屏幕坐标）
//VSDK_EXPORT int vSDK_Display_Goto(double dblPointionXIn, double dblPointYIn);
int vSDK::vSDK_Display_Goto(double DblPointionXIn, double DblPointYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Goto)(double DblPointionXIn, double DblPointYIn);
    vSDK_Display_Goto vSDK_function= reinterpret_cast<vSDK_Display_Goto>(m_vSdkDllLib->resolve("vSDK_Display_Goto"));
    if(vSDK_function)
    {
        result = vSDK_function(DblPointionXIn, DblPointYIn);
    }
    return result;
}

    //刷新绘制
//VSDK_EXPORT int vSDK_Display_Refresh();
int vSDK::vSDK_Display_Refresh()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Refresh)();
    vSDK_Display_Refresh vSDK_function= reinterpret_cast<vSDK_Display_Refresh>(m_vSdkDllLib->resolve("vSDK_Display_Refresh"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //设置层显示状态
//VSDK_EXPORT int vSDK_Display_SetLayer(int nLayerIdIn, bool bIsDisplayIn);
int vSDK::vSDK_Display_SetLayer(int NLayerIdIn, bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetLayer)(int NLayerIdIn, bool BIsDisplayIn);
    vSDK_Display_SetLayer vSDK_function= reinterpret_cast<vSDK_Display_SetLayer>(m_vSdkDllLib->resolve("vSDK_Display_SetLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, BIsDisplayIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_ReloadLayer(int nLayerIdIn, bool bIsDisplayIn);
int vSDK::vSDK_Display_ReloadLayer(int NLayerIdIn, bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ReloadLayer)(int NLayerIdIn, bool BIsDisplayIn);
    vSDK_Display_ReloadLayer vSDK_function= reinterpret_cast<vSDK_Display_ReloadLayer>(m_vSdkDllLib->resolve("vSDK_Display_ReloadLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, BIsDisplayIn);
    }
    return result;
}

    //获取层显示状态
//VSDK_EXPORT int vSDK_Display_GetLayer(int nLayerIdIn, bool *pbIsDisplayOut);
int vSDK::vSDK_Display_GetLayer(int NLayerIdIn, bool *pbIsDisplayOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetLayer)(int NLayerIdIn, bool *pbIsDisplayOut);
    vSDK_Display_GetLayer vSDK_function= reinterpret_cast<vSDK_Display_GetLayer>(m_vSdkDllLib->resolve("vSDK_Display_GetLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, pbIsDisplayOut);
    }
    return result;
}

    //0# 设置层配置颜色 1# 2#
//VSDK_EXPORT int vSDK_Display_SetLayerColor(int nLayerIdIn, TAG_COLOR tagLineColorIn, TAG_COLOR tagPadColorIn, TAG_COLOR tagPolygonColorIn);
int vSDK::vSDK_Display_SetLayerColor(int NLayerIdIn, TAG_COLOR TagLineColorIn, TAG_COLOR TagPadColorIn, TAG_COLOR TagPolygonColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetLayerColor)(int NLayerIdIn, TAG_COLOR TagLineColorIn, TAG_COLOR TagPadColorIn, TAG_COLOR TagPolygonColorIn);
    vSDK_Display_SetLayerColor vSDK_function= reinterpret_cast<vSDK_Display_SetLayerColor>(m_vSdkDllLib->resolve("vSDK_Display_SetLayerColor"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, TagLineColorIn, TagPadColorIn, TagPolygonColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_GetLayerColor(int nLayerIdIn, PTAG_COLOR tagLineColorOut, PTAG_COLOR tagPadColorOut, PTAG_COLOR tagPolygonColorOut);
int vSDK::vSDK_Display_GetLayerColor(int NLayerIdIn, void* TagLineColorOut, void* TagPadColorOut, void* TagPolygonColorOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetLayerColor)(int NLayerIdIn, void* TagLineColorOut, void* TagPadColorOut, void* TagPolygonColorOut);
    vSDK_Display_GetLayerColor vSDK_function= reinterpret_cast<vSDK_Display_GetLayerColor>(m_vSdkDllLib->resolve("vSDK_Display_GetLayerColor"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, TagLineColorOut, TagPadColorOut, TagPolygonColorOut);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_SetUnit(int nUnitTypeIn);
int vSDK::vSDK_Display_SetUnit(int NUnitTypeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetUnit)(int NUnitTypeIn);
    vSDK_Display_SetUnit vSDK_function= reinterpret_cast<vSDK_Display_SetUnit>(m_vSdkDllLib->resolve("vSDK_Display_SetUnit"));
    if(vSDK_function)
    {
        result = vSDK_function(NUnitTypeIn);
    }
    return result;
}

    //获取单位类型 1mm 2mil 3inch
//VSDK_EXPORT int vSDK_Display_GetUnit(int *pnUnitTypeOut);
int vSDK::vSDK_Display_GetUnit(int *pnUnitTypeOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetUnit)(int *pnUnitTypeOut);
    vSDK_Display_GetUnit vSDK_function= reinterpret_cast<vSDK_Display_GetUnit>(m_vSdkDllLib->resolve("vSDK_Display_GetUnit"));
    if(vSDK_function)
    {
        result = vSDK_function(pnUnitTypeOut);
    }
    return result;
}

    //放大
//VSDK_EXPORT int vSDK_Display_ZoomIn();
int vSDK::vSDK_Display_ZoomIn()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ZoomIn)();
    vSDK_Display_ZoomIn vSDK_function= reinterpret_cast<vSDK_Display_ZoomIn>(m_vSdkDllLib->resolve("vSDK_Display_ZoomIn"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //缩小
//VSDK_EXPORT int vSDK_Display_ZoomOut();
int vSDK::vSDK_Display_ZoomOut()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ZoomOut)();
    vSDK_Display_ZoomOut vSDK_function= reinterpret_cast<vSDK_Display_ZoomOut>(m_vSdkDllLib->resolve("vSDK_Display_ZoomOut"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 框选显示 左下角，右上角坐标 1#
//VSDK_EXPORT int vSDK_Display_ZoomWindows(double dblLeftDownXIn, double dblLeftDownYIn, double dblRightUpXIn, double dblRightUpYIn);
int vSDK::vSDK_Display_ZoomWindows(double DblLeftDownXIn, double DblLeftDownYIn, double DblRightUpXIn, double DblRightUpYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ZoomWindows)(double DblLeftDownXIn, double DblLeftDownYIn, double DblRightUpXIn, double DblRightUpYIn);
    vSDK_Display_ZoomWindows vSDK_function= reinterpret_cast<vSDK_Display_ZoomWindows>(m_vSdkDllLib->resolve("vSDK_Display_ZoomWindows"));
    if(vSDK_function)
    {
        result = vSDK_function(DblLeftDownXIn, DblLeftDownYIn, DblRightUpXIn, DblRightUpYIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_ZoomHome();
int vSDK::vSDK_Display_ZoomHome()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ZoomHome)();
    vSDK_Display_ZoomHome vSDK_function= reinterpret_cast<vSDK_Display_ZoomHome>(m_vSdkDllLib->resolve("vSDK_Display_ZoomHome"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //设置角度 1:0 2:90 3:180 4:270
//VSDK_EXPORT int vSDK_Display_SetAngle(int nAngleTypeIn);
int vSDK::vSDK_Display_SetAngle(int NAngleTypeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetAngle)(int NAngleTypeIn);
    vSDK_Display_SetAngle vSDK_function= reinterpret_cast<vSDK_Display_SetAngle>(m_vSdkDllLib->resolve("vSDK_Display_SetAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(NAngleTypeIn);
    }
    return result;
}

    //获取角度 1:0 2:90 3:180 4:270
//VSDK_EXPORT int vSDK_Display_GetAngle(int *pnAngleTypeOut);
int vSDK::vSDK_Display_GetAngle(int *pnAngleTypeOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetAngle)(int *pnAngleTypeOut);
    vSDK_Display_GetAngle vSDK_function= reinterpret_cast<vSDK_Display_GetAngle>(m_vSdkDllLib->resolve("vSDK_Display_GetAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(pnAngleTypeOut);
    }
    return result;
}

    //设置正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
//VSDK_EXPORT int vSDK_Display_SetSide(int nSideIn);
int vSDK::vSDK_Display_SetSide(int NSideIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSide)(int NSideIn);
    vSDK_Display_SetSide vSDK_function= reinterpret_cast<vSDK_Display_SetSide>(m_vSdkDllLib->resolve("vSDK_Display_SetSide"));
    if(vSDK_function)
    {
        result = vSDK_function(NSideIn);
    }
    return result;
}

    //获取正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
//VSDK_EXPORT int vSDK_Display_GetSide(int *pnSideout);
int vSDK::vSDK_Display_GetSide(int *pnSideout)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSide)(int *pnSideout);
    vSDK_Display_GetSide vSDK_function= reinterpret_cast<vSDK_Display_GetSide>(m_vSdkDllLib->resolve("vSDK_Display_GetSide"));
    if(vSDK_function)
    {
        result = vSDK_function(pnSideout);
    }
    return result;
}

    //设置元件显示状态 false:不显示 true:显示
//VSDK_EXPORT int vSDK_Display_SetPartDisplay(bool bIsDisplayIn);
int vSDK::vSDK_Display_SetPartDisplay(bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPartDisplay)(bool BIsDisplayIn);
    vSDK_Display_SetPartDisplay vSDK_function= reinterpret_cast<vSDK_Display_SetPartDisplay>(m_vSdkDllLib->resolve("vSDK_Display_SetPartDisplay"));
    if(vSDK_function)
    {
        result = vSDK_function(BIsDisplayIn);
    }
    return result;
}

    //获取元件显示状态 false:不显示 true:显示
//VSDK_EXPORT int vSDK_Display_GetPartDisplay(bool *pbIsDisplayOut);
int vSDK::vSDK_Display_GetPartDisplay(bool *pbIsDisplayOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetPartDisplay)(bool *pbIsDisplayOut);
    vSDK_Display_GetPartDisplay vSDK_function= reinterpret_cast<vSDK_Display_GetPartDisplay>(m_vSdkDllLib->resolve("vSDK_Display_GetPartDisplay"));
    if(vSDK_function)
    {
        result = vSDK_function(pbIsDisplayOut);
    }
    return result;
}

    //0# 测距 起始点，结束点 1#
//VSDK_EXPORT int vSDK_Display_Measure(double dblStartXIn, double dblStartYIn, double dblEndXIn, double dblEndYIn);
int vSDK::vSDK_Display_Measure(double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Measure)(double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn);
    vSDK_Display_Measure vSDK_function= reinterpret_cast<vSDK_Display_Measure>(m_vSdkDllLib->resolve("vSDK_Display_Measure"));
    if(vSDK_function)
    {
        result = vSDK_function(DblStartXIn, DblStartYIn, DblEndXIn, DblEndYIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_SetObjectMode(int nObjectModeIn);
int vSDK::vSDK_Display_SetObjectMode(int NObjectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetObjectMode)(int NObjectModeIn);
    vSDK_Display_SetObjectMode vSDK_function= reinterpret_cast<vSDK_Display_SetObjectMode>(m_vSdkDllLib->resolve("vSDK_Display_SetObjectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(NObjectModeIn);
    }
    return result;
}

    //获取绘制模式
//VSDK_EXPORT int vSDK_Display_GetObjectMode(int *pnObjectModeIn);
int vSDK::vSDK_Display_GetObjectMode(int *pnObjectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetObjectMode)(int *pnObjectModeIn);
    vSDK_Display_GetObjectMode vSDK_function= reinterpret_cast<vSDK_Display_GetObjectMode>(m_vSdkDllLib->resolve("vSDK_Display_GetObjectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(pnObjectModeIn);
    }
    return result;
}

    //设置选择模式
//VSDK_EXPORT int vSDK_Display_SetSelectMode(int nSelectModeIn);
int vSDK::vSDK_Display_SetSelectMode(int NSelectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSelectMode)(int NSelectModeIn);
    vSDK_Display_SetSelectMode vSDK_function= reinterpret_cast<vSDK_Display_SetSelectMode>(m_vSdkDllLib->resolve("vSDK_Display_SetSelectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(NSelectModeIn);
    }
    return result;
}

    //获取绘制模式
//VSDK_EXPORT int vSDK_Display_GetSelectMode(int *pnSelectModeIn);
int vSDK::vSDK_Display_GetSelectMode(int *pnSelectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectMode)(int *pnSelectModeIn);
    vSDK_Display_GetSelectMode vSDK_function= reinterpret_cast<vSDK_Display_GetSelectMode>(m_vSdkDllLib->resolve("vSDK_Display_GetSelectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(pnSelectModeIn);
    }
    return result;
}

//VSDK_EXPORT int vSKD_Display_GetDisplayObject(void **pDisplayObjectOut);
int vSDK::vSKD_Display_GetDisplayObject(void** PDisplayObjectOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSKD_Display_GetDisplayObject)(void** PDisplayObjectOut);
    vSKD_Display_GetDisplayObject vSDK_function= reinterpret_cast<vSKD_Display_GetDisplayObject>(m_vSdkDllLib->resolve("vSKD_Display_GetDisplayObject"));
    if(vSDK_function)
    {
        result = vSDK_function(PDisplayObjectOut);
    }
    return result;
}

    //元件选择集
//VSDK_EXPORT int vSDK_Display_GetSelectPartObject(PTAG_SELECTED_BOARD_PARTS pSelectedPartsOut);
int vSDK::vSDK_Display_GetSelectPartObject(void* PSelectedPartsOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectPartObject)(void* PSelectedPartsOut);
    vSDK_Display_GetSelectPartObject vSDK_function= reinterpret_cast<vSDK_Display_GetSelectPartObject>(m_vSdkDllLib->resolve("vSDK_Display_GetSelectPartObject"));
    if(vSDK_function)
    {
        result = vSDK_function(PSelectedPartsOut);
    }
    return result;
}

    //获取pin/via选择集
//VSDK_EXPORT int vSDK_Display_GetSelectPartPinsObjects(PTAG_SELECTED_BOARD_PART_PIN pSelectedPartPinsOut);
int vSDK::vSDK_Display_GetSelectPartPinsObjects(void* PSelectedPartPinsOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectPartPinsObjects)(void* PSelectedPartPinsOut);
    vSDK_Display_GetSelectPartPinsObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectPartPinsObjects>(m_vSdkDllLib->resolve("vSDK_Display_GetSelectPartPinsObjects"));
    if(vSDK_function)
    {
        result = vSDK_function(PSelectedPartPinsOut);
    }
    return result;
}

    //获取信号选择集
//VSDK_EXPORT int vSDK_Display_GetSelectSignalsObjects(PTAG_SELECTED_BOARD_SIGNALS pSelectedSignalsOut);
int vSDK::vSDK_Display_GetSelectSignalsObjects(void* PSelectedSignalsOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectSignalsObjects)(void* PSelectedSignalsOut);
    vSDK_Display_GetSelectSignalsObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectSignalsObjects>(m_vSdkDllLib->resolve("vSDK_Display_GetSelectSignalsObjects"));
    if(vSDK_function)
    {
        result = vSDK_function(PSelectedSignalsOut);
    }
    return result;
}

    //获取特征选择集
//VSDK_EXPORT int vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES pSelectedFeaturesOut);
int vSDK::vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES PSelectedFeaturesOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectFeatureObjects)(PTAG_SELECTED_BOARD_FEATURES PSelectedFeaturesOut);
    vSDK_Display_GetSelectFeatureObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectFeatureObjects>(m_vSdkDllLib->resolve("vSDK_Display_GetSelectFeatureObjects"));
    if(vSDK_function)
    {
        result = vSDK_function(PSelectedFeaturesOut);
    }
    return result;
}

//20240705 add ui fh
//VSDK_EXPORT int vSDK_Display_SetMulipleShapeButtonStatus(bool bMulipleShapeIn);                           //设置多选按钮状态
//VSDK_EXPORT int vSDK_Display_SetPolygonShapeButtonStatus(bool bPolygonShapeButtonStatusIn);               //设置多边形按钮状态
//VSDK_EXPORT int vSDK_Display_SetPadShapeButtonStatus(bool bPadShapeButtonStatusIn);                       //设置焊盘按钮状态
//VSDK_EXPORT int vSDK_Display_SetLineShapeButtonStatus(bool bLineShapeButtonStatusIn);                     //设置线按钮状态
//VSDK_EXPORT int vSDK_Display_SetFlashButtonStatus(bool bFlashButtonStatusIn);                             //设置闪烁按钮状态
//VSDK_EXPORT int vSDK_Display_SetMeasureButtonStatus(bool bMeasureButtonStatusIn);                         //设置测量按钮状态
////VSDK_EXPORT int vSDK_Display_UpdatePcbList(int nIndexIn);                                               // 2024070901FH 变更VSDK_EXPORT int vSDK_Display_SelectedPcbListBoardByIndex(int nIndexIn); //pvblist切换board 下标从0开始
//VSDK_EXPORT int vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn,bool bIsShowIn);              //pvblist切换board 下标从0开始
//VSDK_EXPORT int vSDK_Display_PartSetting(PTAG_PART_SETTING pPartSettingIn);                               //设置元件配置
//VSDK_EXPORT int vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn);                            //设置回调：鼠标选择操作后通知设置的该回调函数
//2024070901FH 变更 入参修改   状态： 0：禁用 1：启用 2：选中状态
    //pvblist切换board 下标从0开始
//VSDK_EXPORT int vSDK_Display_SelectedPcbListBoardByIndex(int nIndexIn);
int vSDK::vSDK_Display_SelectedPcbListBoardByIndex(int NIndexIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SelectedPcbListBoardByIndex)(int NIndexIn);
    vSDK_Display_SelectedPcbListBoardByIndex vSDK_function= reinterpret_cast<vSDK_Display_SelectedPcbListBoardByIndex>(m_vSdkDllLib->resolve("vSDK_Display_SelectedPcbListBoardByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(NIndexIn);
    }
    return result;
}

    //设置多选按钮状态
//VSDK_EXPORT int vSDK_Display_SetMulipleShapeButtonStatus(int nMulipleShapeIn);
int vSDK::vSDK_Display_SetMulipleShapeButtonStatus(int NMulipleShapeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetMulipleShapeButtonStatus)(int NMulipleShapeIn);
    vSDK_Display_SetMulipleShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetMulipleShapeButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetMulipleShapeButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NMulipleShapeIn);
    }
    return result;
}

    //设置多边形按钮状态
//VSDK_EXPORT int vSDK_Display_SetPolygonShapeButtonStatus(int nPolygonShapeButtonStatusIn);
int vSDK::vSDK_Display_SetPolygonShapeButtonStatus(int NPolygonShapeButtonStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPolygonShapeButtonStatus)(int NPolygonShapeButtonStatusIn);
    vSDK_Display_SetPolygonShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetPolygonShapeButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetPolygonShapeButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NPolygonShapeButtonStatusIn);
    }
    return result;
}

    //设置焊盘按钮状态
//VSDK_EXPORT int vSDK_Display_SetPadShapeButtonStatus(int nPadShapeButtonStatusIn);
int vSDK::vSDK_Display_SetPadShapeButtonStatus(int NPadShapeButtonStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPadShapeButtonStatus)(int NPadShapeButtonStatusIn);
    vSDK_Display_SetPadShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetPadShapeButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetPadShapeButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NPadShapeButtonStatusIn);
    }
    return result;
}

    //设置线按钮状态
//VSDK_EXPORT int vSDK_Display_SetLineShapeButtonStatus(int nLineShapeButtonStatusIn);
int vSDK::vSDK_Display_SetLineShapeButtonStatus(int NLineShapeButtonStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetLineShapeButtonStatus)(int NLineShapeButtonStatusIn);
    vSDK_Display_SetLineShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetLineShapeButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetLineShapeButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NLineShapeButtonStatusIn);
    }
    return result;
}

    //设置闪烁按钮状态
//VSDK_EXPORT int vSDK_Display_SetFlashButtonStatus(int nFlashButtonStatusIn);
int vSDK::vSDK_Display_SetFlashButtonStatus(int NFlashButtonStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetFlashButtonStatus)(int NFlashButtonStatusIn);
    vSDK_Display_SetFlashButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetFlashButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetFlashButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NFlashButtonStatusIn);
    }
    return result;
}

    //设置测量按钮状态
//VSDK_EXPORT int vSDK_Display_SetMeasureButtonStatus(int nMeasureButtonStatusIn);
int vSDK::vSDK_Display_SetMeasureButtonStatus(int NMeasureButtonStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetMeasureButtonStatus)(int NMeasureButtonStatusIn);
    vSDK_Display_SetMeasureButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetMeasureButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetMeasureButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NMeasureButtonStatusIn);
    }
    return result;
}

    //pvblist切换board 下标从0开始
//VSDK_EXPORT int vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn,bool bIsShowIn);
int vSDK::vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn, bool BIsShowIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_AutoDisplayLayerByLayerName)(char *playerNameIn, bool BIsShowIn);
    vSDK_Display_AutoDisplayLayerByLayerName vSDK_function= reinterpret_cast<vSDK_Display_AutoDisplayLayerByLayerName>(m_vSdkDllLib->resolve("vSDK_Display_AutoDisplayLayerByLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(playerNameIn, BIsShowIn);
    }
    return result;
}

    //设置元件配置
//VSDK_EXPORT int vSDK_Display_PartSetting(PTAG_PART_SETTING pPartSettingIn);
int vSDK::vSDK_Display_PartSetting(void* PPartSettingIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_PartSetting)(void* PPartSettingIn);
    vSDK_Display_PartSetting vSDK_function= reinterpret_cast<vSDK_Display_PartSetting>(m_vSdkDllLib->resolve("vSDK_Display_PartSetting"));
    if(vSDK_function)
    {
        result = vSDK_function(PPartSettingIn);
    }
    return result;
}

    //设置回调：鼠标选择操作后通知设置的该回调函数
//VSDK_EXPORT int vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn);
int vSDK::vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSelectedCallBack)(void *pCallbackBySelectedIn);
    vSDK_Display_SetSelectedCallBack vSDK_function= reinterpret_cast<vSDK_Display_SetSelectedCallBack>(m_vSdkDllLib->resolve("vSDK_Display_SetSelectedCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(pCallbackBySelectedIn);
    }
    return result;
}

//2024070901FH 新增 绘制自定义数据
    //停止绘制自定义图形/文字
//VSDK_EXPORT int vSDK_Display_StopCustomPainter();
int vSDK::vSDK_Display_StopCustomPainter()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_StopCustomPainter)();
    vSDK_Display_StopCustomPainter vSDK_function= reinterpret_cast<vSDK_Display_StopCustomPainter>(m_vSdkDllLib->resolve("vSDK_Display_StopCustomPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //开始绘制自定义图形/文字
//VSDK_EXPORT int vSDK_Display_StartCustomPainter();
int vSDK::vSDK_Display_StartCustomPainter()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_StartCustomPainter)();
    vSDK_Display_StartCustomPainter vSDK_function= reinterpret_cast<vSDK_Display_StartCustomPainter>(m_vSdkDllLib->resolve("vSDK_Display_StartCustomPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# std::vector<TAG_PREVIEWSHAPE_DATA> * 1# std::vector<PartDrawText> * 2# std::map<int, TAG_COLOR> int:DShapeGroup.pad_trace_polygon字段指定颜色类型 3# std::map<int, TAG_COLOR> int:PartDrawText.type字段指定颜色类型
//VSDK_EXPORT int vSDK_Display_SetCustomPaintedDatas(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn);
int vSDK::vSDK_Display_SetCustomPaintedDatas(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetCustomPaintedDatas)(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn);
    vSDK_Display_SetCustomPaintedDatas vSDK_function= reinterpret_cast<vSDK_Display_SetCustomPaintedDatas>(m_vSdkDllLib->resolve("vSDK_Display_SetCustomPaintedDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(pVPaintedDatasIn, pMapPaintedDatasConfigIn, pVTextDatasIn, pMapTextDatasConfigIn);
    }
    return result;
}

//2024071801 设置预览图形
    //停止绘制自定义图形/文字
//VSDK_EXPORT int vSDK_Display_StopPreviewPainter();
int vSDK::vSDK_Display_StopPreviewPainter()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_StopPreviewPainter)();
    vSDK_Display_StopPreviewPainter vSDK_function= reinterpret_cast<vSDK_Display_StopPreviewPainter>(m_vSdkDllLib->resolve("vSDK_Display_StopPreviewPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //开始绘制自定义图形/文字
//VSDK_EXPORT int vSDK_Display_StartPreviewPainter();
int vSDK::vSDK_Display_StartPreviewPainter()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_StartPreviewPainter)();
    vSDK_Display_StartPreviewPainter vSDK_function= reinterpret_cast<vSDK_Display_StartPreviewPainter>(m_vSdkDllLib->resolve("vSDK_Display_StartPreviewPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# std::vector<DShapeGroup> *pvCustomPaintedShapeDatasIn 1# 绘制图形颜色 2# std::vector<PartDrawText> *pvCustomPaintedTextDatasIn 3# 绘制字体颜色 4# 5# 设置预览图形/图形配置/文字/文字配置 dblMouseflowPositionXIn、dblMouseflowPositionYIn 鼠标跟随的图形x、y坐标
//VSDK_EXPORT int vSDK_Display_SetPreviewPaintedDatas(void *pVShpaePaintedDatasIn, TAG_COLOR tagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR tagTextPaintedColorIn, double dblMouseflowPositionXIn, double dblMouseflowPositionYIn);
int vSDK::vSDK_Display_SetPreviewPaintedDatas(void *pVShpaePaintedDatasIn, TAG_COLOR TagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR TagTextPaintedColorIn, double DblMouseflowPositionXIn, double DblMouseflowPositionYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPreviewPaintedDatas)(void *pVShpaePaintedDatasIn, TAG_COLOR TagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR TagTextPaintedColorIn, double DblMouseflowPositionXIn, double DblMouseflowPositionYIn);
    vSDK_Display_SetPreviewPaintedDatas vSDK_function= reinterpret_cast<vSDK_Display_SetPreviewPaintedDatas>(m_vSdkDllLib->resolve("vSDK_Display_SetPreviewPaintedDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(pVShpaePaintedDatasIn, TagShapePaintedColorIn, pVTextDatasIn, TagTextPaintedColorIn, DblMouseflowPositionXIn, DblMouseflowPositionYIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_SetPreviewSelectedPositionCallBack(void *pFuncPreviewSelectedPositionCallBackIn);
int vSDK::vSDK_Display_SetPreviewSelectedPositionCallBack(void *pFuncPreviewSelectedPositionCallBackIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPreviewSelectedPositionCallBack)(void *pFuncPreviewSelectedPositionCallBackIn);
    vSDK_Display_SetPreviewSelectedPositionCallBack vSDK_function= reinterpret_cast<vSDK_Display_SetPreviewSelectedPositionCallBack>(m_vSdkDllLib->resolve("vSDK_Display_SetPreviewSelectedPositionCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(pFuncPreviewSelectedPositionCallBackIn);
    }
    return result;
}

//2024072901 获取光标坐标
    //获取光标坐标
//VSDK_EXPORT int vSDK_Display_GetCurrorPosition(double *dblPositionXOut, double *dblPositionYOut);
int vSDK::vSDK_Display_GetCurrorPosition(double *dblPositionXOut, double *dblPositionYOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetCurrorPosition)(double *dblPositionXOut, double *dblPositionYOut);
    vSDK_Display_GetCurrorPosition vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorPosition>(m_vSdkDllLib->resolve("vSDK_Display_GetCurrorPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(dblPositionXOut, dblPositionYOut);
    }
    return result;
}

//2024081501 更改获取选择集出参
//VSDK_EXPORT int vSDK_Display_GetSelectPartObject(PTAG_SELECTED_BOARD_PARTS pSelectedPartsOut);                  //元件选择集
//VSDK_EXPORT int vSDK_Display_GetSelectPartPinsObjects(PTAG_SELECTED_BOARD_PART_PIN pSelectedPartPinsOut);       //获取pin/via选择集
//VSDK_EXPORT int vSDK_Display_GetSelectSignalsObjects(PTAG_SELECTED_BOARD_SIGNALS pSelectedSignalsOut);          //获取信号选择集
//VSDK_EXPORT int vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES pSelectedFeaturesOut);  //获取特征选择集
//2024082201 绘制层正反面
    //0# 1#
//VSDK_EXPORT int vSDK_Display_GetLayerTopAndBottomPainted(int nLayerCountIn, int *paryLayerIdsIn, void *pFUNC_ResaveImageCallBackIn);
int vSDK::vSDK_Display_GetLayerTopAndBottomPainted(int NLayerCountIn, int *paryLayerIdsIn, void *pFUNCResaveImageCallBackIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetLayerTopAndBottomPainted)(int NLayerCountIn, int *paryLayerIdsIn, void *pFUNCResaveImageCallBackIn);
    vSDK_Display_GetLayerTopAndBottomPainted vSDK_function= reinterpret_cast<vSDK_Display_GetLayerTopAndBottomPainted>(m_vSdkDllLib->resolve("vSDK_Display_GetLayerTopAndBottomPainted"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerCountIn, paryLayerIdsIn, pFUNCResaveImageCallBackIn);
    }
    return result;
}

    //0# 是否生效 fale清空绘制，true设置该次绘制 1# 测距 起始点，结束点 2#
//VSDK_EXPORT int vSDK_Display_Set2PositionMeasure(bool bIsExecute, double dblStartXIn, double dblStartYIn, double dblEndXIn, double dblEndYIn);
int vSDK::vSDK_Display_Set2PositionMeasure(bool BIsExecute, double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Set2PositionMeasure)(bool BIsExecute, double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn);
    vSDK_Display_Set2PositionMeasure vSDK_function= reinterpret_cast<vSDK_Display_Set2PositionMeasure>(m_vSdkDllLib->resolve("vSDK_Display_Set2PositionMeasure"));
    if(vSDK_function)
    {
        result = vSDK_function(BIsExecute, DblStartXIn, DblStartYIn, DblEndXIn, DblEndYIn);
    }
    return result;
}

    //0# 批量设置层列表-显示状态 显示/取消 1# 板子和层信息
//VSDK_EXPORT int vSDK_Display_SetLayersShowStatus(int nBoardCountIn, PTAG_BOARD_LAYER_SHOWSTATUS pAryLayerShowStatusIn);
int vSDK::vSDK_Display_SetLayersShowStatus(int NBoardCountIn, void* PAryLayerShowStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetLayersShowStatus)(int NBoardCountIn, void* PAryLayerShowStatusIn);
    vSDK_Display_SetLayersShowStatus vSDK_function= reinterpret_cast<vSDK_Display_SetLayersShowStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetLayersShowStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NBoardCountIn, PAryLayerShowStatusIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_GetDrawWindowInfo(PTAG_DRAW_WINDOWINFO pTagDrawWindowInfoOut);
int vSDK::vSDK_Display_GetDrawWindowInfo(void* PTagDrawWindowInfoOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetDrawWindowInfo)(void* PTagDrawWindowInfoOut);
    vSDK_Display_GetDrawWindowInfo vSDK_function= reinterpret_cast<vSDK_Display_GetDrawWindowInfo>(m_vSdkDllLib->resolve("vSDK_Display_GetDrawWindowInfo"));
    if(vSDK_function)
    {
        result = vSDK_function(PTagDrawWindowInfoOut);
    }
    return result;
}

    //0# 输出层到PDF 1# 导出PDF数量 2# 导出PDF信息
//VSDK_EXPORT int vSDK_Display_OutPutBoardLayersToPDF(const char *pExportPathIn, int nPDFGroupsCountIn, PTAG_PDF_GOURPINFO pAryPDFGroupDatasIn);
int vSDK::vSDK_Display_OutPutBoardLayersToPDF(const char *pExportPathIn, int NPDFGroupsCountIn, void* PAryPDFGroupDatasIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_OutPutBoardLayersToPDF)(const char *pExportPathIn, int NPDFGroupsCountIn, void* PAryPDFGroupDatasIn);
    vSDK_Display_OutPutBoardLayersToPDF vSDK_function= reinterpret_cast<vSDK_Display_OutPutBoardLayersToPDF>(m_vSdkDllLib->resolve("vSDK_Display_OutPutBoardLayersToPDF"));
    if(vSDK_function)
    {
        result = vSDK_function(pExportPathIn, NPDFGroupsCountIn, PAryPDFGroupDatasIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_MergePDFFiles(int nPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn);
int vSDK::vSDK_Display_MergePDFFiles(int NPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_MergePDFFiles)(int NPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn);
    vSDK_Display_MergePDFFiles vSDK_function= reinterpret_cast<vSDK_Display_MergePDFFiles>(m_vSdkDllLib->resolve("vSDK_Display_MergePDFFiles"));
    if(vSDK_function)
    {
        result = vSDK_function(NPDFFileCountsIn,  pAryStrPDFFilePathsIn, pstrMergePDFFilePathIn);
    }
    return result;
}

    //板子和层信息
//VSDK_EXPORT int vSDK_Display_ReloadLayersAndSetStatus(PTAG_BOARD_LAYER_SHOWSTATUS pAryLayerShowStatusIn);
int vSDK::vSDK_Display_ReloadLayersAndSetStatus(void* PAryLayerShowStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ReloadLayersAndSetStatus)(void* PAryLayerShowStatusIn);
    vSDK_Display_ReloadLayersAndSetStatus vSDK_function= reinterpret_cast<vSDK_Display_ReloadLayersAndSetStatus>(m_vSdkDllLib->resolve("vSDK_Display_ReloadLayersAndSetStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(PAryLayerShowStatusIn);
    }
    return result;
}

//20241203
//VSDK_EXPORT int vSDK_Display_AddPcbContext();
int vSDK::vSDK_Display_AddPcbContext()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_AddPcbContext)();
    vSDK_Display_AddPcbContext vSDK_function= reinterpret_cast<vSDK_Display_AddPcbContext>(m_vSdkDllLib->resolve("vSDK_Display_AddPcbContext"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

//获取全局配置---背景色
//VSDK_EXPORT int vSDK_Display_GetGlobalSettingBackGroundColor(TAG_COLOR &tagBackGroundColorOut);
int vSDK::vSDK_Display_GetGlobalSettingBackGroundColor(TAG_COLOR TagBackGroundColorOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetGlobalSettingBackGroundColor)(TAG_COLOR TagBackGroundColorOut);
    vSDK_Display_GetGlobalSettingBackGroundColor vSDK_function= reinterpret_cast<vSDK_Display_GetGlobalSettingBackGroundColor>(m_vSdkDllLib->resolve("vSDK_Display_GetGlobalSettingBackGroundColor"));
    if(vSDK_function)
    {
        result = vSDK_function(TagBackGroundColorOut);
    }
    return result;
}

//获取全局配置---高亮色
//VSDK_EXPORT int vSDK_Display_GetGlobalSettingHighlightColor(TAG_COLOR &tagHighlightColorOut);
int vSDK::vSDK_Display_GetGlobalSettingHighlightColor(TAG_COLOR &TagHighlightColorOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetGlobalSettingHighlightColor)(TAG_COLOR &TagHighlightColorOut);
    vSDK_Display_GetGlobalSettingHighlightColor vSDK_function= reinterpret_cast<vSDK_Display_GetGlobalSettingHighlightColor>(m_vSdkDllLib->resolve("vSDK_Display_GetGlobalSettingHighlightColor"));
    if(vSDK_function)
    {
        result = vSDK_function(TagHighlightColorOut);
    }
    return result;
}

//获取全局配置---元件配置
    //0# 1# 2# 3# 4# 5# 6# 7# 8#
//VSDK_EXPORT int vSDK_Display_GetGlobalSettingPartSetting(TAG_COLOR &tagMainBodyColorOut, bool &bMainBodyShowStatusOut, TAG_COLOR &tagOutlineColorOut, bool &bOutlineShowStatusOut, TAG_COLOR &tagPartNameColorOut, bool &bPartNameShowStatusOut, TAG_COLOR &tagPolarityColorOut, bool &bPolarityShowStatusOut, TAG_COLOR &tagOtherPinColorOut, bool &bOtherPinShowStatusOut, TAG_COLOR &tagPinNameColorOut, bool &bPinNameShowStatusOut, TAG_COLOR &tagFirstPinColorOut, TAG_COLOR &tagPolarityPinColorOut, TAG_COLOR &tagPinHoleColorOut, bool &bPinHoleShowStatusOut);
int vSDK::vSDK_Display_GetGlobalSettingPartSetting(TAG_COLOR TagMainBodyColorOut, bool &bMainBodyShowStatusOut, TAG_COLOR TagOutlineColorOut, bool &bOutlineShowStatusOut, TAG_COLOR TagPartNameColorOut, bool &bPartNameShowStatusOut, TAG_COLOR TagPolarityColorOut, bool &bPolarityShowStatusOut, TAG_COLOR TagOtherPinColorOut, bool &bOtherPinShowStatusOut, TAG_COLOR TagPinNameColorOut, bool &bPinNameShowStatusOut, TAG_COLOR TagFirstPinColorOut, TAG_COLOR TagPolarityPinColorOut, TAG_COLOR TagPinHoleColorOut, bool &bPinHoleShowStatusOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetGlobalSettingPartSetting)(TAG_COLOR TagMainBodyColorOut, bool &bMainBodyShowStatusOut, TAG_COLOR TagOutlineColorOut, bool &bOutlineShowStatusOut, TAG_COLOR TagPartNameColorOut, bool &bPartNameShowStatusOut, TAG_COLOR TagPolarityColorOut, bool &bPolarityShowStatusOut, TAG_COLOR TagOtherPinColorOut, bool &bOtherPinShowStatusOut, TAG_COLOR TagPinNameColorOut, bool &bPinNameShowStatusOut, TAG_COLOR TagFirstPinColorOut, TAG_COLOR TagPolarityPinColorOut, TAG_COLOR TagPinHoleColorOut, bool &bPinHoleShowStatusOut);
    vSDK_Display_GetGlobalSettingPartSetting vSDK_function= reinterpret_cast<vSDK_Display_GetGlobalSettingPartSetting>(m_vSdkDllLib->resolve("vSDK_Display_GetGlobalSettingPartSetting"));
    if(vSDK_function)
    {
        result = vSDK_function(TagMainBodyColorOut, bMainBodyShowStatusOut, TagOutlineColorOut, bOutlineShowStatusOut, TagPartNameColorOut, bPartNameShowStatusOut, TagPolarityColorOut, bPolarityShowStatusOut, TagOtherPinColorOut, bOtherPinShowStatusOut, TagPinNameColorOut, bPinNameShowStatusOut, TagFirstPinColorOut, TagPolarityPinColorOut, TagPinHoleColorOut, bPinHoleShowStatusOut);
    }
    return result;
}

    //0# 单组图形碰撞 碰撞图形数据 1# 2# 比较结果图形下标A（pShapeDatasIn.m_nGroupIndex下标） 3# 比较结果图形下标B（pShapeDatasIn.m_nGroupIndex下标）
//VSDK_EXPORT int vSDK_Calc_ShapesTouch(std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasIn, PTAG_CALC_COLLISION_DATA pLayerBoudingIn, std::vector<int> *pATouchOut, std::vector<int> *pBTouchOut);
int vSDK::vSDK_Calc_ShapesTouch(void *pShapeDatasIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Calc_ShapesTouch)(void *pShapeDatasIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut);
    vSDK_Calc_ShapesTouch vSDK_function= reinterpret_cast<vSDK_Calc_ShapesTouch>(m_vSdkDllLib->resolve("vSDK_Calc_ShapesTouch"));
    if(vSDK_function)
    {
        result = vSDK_function(pShapeDatasIn, PLayerBoudingIn, pATouchOut, pBTouchOut);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Calc_ShapesTouchGroup(std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasAIn, std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasBIn, PTAG_CALC_COLLISION_DATA pLayerBoudingIn, std::vector<int> *pATouchOut, std::vector<int> *pBTouchOut);
int vSDK::vSDK_Calc_ShapesTouchGroup(void *pShapeDatasAIn, void *pShapeDatasBIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Calc_ShapesTouchGroup)(void *pShapeDatasAIn, void *pShapeDatasBIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut);
    vSDK_Calc_ShapesTouchGroup vSDK_function= reinterpret_cast<vSDK_Calc_ShapesTouchGroup>(m_vSdkDllLib->resolve("vSDK_Calc_ShapesTouchGroup"));
    if(vSDK_function)
    {
        result = vSDK_function(pShapeDatasAIn, pShapeDatasBIn, PLayerBoudingIn, pATouchOut, pBTouchOut);
    }
    return result;
}

//接口修改 添加nDependentLayerShowStatusIn参数：是否依赖层开关显示高亮内容 0 不依赖层显示高亮  1依赖层显示高亮 2025042201
//VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectIdGroups(int nDependentLayerShowStatusIn, int nLayerCountIn,
//                                                                PTAG_HIGHLIGHT_FEATURE_GROUP pHighLightFeatureGroupIn);  //高亮特征下标，和颜色
int vSDK::vSDK_Display_Highlight2FeaturesByObjectIdGroups(int nDependentLayerShowStatusIn, int NLayerCountIn, void* PHighLightFeatureGroupIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2FeaturesByObjectIdGroups)(int nDependentLayerShowStatusIn, int NLayerCountIn, void* PHighLightFeatureGroupIn);
    vSDK_Display_Highlight2FeaturesByObjectIdGroups vSDK_function= reinterpret_cast<vSDK_Display_Highlight2FeaturesByObjectIdGroups>(m_vSdkDllLib->resolve("vSDK_Display_Highlight2FeaturesByObjectIdGroups"));
    if(vSDK_function)
    {
        result = vSDK_function(nDependentLayerShowStatusIn, NLayerCountIn, PHighLightFeatureGroupIn);
    }
    return result;
}

//添加接口：设置回调：框选元件和特征数据
//VSDK_EXPORT int vSDK_Display_SetSelectedPartAndObjectIdCallBack(void *pFuncSelectedPartAndObjectIdCallBackIn);
//typedef void __cdecl (* FUNC_SelectedPartAndObjectIdCallBack)(int nPartCountIn, int *pPartCountIn, int nLayerCount, PTAG_SELECTED_LAYER_FEATURES pSelectedLayerFeatures);
int vSDK::vSDK_Display_SetSelectedPartAndObjectIdCallBack(void *pFuncSelectedPartAndObjectIdCallBackIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSelectedPartAndObjectIdCallBack)(void *pFuncSelectedPartAndObjectIdCallBackIn);
    vSDK_Display_SetSelectedPartAndObjectIdCallBack vSDK_function= reinterpret_cast<vSDK_Display_SetSelectedPartAndObjectIdCallBack>(m_vSdkDllLib->resolve("vSDK_Display_SetSelectedPartAndObjectIdCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(pFuncSelectedPartAndObjectIdCallBackIn);
    }
    return result;
}

//添加 刷新元件缓存数据绘制数据 2025051201
//VSDK_EXPORT int vSDK_Display_UpdataPartPaintedDatas();
//VSDK_EXPORT int vSDK_Display_UpdataPartDatas();
int vSDK::vSDK_Display_UpdataPartPaintedDatas()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UpdataPartPaintedDatas)();
    vSDK_Display_UpdataPartPaintedDatas vSDK_function= reinterpret_cast<vSDK_Display_UpdataPartPaintedDatas>(m_vSdkDllLib->resolve("vSDK_Display_UpdataPartPaintedDatas"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

int vSDK::vSDK_Display_UpdataPartDatas()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UpdataPartDatas)();
    vSDK_Display_UpdataPartDatas vSDK_function= reinterpret_cast<vSDK_Display_UpdataPartDatas>(m_vSdkDllLib->resolve("vSDK_Display_UpdataPartDatas"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

//绘制并截图 2025062501
int vSDK::vSDK_Display_InitAutoScreenshot()//截图初始化（截图中：中断正在截图任务）
{
    int result = 0;
    typedef int (*vSDK_Display_InitAutoScreenshot)();
    vSDK_Display_InitAutoScreenshot vSDK_function = reinterpret_cast<vSDK_Display_InitAutoScreenshot>(m_vSdkDllLib->resolve("vSDK_Display_InitAutoScreenshot"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}
int vSDK::vSDK_Display_AddAutoScreenshot(int iLayerIDCount, int *LayerIDs,                                       //层ID数组  生成图片顺序
                    bool bShowProfile,                                                                           //bShowProfile是否显示PF层
                    bool bShowSide,                                                                              //bShowSide正反面（反面倒序贴图）
                    bool bShowPart,                                                                              //bShowPart是否显示元件
                    bool bShowComp,                                                                              //bShowComp是否绘制实物（非PD）
                    void *pCallBackGetAllQImageObjectsIn,                                                        //pCallBackGetAllQImageObjectsIn=nullptr:根据路径产生图片；设置回调：图片截图完成后，调用回调获取QObject对象
                    int  nImageCountIn,                                                                          //绘制图片的数量
                    double *arydrectminxIn, double *arydrectminy, double *arydrectmaxx, double *arydrectmaxy,    //绘制范围大小（物理坐标范围）
                    double *arydposx1, double *arydposy1, double *arydposx2, double *arydposy2,                  //线（标注）
                    int *aryiPicSizeX, int *aryiPicSizeY, const char **_cSavePicPath)                           //图片大小 保存路径
{
    int result = 0;
    typedef int (*vSDK_Display_AddAutoScreenshot)(int iLayerIDCount, int *LayerIDs,
                                                  bool bShowProfile,
                                                  bool bShowSide,
                                                  bool bShowPart,
                                                  bool bShowComp,
                                                  void *pCallBackGetAllQImageObjectsIn,
                                                  int  nImageCountIn,
                                                  double *arydrectminxIn, double *arydrectminy, double *arydrectmaxx, double *arydrectmaxy,
                                                  double *arydposx1, double *arydposy1, double *arydposx2, double *arydposy2,
                                                  int *aryiPicSizeX, int *aryiPicSizeY, const char **_cSavePicPath);
    vSDK_Display_AddAutoScreenshot vSDK_function = reinterpret_cast<vSDK_Display_AddAutoScreenshot>(m_vSdkDllLib->resolve("vSDK_Display_AddAutoScreenshot"));
    if(vSDK_function)
    {
        result = vSDK_function(iLayerIDCount, LayerIDs, bShowProfile, bShowSide, bShowPart, bShowComp,
                        pCallBackGetAllQImageObjectsIn, nImageCountIn, arydrectminxIn, arydrectminy, arydrectmaxx, arydrectmaxy,
                        arydposx1, arydposy1, arydposx2, arydposy2, aryiPicSizeX, aryiPicSizeY, _cSavePicPath);
    }
    return result;
}
int vSDK::vSDK_Display_ExecuteAutoScreenshot()//开始截图任务
{
    int result = 0;
    typedef int (*vSDK_Display_ExecuteAutoScreenshot)();
    vSDK_Display_ExecuteAutoScreenshot vSDK_function = reinterpret_cast<vSDK_Display_ExecuteAutoScreenshot>(m_vSdkDllLib->resolve("vSDK_Display_ExecuteAutoScreenshot"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}
int vSDK::vSDK_Display_GetMulipleShapeButtonStatus(int &nMulipleShapeIn)//获取特征选择集 nMulipleShapeIn：0未启用  1启用
{
    int result = 0;
    typedef int (*vSDK_Display_GetMulipleShapeButtonStatus)(int &nMulipleShapeIn);
    vSDK_Display_GetMulipleShapeButtonStatus vSDK_function = reinterpret_cast<vSDK_Display_GetMulipleShapeButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_GetMulipleShapeButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(nMulipleShapeIn);
    }
    return result;
}

int vSDK::vSDK_Display_SetAutoScreenshotLayerInfos(int iLayerIDCount, int *LayerIDs,                         //层ID数组  生成图片顺序
                    bool bShowProfile,                                                                 //bShowProfile是否显示PF层
                    bool bShowSide,                                                                    //bShowSide正反面（反面倒序贴图）
                    bool bShowPart,                                                                    //bShowPart是否显示元件
                    bool bShowComp)                                                                   //bShowComp是否绘制实物（非PD）
{
    int result = 0;
    typedef int (*vSDK_Display_SetAutoScreenshotLayerInfos)(int iLayerIDCount, int *LayerIDs,
                    bool bShowProfile, bool bShowSide, bool bShowPart, bool bShowComp);
    vSDK_Display_SetAutoScreenshotLayerInfos vSDK_function = reinterpret_cast<vSDK_Display_SetAutoScreenshotLayerInfos>(m_vSdkDllLib->resolve("vSDK_Display_SetAutoScreenshotLayerInfos"));
    if(vSDK_function)
    {
        result = vSDK_function(iLayerIDCount, LayerIDs, bShowProfile, bShowSide, bShowPart, bShowComp);
    }
    return result;
}

int vSDK::vSDK_Display_SetAutoScreenshotImageInfos(double dblRectminx, double dblRrectminy, double dblRrectmaxx, double dblRrectmaxy,//绘制范围大小（物理坐标范围）
                    double dblRposx1, double dblRposy1, double dblRposx2, double dblRposy2,            //线（标注）
                    int iPicSizeX, int iPicSizeY, const char *_cSavePicPath)                          //图片大小 保存路径
{
    int result = 0;
    typedef int (*vSDK_Display_SetAutoScreenshotImageInfos)(double dblRectminx, double dblRrectminy, double dblRrectmaxx, double dblRrectmaxy,
                    double dblRposx1, double dblRposy1, double dblRposx2, double dblRposy2,
                    int iPicSizeX, int iPicSizeY, const char *_cSavePicPath);
    vSDK_Display_SetAutoScreenshotImageInfos vSDK_function = reinterpret_cast<vSDK_Display_SetAutoScreenshotImageInfos>(m_vSdkDllLib->resolve("vSDK_Display_SetAutoScreenshotImageInfos"));
    if(vSDK_function)
    {
        result = vSDK_function(dblRectminx, dblRrectminy, dblRrectmaxx, dblRrectmaxy,
                               dblRposx1, dblRposy1, dblRposx2, dblRposy2,
                               iPicSizeX, iPicSizeY, _cSavePicPath);
    }
    return result;
}

int vSDK::vSDK_Display_GetPartComButtonStatus(int &nPartComOut)//获取元件实物按钮状态
{
    int result = 0;
    typedef int (*vSDK_Display_GetPartComButtonStatus)(int &nPartComOut);
    vSDK_Display_GetPartComButtonStatus vSDK_function = reinterpret_cast<vSDK_Display_GetPartComButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_GetPartComButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(nPartComOut);
    }
    return result;
}
int vSDK::vSDK_Display_SetPartComButtonStatus(int nPartComIn)//设置元件实物按钮状态
{
    int result = 0;
    typedef int (*vSDK_Display_SetPartComButtonStatus)(int nPartComIn);
    vSDK_Display_SetPartComButtonStatus vSDK_function = reinterpret_cast<vSDK_Display_SetPartComButtonStatus>(m_vSdkDllLib->resolve("vSDK_Display_SetPartComButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(nPartComIn);
    }
    return result;
}