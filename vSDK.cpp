#include "vsdk.h"
#include <iostream>
#include <QCoreApplication>
#include <QFile>
#include <QString>
#include <QDir>
#include <QTextStream>
#include <QLibrary>
#include <string.h>

QLibrary* G_PcbBaseDllLib = nullptr;

vSDK::vSDK(){}

vSDK::~vSDK(){/*FreeLibrary(hInst);*/}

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
    G_PcbBaseDllLib = new QLibrary(dllPath);
#endif

#ifdef Q_OS_LINUX
    if (!ExePath) || !*ExePath))
    {
        dllPath = "./libvSdk.so";
    }
    else
    {
        dllPath = QString::fromStdString(std::string(ExePath)) + "/libvSdk.so";
    }
    G_PcbBaseDllLib = new QLibrary(dllPath);
#endif

#ifdef Q_OS_MAC
    if (!ExePath) || !*ExePath))
    {
        dllPath = "./libvSdk.dylib";
    }
    else
    {
        dllPath = QString::fromStdString(std::string(ExePath)) + "/libvSdk.dylib";
    }
    G_PcbBaseDllLib = new QLibrary(dllPath);
#endif

    if (G_PcbBaseDllLib->load())
    {
    typedef int (/*_stdcall*/ *vSDK_Init)(const char* ExePath);
    vSDK_Init vSDK_function=(vSDK_Init)G_PcbBaseDllLib->resolve("vSDK_Init");
    if(vSDK_function)
    {
        result = vSDK_function(ExePath);
    }
    }
    return result;
}

// VSDK_EXPORT const char* vSDK_AES128Encryption(const char* val);
const char* vSDK::vSDK_AES128Encryption(const char* Val)
{
    const char* result = nullptr;
    typedef const char* (/*_stdcall*/ *vSDK_AES128Encryption)(const char* Val);
    vSDK_AES128Encryption vSDK_function= reinterpret_cast<vSDK_AES128Encryption>(G_PcbBaseDllLib->resolve("vSDK_AES128Encryption"));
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
    vSDK_AES128Decryption vSDK_function= reinterpret_cast<vSDK_AES128Decryption>(G_PcbBaseDllLib->resolve("vSDK_AES128Decryption"));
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
    vSDK_AES128Encryption3 vSDK_function= reinterpret_cast<vSDK_AES128Encryption3>(G_PcbBaseDllLib->resolve("vSDK_AES128Encryption3"));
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
    vSDK_AES128Decryption3 vSDK_function= reinterpret_cast<vSDK_AES128Decryption3>(G_PcbBaseDllLib->resolve("vSDK_AES128Decryption3"));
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
    vSDK_EncDecFunction_Base64Encode vSDK_function= reinterpret_cast<vSDK_EncDecFunction_Base64Encode>(G_PcbBaseDllLib->resolve("vSDK_EncDecFunction_Base64Encode"));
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
    vSDKEncDecFunction_Base64Decode vSDK_function= reinterpret_cast<vSDKEncDecFunction_Base64Decode>(G_PcbBaseDllLib->resolve("vSDKEncDecFunction_Base64Decode"));
    if(vSDK_function)
    {
        result = vSDK_function(Inputs);
    }
    return result;
}
 //非望友产品，其他应用程序使用时，需先调用vSDK_Init
 //const char* _exe_path,应用程序目录全路径
// VSDK_EXPORT int vSDK_Init(const char* _exe_path);
int vSDK::vSDK_Init_removed(const char* Exepath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Init_removed)(const char* Exepath);
    vSDK_Init_removed vSDK_function= reinterpret_cast<vSDK_Init_removed>(G_PcbBaseDllLib->resolve("vSDK_Init_removed"));
    if(vSDK_function)
    {
        result = vSDK_function(Exepath);
    }
    return result;
}

 //非望友产品，其他应用程序使用时，打开工程调用vSDK_OpenJob，
 //const char* _JobPath,望友工程全路径（含.job）；返回值Job &_Job
// VSDK_EXPORT int vSDK_OpenJob(const char* _JobPath, Job &_Job);
int vSDK::vSDK_OpenJob(const char* JobPath, void*& Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_OpenJob)(const char* JobPath, void*& Job);
    vSDK_OpenJob vSDK_function= reinterpret_cast<vSDK_OpenJob>(G_PcbBaseDllLib->resolve("vSDK_OpenJob"));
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
    vSDK_SaveJob vSDK_function= reinterpret_cast<vSDK_SaveJob>(G_PcbBaseDllLib->resolve("vSDK_SaveJob"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

 //关闭工程,const bool _bSave(true:保存，false:不保存）
// VSDK_EXPORT int vSDK_CloseJob(const bool _bSave);
int vSDK::vSDK_CloseJob(bool BSave)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CloseJob)(bool BSave);
    vSDK_CloseJob vSDK_function= reinterpret_cast<vSDK_CloseJob>(G_PcbBaseDllLib->resolve("vSDK_CloseJob"));
    if(vSDK_function)
    {
        result = vSDK_function(BSave);
    }
    return result;
}

// VSDK_EXPORT int vSDK_AddJob(Job &_Job);
int vSDK::vSDK_AddJob(void*& Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AddJob)(void*& Job);
    vSDK_AddJob vSDK_function= reinterpret_cast<vSDK_AddJob>(G_PcbBaseDllLib->resolve("vSDK_AddJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

 //Auto读入Gerber数据时，使用
// VSDK_EXPORT int vSDK_Get_CurrentJob(Job &_Job);
int vSDK::vSDK_Get_CurrentJob(void*& Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Get_CurrentJob)(void*& Job);
    vSDK_Get_CurrentJob vSDK_function= reinterpret_cast<vSDK_Get_CurrentJob>(G_PcbBaseDllLib->resolve("vSDK_Get_CurrentJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_AutoImportCAD(Job &_Job, const char* _cCADFileName, const char* _cSaveJobPath);
int vSDK::vSDK_AutoImportCAD(void*& Job, const char* CCADFileName, const char* CSaveJobPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoImportCAD)(void*& Job, const char* CCADFileName, const char* CSaveJobPath);
    vSDK_AutoImportCAD vSDK_function= reinterpret_cast<vSDK_AutoImportCAD>(G_PcbBaseDllLib->resolve("vSDK_AutoImportCAD"));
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
int vSDK::vSDK_AutoImportGerberOrDrill(void* Pcb, const char* CExeFilePath, const char* CGerberFileName, int IGerberOrDrill, int DrilliUnit, int DrilliZerosMode, int DrilliZerosFrontX, int DrilliZerosBehindX, int DrilliZerosFrontY, int DrilliZerosBehindY, int& ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_AutoImportGerberOrDrill)(void* Pcb, const char* CExeFilePath, const char* CGerberFileName, int IGerberOrDrill, int DrilliUnit, int DrilliZerosMode, int DrilliZerosFrontX, int DrilliZerosBehindX, int DrilliZerosFrontY, int DrilliZerosBehindY, int& ILayerID);
    vSDK_AutoImportGerberOrDrill vSDK_function= reinterpret_cast<vSDK_AutoImportGerberOrDrill>(G_PcbBaseDllLib->resolve("vSDK_AutoImportGerberOrDrill"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CExeFilePath, CGerberFileName, IGerberOrDrill, DrilliUnit, DrilliZerosMode, DrilliZerosFrontX, DrilliZerosBehindX, DrilliZerosFrontY, DrilliZerosBehindY, ILayerID);
    }
    return result;
}

 //const double _Unit:变mm单位的值，const int _iMode (1:合并为一层)
// VSDK_EXPORT int vSDK_ImportDxfFile(Pcb _Pcb, const char* _cExeFilePath, const char* _cDXFFileName, const double _Unit, const int _iMode);
int vSDK::vSDK_ImportDxfFile(void* Pcb, const char* CExeFilePath, const char* CDXFFileName, double Unit, int IMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ImportDxfFile)(void* Pcb, const char* CExeFilePath, const char* CDXFFileName, double Unit, int IMode);
    vSDK_ImportDxfFile vSDK_function= reinterpret_cast<vSDK_ImportDxfFile>(G_PcbBaseDllLib->resolve("vSDK_ImportDxfFile"));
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
    vSDK_AutoFinishJob vSDK_function= reinterpret_cast<vSDK_AutoFinishJob>(G_PcbBaseDllLib->resolve("vSDK_AutoFinishJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, CjobPath, Cjobname, CSaveJobPath);
    }
    return result;
}

 //--------
 //根据PcbName获取Pcb
// VSDK_EXPORT int vSDK_GetPcbByName(const char* _PcbName, Pcb &_Pcb);
int vSDK::vSDK_GetPcbByName(const char* PcbName, void*& Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPcbByName)(const char* PcbName, void*& Pcb);
    vSDK_GetPcbByName vSDK_function= reinterpret_cast<vSDK_GetPcbByName>(G_PcbBaseDllLib->resolve("vSDK_GetPcbByName"));
    if(vSDK_function)
    {
        result = vSDK_function(PcbName, Pcb);
    }
    return result;
}

 //在Job中增加Pcb
// VSDK_EXPORT int vSDK_Job_AddPcb(Job _Job, const char* pcbName, Pcb &_Pcb);
int vSDK::vSDK_Job_AddPcb(void* Job, const char* PcbName, void*& Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_AddPcb)(void* Job, const char* PcbName, void*& Pcb);
    vSDK_Job_AddPcb vSDK_function= reinterpret_cast<vSDK_Job_AddPcb>(G_PcbBaseDllLib->resolve("vSDK_Job_AddPcb"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbName, Pcb);
    }
    return result;
}

 //获取Job中Pcb数量
// VSDK_EXPORT int vSDK_Job_GetPcbListCount(Job _Job, int &_PcbCount);
int vSDK::vSDK_Job_GetPcbListCount(void* Job, int& PcbCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetPcbListCount)(void* Job, int& PcbCount);
    vSDK_Job_GetPcbListCount vSDK_function= reinterpret_cast<vSDK_Job_GetPcbListCount>(G_PcbBaseDllLib->resolve("vSDK_Job_GetPcbListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, PcbCount);
    }
    return result;
}

 //切换Pcb时使用
// VSDK_EXPORT int vSDK_SwitchPcbStart();
int vSDK::vSDK_SwitchPcbStart()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SwitchPcbStart)();
    vSDK_SwitchPcbStart vSDK_function= reinterpret_cast<vSDK_SwitchPcbStart>(G_PcbBaseDllLib->resolve("vSDK_SwitchPcbStart"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

// VSDK_EXPORT int vSDK_SwitchPcbEnd();
int vSDK::vSDK_SwitchPcbEnd()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SwitchPcbEnd)();
    vSDK_SwitchPcbEnd vSDK_function= reinterpret_cast<vSDK_SwitchPcbEnd>(G_PcbBaseDllLib->resolve("vSDK_SwitchPcbEnd"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

 //根据序号（0~n），切换Job中序号对应的Pcb，然后调用vSDK_Job_GetCurrentPcb，获取当前的Pcb
// VSDK_EXPORT int vSDK_SwitchCurrentPcbByIndex(const int _Index);
int vSDK::vSDK_SwitchCurrentPcbByIndex(int Index)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SwitchCurrentPcbByIndex)(int Index);
    vSDK_SwitchCurrentPcbByIndex vSDK_function= reinterpret_cast<vSDK_SwitchCurrentPcbByIndex>(G_PcbBaseDllLib->resolve("vSDK_SwitchCurrentPcbByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Index);
    }
    return result;
}

 //获取当前工程路径，工程保存完才能使用
// VSDK_EXPORT int vSDK_Job_GetCurrentPcbPath(Job _Job, char* &_cPcbPath);
int vSDK::vSDK_Job_GetCurrentPcbPath(void* Job, char*& CPcbPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetCurrentPcbPath)(void* Job, char*& CPcbPath);
    vSDK_Job_GetCurrentPcbPath vSDK_function= reinterpret_cast<vSDK_Job_GetCurrentPcbPath>(G_PcbBaseDllLib->resolve("vSDK_Job_GetCurrentPcbPath"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, CPcbPath);
    }
    return result;
}

 //获取Job中BOM数量
// VSDK_EXPORT int vSDK_Job_GetBOMCount(Job _Job, int &_BOMCount);
int vSDK::vSDK_Job_GetBOMCount(void* Job, int& BOMCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetBOMCount)(void* Job, int& BOMCount);
    vSDK_Job_GetBOMCount vSDK_function= reinterpret_cast<vSDK_Job_GetBOMCount>(G_PcbBaseDllLib->resolve("vSDK_Job_GetBOMCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOMCount);
    }
    return result;
}

 //根据序号（0~n），获取Job中序号对应的BOM
// VSDK_EXPORT int vSDK_Job_GetBOMByIndex(Job _Job, int _BOMIndex, BOM &_BOM);
int vSDK::vSDK_Job_GetBOMByIndex(void* Job, int BOMIndex, void*& BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetBOMByIndex)(void* Job, int BOMIndex, void*& BOM);
    vSDK_Job_GetBOMByIndex vSDK_function= reinterpret_cast<vSDK_Job_GetBOMByIndex>(G_PcbBaseDllLib->resolve("vSDK_Job_GetBOMByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOMIndex, BOM);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Job_DeleteBOM(Job _Job, BOM &_BOM);
int vSDK::vSDK_Job_DeleteBOM(void* Job, void*& BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_DeleteBOM)(void* Job, void*& BOM);
    vSDK_Job_DeleteBOM vSDK_function= reinterpret_cast<vSDK_Job_DeleteBOM>(G_PcbBaseDllLib->resolve("vSDK_Job_DeleteBOM"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, BOM);
    }
    return result;
}

//-------------------------------------------------------------
 //vSDK_GetCurrentJob是我们exe打开时使用，Python等不可用
// VSDK_EXPORT int vSDK_GetCurrentJob(Job &_Job);
int vSDK::vSDK_GetCurrentJob(void*& Job)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetCurrentJob)(void*& Job);
    vSDK_GetCurrentJob vSDK_function= reinterpret_cast<vSDK_GetCurrentJob>(G_PcbBaseDllLib->resolve("vSDK_GetCurrentJob"));
    if(vSDK_function)
    {
        result = vSDK_function(Job);
    }
    return result;
}

 //获取当前的Pcb
// VSDK_EXPORT int vSDK_Job_GetCurrentPcb(Job _Job, Pcb &_Pcb);
int vSDK::vSDK_Job_GetCurrentPcb(void* Job, void*& Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Job_GetCurrentPcb)(void* Job, void*& Pcb);
    vSDK_Job_GetCurrentPcb vSDK_function= reinterpret_cast<vSDK_Job_GetCurrentPcb>(G_PcbBaseDllLib->resolve("vSDK_Job_GetCurrentPcb"));
    if(vSDK_function)
    {
        result = vSDK_function(Job, Pcb);
    }
    return result;
}

 //获取PcbName
// VSDK_EXPORT int vSDK_Pcb_GetPcbName(Pcb _Pcb, char* &PcbName);
int vSDK::vSDK_Pcb_GetPcbName(void* Pcb, char*& PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbName)(void* Pcb, char*& PcbName);
    vSDK_Pcb_GetPcbName vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbName>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPcbName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PcbName);
    }
    return result;
}

//Pcb相关
// VSDK_EXPORT int vSDK_Pcb_GetBoard(Pcb _Pcb, Board &_Board);
int vSDK::vSDK_Pcb_GetBoard(void* Pcb, void*& Board)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBoard)(void* Pcb, void*& Board);
    vSDK_Pcb_GetBoard vSDK_function= reinterpret_cast<vSDK_Pcb_GetBoard>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetBoard"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Board);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetBOM(Pcb _Pcb, BOM &_BOM);
int vSDK::vSDK_Pcb_GetBOM(void* Pcb, void*& BOM)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBOM)(void* Pcb, void*& BOM);
    vSDK_Pcb_GetBOM vSDK_function= reinterpret_cast<vSDK_Pcb_GetBOM>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetBOM"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BOM);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetBomCheckStatus(Pcb _Pcb, bool &_bCheck);
int vSDK::vSDK_Pcb_GetBomCheckStatus(void* Pcb, bool& BCheck)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetBomCheckStatus)(void* Pcb, bool& BCheck);
    vSDK_Pcb_GetBomCheckStatus vSDK_function= reinterpret_cast<vSDK_Pcb_GetBomCheckStatus>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetBomCheckStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BCheck);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetBomCheckStatus(Pcb _Pcb, const bool _bCheck);
int vSDK::vSDK_Pcb_SetBomCheckStatus(void* Pcb, bool BCheck)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetBomCheckStatus)(void* Pcb, bool BCheck);
    vSDK_Pcb_SetBomCheckStatus vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomCheckStatus>(G_PcbBaseDllLib->resolve("vSDK_Pcb_SetBomCheckStatus"));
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
    vSDK_Pcb_SetBomByName vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomByName>(G_PcbBaseDllLib->resolve("vSDK_Pcb_SetBomByName"));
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
    vSDK_Pcb_SetBomByBom vSDK_function= reinterpret_cast<vSDK_Pcb_SetBomByBom>(G_PcbBaseDllLib->resolve("vSDK_Pcb_SetBomByBom"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BOM);
    }
    return result;
}

 //PCB添加拼板
// VSDK_EXPORT int vSDK_Pcb_AddPanel(Pcb _Pcb, Panel &_Panel);
int vSDK::vSDK_Pcb_AddPanel(void* Pcb, void*& Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_AddPanel)(void* Pcb, void*& Panel);
    vSDK_Pcb_AddPanel vSDK_function= reinterpret_cast<vSDK_Pcb_AddPanel>(G_PcbBaseDllLib->resolve("vSDK_Pcb_AddPanel"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Panel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_AddPcbPanel(const char* pcbName, Pcb &_Pcb, Panel &_Panel);
int vSDK::vSDK_Pcb_AddPcbPanel(const char* PcbName, void*& Pcb, void*& Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_AddPcbPanel)(const char* PcbName, void*& Pcb, void*& Panel);
    vSDK_Pcb_AddPcbPanel vSDK_function= reinterpret_cast<vSDK_Pcb_AddPcbPanel>(G_PcbBaseDllLib->resolve("vSDK_Pcb_AddPcbPanel"));
    if(vSDK_function)
    {
        result = vSDK_function(PcbName, Pcb, Panel);
    }
    return result;
}

 //获取PCB拼板数量
// VSDK_EXPORT int vSDK_Pcb_GetPanelListCount(Pcb _Pcb, int &_PanelCount);
int vSDK::vSDK_Pcb_GetPanelListCount(void* Pcb, int& PanelCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPanelListCount)(void* Pcb, int& PanelCount);
    vSDK_Pcb_GetPanelListCount vSDK_function= reinterpret_cast<vSDK_Pcb_GetPanelListCount>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPanelListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PanelCount);
    }
    return result;
}

 //根据序号（0~n），获取PCB中序号对应的Panel
// VSDK_EXPORT int vSDK_Pcb_GetPanelByIndex(Pcb _Pcb, int _PanelIndex, Panel &_Panel);
int vSDK::vSDK_Pcb_GetPanelByIndex(void* Pcb, int PanelIndex, void*& Panel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPanelByIndex)(void* Pcb, int PanelIndex, void*& Panel);
    vSDK_Pcb_GetPanelByIndex vSDK_function= reinterpret_cast<vSDK_Pcb_GetPanelByIndex>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPanelByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PanelIndex, Panel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetPcbThickness(Pcb _Pcb, const double _dThickness);
int vSDK::vSDK_Pcb_SetPcbThickness(void* Pcb, double DThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetPcbThickness)(void* Pcb, double DThickness);
    vSDK_Pcb_SetPcbThickness vSDK_function= reinterpret_cast<vSDK_Pcb_SetPcbThickness>(G_PcbBaseDllLib->resolve("vSDK_Pcb_SetPcbThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, DThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPcbThickness(Pcb _Pcb, double &_dThickness);
int vSDK::vSDK_Pcb_GetPcbThickness(void* Pcb, double& DThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbThickness)(void* Pcb, double& DThickness);
    vSDK_Pcb_GetPcbThickness vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbThickness>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPcbThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, DThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_SetPcbSize(Pcb _Pcb, const double _MinX, const double _MinY, const double _MaxX, const double _MaxY);
int vSDK::vSDK_Pcb_SetPcbSize(void* Pcb, double MinX, double MinY, double MaxX, double MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_SetPcbSize)(void* Pcb, double MinX, double MinY, double MaxX, double MaxY);
    vSDK_Pcb_SetPcbSize vSDK_function= reinterpret_cast<vSDK_Pcb_SetPcbSize>(G_PcbBaseDllLib->resolve("vSDK_Pcb_SetPcbSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPcbSize(Pcb _Pcb, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_Pcb_GetPcbSize(void* Pcb, double& MinX, double& MinY, double& MaxX, double& MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPcbSize)(void* Pcb, double& MinX, double& MinY, double& MaxX, double& MaxY);
    vSDK_Pcb_GetPcbSize vSDK_function= reinterpret_cast<vSDK_Pcb_GetPcbSize>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPcbSize"));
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
    vSDK_Pcb_AddProperty vSDK_function= reinterpret_cast<vSDK_Pcb_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Pcb_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPropertyCount(Pcb _Pcb, int &_PropertyCount);
int vSDK::vSDK_Pcb_GetPropertyCount(void* Pcb, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPropertyCount)(void* Pcb, int& PropertyCount);
    vSDK_Pcb_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Pcb_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pcb_GetPropertyByIndex(Pcb _Pcb, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Pcb_GetPropertyByIndex(void* Pcb, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetPropertyByIndex)(void* Pcb, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Pcb_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Pcb_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, Index, Ckey, Cvalue);
    }
    return result;
}

 //获取显示的层的层ID
// VSDK_EXPORT int vSDK_Pcb_GetLayerIDsIsShow(Pcb _Pcb, int** layerID, int* count);
int vSDK::vSDK_Pcb_GetLayerIDsIsShow(void* Pcb, void* LayerID, void* Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pcb_GetLayerIDsIsShow)(void* Pcb, void* LayerID, void* Count);
    vSDK_Pcb_GetLayerIDsIsShow vSDK_function= reinterpret_cast<vSDK_Pcb_GetLayerIDsIsShow>(G_PcbBaseDllLib->resolve("vSDK_Pcb_GetLayerIDsIsShow"));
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
    vSDK_Board_AddProperty vSDK_function= reinterpret_cast<vSDK_Board_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Board_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Ckey, Cvalue);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Board_FindPropertyVal(Board _Board, const char* ckey, char* &cvalue);
// VSDK_EXPORT int vSDK_Board_GetPropertyCount(Board _Board, int &_PropertyCount);
int vSDK::vSDK_Board_GetPropertyCount(void* Board, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPropertyCount)(void* Board, int& PropertyCount);
    vSDK_Board_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Board_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPropertyByIndex(Board _Board, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Board_GetPropertyByIndex(void* Board, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPropertyByIndex)(void* Board, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Board_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, Ckey, Cvalue);
    }
    return result;
}

 //Layer相关
 //Board中添加层, const char* _LayerName:层名称；返回Layer &_Layer
// VSDK_EXPORT int vSDK_Board_AddLayer(Board _Board, const char* _LayerName, Layer &_Layer);
int vSDK::vSDK_Board_AddLayer(void* Board, const char* LayerName, void*& Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddLayer)(void* Board, const char* LayerName, void*& Layer);
    vSDK_Board_AddLayer vSDK_function= reinterpret_cast<vSDK_Board_AddLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_AddLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Layer);
    }
    return result;
}

 //获取Board中层Layer数量
// VSDK_EXPORT int vSDK_Board_GetLayerListCount(Board _Board, int &_LayerCount);
int vSDK::vSDK_Board_GetLayerListCount(void* Board, int& LayerCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerListCount)(void* Board, int& LayerCount);
    vSDK_Board_GetLayerListCount vSDK_function= reinterpret_cast<vSDK_Board_GetLayerListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetLayerListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByIndex(Board _Board, int _LayerIndex, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByIndex(void* Board, int LayerIndex, void*& Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByIndex)(void* Board, int LayerIndex, void*& Layer);
    vSDK_Board_GetLayerByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetLayerByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerIndex, Layer);
    }
    return result;
}

 //根据层ID获取层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByID(Board _Board, int _LayerID, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByID(void* Board, int LayerID, void*& Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByID)(void* Board, int LayerID, void*& Layer);
    vSDK_Board_GetLayerByID vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetLayerByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Layer);
    }
    return result;
}

 //根据层名称获取层Layer
// VSDK_EXPORT int vSDK_Board_GetLayerByName(Board _Board, const char* _LayerName, Layer &_Layer);
int vSDK::vSDK_Board_GetLayerByName(void* Board, const char* LayerName, void*& Layer)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetLayerByName)(void* Board, const char* LayerName, void*& Layer);
    vSDK_Board_GetLayerByName vSDK_function= reinterpret_cast<vSDK_Board_GetLayerByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetLayerByName"));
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
    vSDK_Board_UpdateLayerList vSDK_function= reinterpret_cast<vSDK_Board_UpdateLayerList>(G_PcbBaseDllLib->resolve("vSDK_Board_UpdateLayerList"));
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
    vSDK_Board_RefreshLayerList vSDK_function= reinterpret_cast<vSDK_Board_RefreshLayerList>(G_PcbBaseDllLib->resolve("vSDK_Board_RefreshLayerList"));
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
    vSDK_Board_DeleteLayer vSDK_function= reinterpret_cast<vSDK_Board_DeleteLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_DeleteLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName);
    }
    return result;
}

 //根据层ID加载层数据
// VSDK_EXPORT int vSDK_Board_ReLoadLayer(Board _Board, const int _LayerID, int mode);
int vSDK::vSDK_Board_ReLoadLayer(void* Board, int LayerID, int Mode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_ReLoadLayer)(void* Board, int LayerID, int Mode);
    vSDK_Board_ReLoadLayer vSDK_function= reinterpret_cast<vSDK_Board_ReLoadLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_ReLoadLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Mode);
    }
    return result;
}

 //根据层ID清空层
// VSDK_EXPORT int vSDK_Board_ClearLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_ClearLayer(void* Board, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_ClearLayer)(void* Board, int LayerID);
    vSDK_Board_ClearLayer vSDK_function= reinterpret_cast<vSDK_Board_ClearLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_ClearLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //根据层ID保存层
// VSDK_EXPORT int vSDK_Board_SaveLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_SaveLayer(void* Board, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_SaveLayer)(void* Board, int LayerID);
    vSDK_Board_SaveLayer vSDK_function= reinterpret_cast<vSDK_Board_SaveLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_SaveLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //根据层ID释放层
// VSDK_EXPORT int vSDK_Board_FreeMemoryLayer(Board _Board, const int _LayerID, int mode);
int vSDK::vSDK_Board_FreeMemoryLayer(void* Board, int LayerID, int Mode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_FreeMemoryLayer)(void* Board, int LayerID, int Mode);
    vSDK_Board_FreeMemoryLayer vSDK_function= reinterpret_cast<vSDK_Board_FreeMemoryLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_FreeMemoryLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Mode);
    }
    return result;
}

 //真实保存，不可回退保存
// VSDK_EXPORT int vSDK_Board_UnrecoverableSaveLayer(Board _Board, const int _LayerID);
int vSDK::vSDK_Board_UnrecoverableSaveLayer(void* Board, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_UnrecoverableSaveLayer)(void* Board, int LayerID);
    vSDK_Board_UnrecoverableSaveLayer vSDK_function= reinterpret_cast<vSDK_Board_UnrecoverableSaveLayer>(G_PcbBaseDllLib->resolve("vSDK_Board_UnrecoverableSaveLayer"));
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
    vSDK_Board_UpdateLayerConfigFile vSDK_function= reinterpret_cast<vSDK_Board_UpdateLayerConfigFile>(G_PcbBaseDllLib->resolve("vSDK_Board_UpdateLayerConfigFile"));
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
    vSDK_Layer_ExportGerber vSDK_function= reinterpret_cast<vSDK_Layer_ExportGerber>(G_PcbBaseDllLib->resolve("vSDK_Layer_ExportGerber"));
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
    vSDK_Layer_ExportGerber_Expansion vSDK_function= reinterpret_cast<vSDK_Layer_ExportGerber_Expansion>(G_PcbBaseDllLib->resolve("vSDK_Layer_ExportGerber_Expansion"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerID, CExportGerberFileName, Mode, Px, Py);
    }
    return result;
}

 //不需要外部传入层名时,参数layerNames可赋值为nullptr,如果需要传入层名,字符串数组layerNames的个数须和ID数组个数一致
// VSDK_EXPORT int vSDK_MultiLayer_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, double px, double py);
int vSDK::vSDK_MultiLayer_ExportGerber(void* Pcb, void* LayerIDs, int ILayerIDcount, void* LayerNames, const char* CExportGerberFileName, int Mode, double Px, double Py)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MultiLayer_ExportGerber)(void* Pcb, void* LayerIDs, int ILayerIDcount, void* LayerNames, const char* CExportGerberFileName, int Mode, double Px, double Py);
    vSDK_MultiLayer_ExportGerber vSDK_function= reinterpret_cast<vSDK_MultiLayer_ExportGerber>(G_PcbBaseDllLib->resolve("vSDK_MultiLayer_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, LayerIDs, ILayerIDcount, LayerNames, CExportGerberFileName, Mode, Px, Py);
    }
    return result;
}

 //pxy(in):数量是iLayerID_count的两倍，对应每个层一对x,y坐标;
// VSDK_EXPORT int vSDK_MultiLayers_Expansion_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, const double* pxy);
int vSDK::vSDK_MultiLayers_Expansion_ExportGerber(void* Pcb, void* LayerIDs, int ILayerIDcount, void* LayerNames, const char* CExportGerberFileName, int Mode, void* Pxy)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MultiLayers_Expansion_ExportGerber)(void* Pcb, void* LayerIDs, int ILayerIDcount, void* LayerNames, const char* CExportGerberFileName, int Mode, void* Pxy);
    vSDK_MultiLayers_Expansion_ExportGerber vSDK_function= reinterpret_cast<vSDK_MultiLayers_Expansion_ExportGerber>(G_PcbBaseDllLib->resolve("vSDK_MultiLayers_Expansion_ExportGerber"));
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
int vSDK::vSDK_Board_GetDcodeTableCount(void* Board, int& DcodeTableCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetDcodeTableCount)(void* Board, int& DcodeTableCount);
    vSDK_Board_GetDcodeTableCount vSDK_function= reinterpret_cast<vSDK_Board_GetDcodeTableCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetDcodeTableCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, DcodeTableCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的层DcodeTable
// VSDK_EXPORT int vSDK_Board_GetDCodeTableByIndex(Board _Board, const int _DCodeTableIndex, DcodeTable &_DcodeTable);
int vSDK::vSDK_Board_GetDCodeTableByIndex(void* Board, int DCodeTableIndex, void*& DcodeTable)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetDCodeTableByIndex)(void* Board, int DCodeTableIndex, void*& DcodeTable);
    vSDK_Board_GetDCodeTableByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetDCodeTableByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetDCodeTableByIndex"));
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
int vSDK::vSDK_Board_AddNet(void* Board, int NetID, const char* NetName, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddNet)(void* Board, int NetID, const char* NetName, void*& Net);
    vSDK_Board_AddNet vSDK_function= reinterpret_cast<vSDK_Board_AddNet>(G_PcbBaseDllLib->resolve("vSDK_Board_AddNet"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, NetName, Net);
    }
    return result;
}

 //获取Board中层Net数量
// VSDK_EXPORT int vSDK_Board_GetNetListCount(Board _Board, int &_NetCount);
int vSDK::vSDK_Board_GetNetListCount(void* Board, int& NetCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetListCount)(void* Board, int& NetCount);
    vSDK_Board_GetNetListCount vSDK_function= reinterpret_cast<vSDK_Board_GetNetListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetNetListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByIndex(Board _Board, int _NetIndex, Net &_Net);
int vSDK::vSDK_Board_GetNetByIndex(void* Board, int NetIndex, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByIndex)(void* Board, int NetIndex, void*& Net);
    vSDK_Board_GetNetByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetNetByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetNetByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetIndex, Net);
    }
    return result;
}

 //根据网络ID获取网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByID(Board _Board, int _NetID, Net &_Net);
int vSDK::vSDK_Board_GetNetByID(void* Board, int NetID, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByID)(void* Board, int NetID, void*& Net);
    vSDK_Board_GetNetByID vSDK_function= reinterpret_cast<vSDK_Board_GetNetByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetNetByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, Net);
    }
    return result;
}

 //根据网络名称获取网络Net
// VSDK_EXPORT int vSDK_Board_GetNetByName(Board _Board, const char* _NetName, Net &_Net);
int vSDK::vSDK_Board_GetNetByName(void* Board, const char* NetName, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetNetByName)(void* Board, const char* NetName, void*& Net);
    vSDK_Board_GetNetByName vSDK_function= reinterpret_cast<vSDK_Board_GetNetByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetNetByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetName, Net);
    }
    return result;
}

 //根据网络ID检查网络是否存在并获取网络Net
// VSDK_EXPORT int vSDK_Board_NetExistByNetId(Board _Board, int _NetID, bool &IfExist, Net &_Net);
int vSDK::vSDK_Board_NetExistByNetId(void* Board, int NetID, bool& IfExist, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetExistByNetId)(void* Board, int NetID, bool& IfExist, void*& Net);
    vSDK_Board_NetExistByNetId vSDK_function= reinterpret_cast<vSDK_Board_NetExistByNetId>(G_PcbBaseDllLib->resolve("vSDK_Board_NetExistByNetId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, IfExist, Net);
    }
    return result;
}

 //根据网络名称检查网络是否存在并获取网络Net
// VSDK_EXPORT int vSDK_Board_NetExistByNetName(Board _Board, const char* _NetName, bool &IfExist, Net &_Net);
int vSDK::vSDK_Board_NetExistByNetName(void* Board, const char* NetName, bool& IfExist, void*& Net)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetExistByNetName)(void* Board, const char* NetName, bool& IfExist, void*& Net);
    vSDK_Board_NetExistByNetName vSDK_function= reinterpret_cast<vSDK_Board_NetExistByNetName>(G_PcbBaseDllLib->resolve("vSDK_Board_NetExistByNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetName, IfExist, Net);
    }
    return result;
}

 //根据元件ID和引脚ID获取网络ID
// VSDK_EXPORT int vSDK_Board_NetIDByPartPinID(Board _Board, const int _iPartID, const int _iPinID, int &_NetID);
int vSDK::vSDK_Board_NetIDByPartPinID(void* Board, int IPartID, int IPinID, int& NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_NetIDByPartPinID)(void* Board, int IPartID, int IPinID, int& NetID);
    vSDK_Board_NetIDByPartPinID vSDK_function= reinterpret_cast<vSDK_Board_NetIDByPartPinID>(G_PcbBaseDllLib->resolve("vSDK_Board_NetIDByPartPinID"));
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
int vSDK::vSDK_Board_AddSymbol(void* Board, void*& Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddSymbol)(void* Board, void*& Symbol);
    vSDK_Board_AddSymbol vSDK_function= reinterpret_cast<vSDK_Board_AddSymbol>(G_PcbBaseDllLib->resolve("vSDK_Board_AddSymbol"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Symbol);
    }
    return result;
}

 //获取Board中Symbol数量
// VSDK_EXPORT int vSDK_Board_GetSymbolListCount(Board _Board, int &_SymbolCount);
int vSDK::vSDK_Board_GetSymbolListCount(void* Board, int& SymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolListCount)(void* Board, int& SymbolCount);
    vSDK_Board_GetSymbolListCount vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetSymbolListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByIndex(Board _Board, const int _SymbolIndex, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByIndex(void* Board, int SymbolIndex, void*& Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByIndex)(void* Board, int SymbolIndex, void*& Symbol);
    vSDK_Board_GetSymbolByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetSymbolByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolIndex, Symbol);
    }
    return result;
}

 //根据SymbolID获取Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByID(Board _Board, const int _SymbolID, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByID(void* Board, int SymbolID, void*& Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByID)(void* Board, int SymbolID, void*& Symbol);
    vSDK_Board_GetSymbolByID vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetSymbolByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolID, Symbol);
    }
    return result;
}

 //根据Symbol名称获取Symbol
// VSDK_EXPORT int vSDK_Board_GetSymbolByName(Board _Board, const char* _SymbolName, Symbol &_Symbol);
int vSDK::vSDK_Board_GetSymbolByName(void* Board, const char* SymbolName, void*& Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetSymbolByName)(void* Board, const char* SymbolName, void*& Symbol);
    vSDK_Board_GetSymbolByName vSDK_function= reinterpret_cast<vSDK_Board_GetSymbolByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetSymbolByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SymbolName, Symbol);
    }
    return result;
}

//-------------------------------------------------------------
//PadGroup相关
 //Board中添加PadGroup
// VSDK_EXPORT int vSDK_Board_AddPadGroup(Board _Board, PadGroup &_PadGroup);
int vSDK::vSDK_Board_AddPadGroup(void* Board, void*& PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPadGroup)(void* Board, void*& PadGroup);
    vSDK_Board_AddPadGroup vSDK_function= reinterpret_cast<vSDK_Board_AddPadGroup>(G_PcbBaseDllLib->resolve("vSDK_Board_AddPadGroup"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroup);
    }
    return result;
}

 //获取Board中PadGroup数量
// VSDK_EXPORT int vSDK_Board_GetPadGroupListCount(Board _Board, int &_PadGroupCount);
int vSDK::vSDK_Board_GetPadGroupListCount(void* Board, int& PadGroupCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupListCount)(void* Board, int& PadGroupCount);
    vSDK_Board_GetPadGroupListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPadGroupListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的PadGroup
// VSDK_EXPORT int vSDK_Board_GetPadGroupByIndex(Board _Board, int _PadGroupIndex, PadGroup &_PadGroup);
int vSDK::vSDK_Board_GetPadGroupByIndex(void* Board, int PadGroupIndex, void*& PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupByIndex)(void* Board, int PadGroupIndex, void*& PadGroup);
    vSDK_Board_GetPadGroupByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPadGroupByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PadGroupIndex, PadGroup);
    }
    return result;
}

 //根据PadGroupID获取PadGroup
// VSDK_EXPORT int vSDK_Board_GetPadGroupByID(Board _Board, int _PadGroupID, PadGroup &_PadGroup);
int vSDK::vSDK_Board_GetPadGroupByID(void* Board, int PadGroupID, void*& PadGroup)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPadGroupByID)(void* Board, int PadGroupID, void*& PadGroup);
    vSDK_Board_GetPadGroupByID vSDK_function= reinterpret_cast<vSDK_Board_GetPadGroupByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPadGroupByID"));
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
int vSDK::vSDK_Board_AddPackage(void* Board, void*& Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPackage)(void* Board, void*& Package);
    vSDK_Board_AddPackage vSDK_function= reinterpret_cast<vSDK_Board_AddPackage>(G_PcbBaseDllLib->resolve("vSDK_Board_AddPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Package);
    }
    return result;
}

 //获取Board中封装Package数量
// VSDK_EXPORT int vSDK_Board_GetPackageListCount(Board _Board, int &_PackageCount);
int vSDK::vSDK_Board_GetPackageListCount(void* Board, int& PackageCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageListCount)(void* Board, int& PackageCount);
    vSDK_Board_GetPackageListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPackageListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackageListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByIndex(Board _Board, int _PackageIndex, Package &_Package);
int vSDK::vSDK_Board_GetPackageByIndex(void* Board, int PackageIndex, void*& Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByIndex)(void* Board, int PackageIndex, void*& Package);
    vSDK_Board_GetPackageByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackageByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageIndex, Package);
    }
    return result;
}

 //根据封装ID获取封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByID(Board _Board, const int _PackageId, Package &_Package);
int vSDK::vSDK_Board_GetPackageByID(void* Board, int PackageId, void*& Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByID)(void* Board, int PackageId, void*& Package);
    vSDK_Board_GetPackageByID vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackageByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageId, Package);
    }
    return result;
}

 //根据封装名称获取封装Package
// VSDK_EXPORT int vSDK_Board_GetPackageByName(Board _Board, const char* _PackageName, Package &_Package);
int vSDK::vSDK_Board_GetPackageByName(void* Board, const char* PackageName, void*& Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackageByName)(void* Board, const char* PackageName, void*& Package);
    vSDK_Board_GetPackageByName vSDK_function= reinterpret_cast<vSDK_Board_GetPackageByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackageByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PackageName, Package);
    }
    return result;
}

 //根据封装ID获取封装的图形数据PackageShapes
// VSDK_EXPORT int vSDK_Board_Package_GetPackageShapesByID(Board _Board, const int _iPackageID, PackageShapes &_PackageShapes);
int vSDK::vSDK_Board_Package_GetPackageShapesByID(void* Board, int IPackageID, void*& PackageShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Package_GetPackageShapesByID)(void* Board, int IPackageID, void*& PackageShapes);
    vSDK_Board_Package_GetPackageShapesByID vSDK_function= reinterpret_cast<vSDK_Board_Package_GetPackageShapesByID>(G_PcbBaseDllLib->resolve("vSDK_Board_Package_GetPackageShapesByID"));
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
int vSDK::vSDK_Board_AddPart(void* Board, void*& Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddPart)(void* Board, void*& Part);
    vSDK_Board_AddPart vSDK_function= reinterpret_cast<vSDK_Board_AddPart>(G_PcbBaseDllLib->resolve("vSDK_Board_AddPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Part);
    }
    return result;
}

 //获取Board中元件Part数量
// VSDK_EXPORT int vSDK_Board_GetPartListCount(Board _Board, int &_PartCount);
int vSDK::vSDK_Board_GetPartListCount(void* Board, int& PartCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartListCount)(void* Board, int& PartCount);
    vSDK_Board_GetPartListCount vSDK_function= reinterpret_cast<vSDK_Board_GetPartListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Part
// VSDK_EXPORT int vSDK_Board_GetPartByIndex(Board _Board, int _PartIndex, Part &_Part);
int vSDK::vSDK_Board_GetPartByIndex(void* Board, int PartIndex, void*& Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByIndex)(void* Board, int PartIndex, void*& Part);
    vSDK_Board_GetPartByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartIndex, Part);
    }
    return result;
}

 //根据元件ID获取元件Part
// VSDK_EXPORT int vSDK_Board_GetPartByID(Board _Board, int _PartID, Part &_Part);
int vSDK::vSDK_Board_GetPartByID(void* Board, int PartID, void*& Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByID)(void* Board, int PartID, void*& Part);
    vSDK_Board_GetPartByID vSDK_function= reinterpret_cast<vSDK_Board_GetPartByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartID, Part);
    }
    return result;
}

 //根据元件名称获取元件Part
// VSDK_EXPORT int vSDK_Board_GetPartByName(Board _Board, const char* _PartName, Part &_Part);
int vSDK::vSDK_Board_GetPartByName(void* Board, const char* PartName, void*& Part)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartByName)(void* Board, const char* PartName, void*& Part);
    vSDK_Board_GetPartByName vSDK_function= reinterpret_cast<vSDK_Board_GetPartByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, PartName, Part);
    }
    return result;
}

 //根据元件ID,引脚ID获取元件引脚坐标
// VSDK_EXPORT int vSDK_Board_PartPinPos(Board _Board, const int _iPartID, const int _iPinID, double &_dPosX, double &_dPosY);
int vSDK::vSDK_Board_PartPinPos(void* Board, int IPartID, int IPinID, double& DPosX, double& DPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PartPinPos)(void* Board, int IPartID, int IPinID, double& DPosX, double& DPosY);
    vSDK_Board_PartPinPos vSDK_function= reinterpret_cast<vSDK_Board_PartPinPos>(G_PcbBaseDllLib->resolve("vSDK_Board_PartPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, DPosX, DPosY);
    }
    return result;
}

 //根据元件ID,引脚ID获取封装的PIN，元件引脚坐标和角度不能直接取用
// VSDK_EXPORT int vSDK_Board_GetPartPin(Board _Board, const int _iPartID, const int _iPinID, Pin &_Pin);
int vSDK::vSDK_Board_GetPartPin(void* Board, int IPartID, int IPinID, void*& Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPin)(void* Board, int IPartID, int IPinID, void*& Pin);
    vSDK_Board_GetPartPin vSDK_function= reinterpret_cast<vSDK_Board_GetPartPin>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartPin"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, Pin);
    }
    return result;
}

 //根据元件ID获取元件的图形数据PackageShapes（经过元件的Offset变换过的）
// VSDK_EXPORT int vSDK_Board_Part_GetPackageShapesByID(Board _Board, const int _iPartID, PackageShapes &_PackageShapes);
int vSDK::vSDK_Board_Part_GetPackageShapesByID(void* Board, int IPartID, void*& PackageShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_Part_GetPackageShapesByID)(void* Board, int IPartID, void*& PackageShapes);
    vSDK_Board_Part_GetPackageShapesByID vSDK_function= reinterpret_cast<vSDK_Board_Part_GetPackageShapesByID>(G_PcbBaseDllLib->resolve("vSDK_Board_Part_GetPackageShapesByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, PackageShapes);
    }
    return result;
}

//-------------------------------------------------------------
//Board中添加Via
// VSDK_EXPORT int vSDK_Board_AddVia(Board _Board, const int NetID, const int _PadGroupID, const char* PadName, Via &_Via);
int vSDK::vSDK_Board_AddVia(void* Board, int NetID, int PadGroupID, const char* PadName, void*& Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddVia)(void* Board, int NetID, int PadGroupID, const char* PadName, void*& Via);
    vSDK_Board_AddVia vSDK_function= reinterpret_cast<vSDK_Board_AddVia>(G_PcbBaseDllLib->resolve("vSDK_Board_AddVia"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, NetID, PadGroupID, PadName, Via);
    }
    return result;
}

 //获取Board中Via数量
// VSDK_EXPORT int vSDK_Board_GetViaListCount(Board _Board, int &_ViaCount);
int vSDK::vSDK_Board_GetViaListCount(void* Board, int& ViaCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaListCount)(void* Board, int& ViaCount);
    vSDK_Board_GetViaListCount vSDK_function= reinterpret_cast<vSDK_Board_GetViaListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetViaListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ViaCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Via
// VSDK_EXPORT int vSDK_Board_GetViaByIndex(Board _Board, int _ViaIndex, Via &_Via);
int vSDK::vSDK_Board_GetViaByIndex(void* Board, int ViaIndex, void*& Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaByIndex)(void* Board, int ViaIndex, void*& Via);
    vSDK_Board_GetViaByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetViaByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetViaByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ViaIndex, Via);
    }
    return result;
}

 //根据Via原始编号，获取Via
// VSDK_EXPORT int vSDK_Board_GetViaByID(Board _Board, const int _iViaID, Via &_Via);
int vSDK::vSDK_Board_GetViaByID(void* Board, int IViaID, void*& Via)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetViaByID)(void* Board, int IViaID, void*& Via);
    vSDK_Board_GetViaByID vSDK_function= reinterpret_cast<vSDK_Board_GetViaByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetViaByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IViaID, Via);
    }
    return result;
}

//-------------------------------------------------------------
 //Board中添加Mark
// VSDK_EXPORT int vSDK_Board_AddMark(Board _Board, Mark &_Mark);
int vSDK::vSDK_Board_AddMark(void* Board, void*& Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_AddMark)(void* Board, void*& Mark);
    vSDK_Board_AddMark vSDK_function= reinterpret_cast<vSDK_Board_AddMark>(G_PcbBaseDllLib->resolve("vSDK_Board_AddMark"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Mark);
    }
    return result;
}

 //获取Board中Mark数量
// VSDK_EXPORT int vSDK_Board_GetMarkListCount(Board _Board, int &_MarkCount);
int vSDK::vSDK_Board_GetMarkListCount(void* Board, int& MarkCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkListCount)(void* Board, int& MarkCount);
    vSDK_Board_GetMarkListCount vSDK_function= reinterpret_cast<vSDK_Board_GetMarkListCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetMarkListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkCount);
    }
    return result;
}

 //根据序号（0~n），获取Board中序号对应的Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByIndex(Board _Board, const int _MarkIndex, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByIndex(void* Board, int MarkIndex, void*& Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByIndex)(void* Board, int MarkIndex, void*& Mark);
    vSDK_Board_GetMarkByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetMarkByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkIndex, Mark);
    }
    return result;
}

 //根据MarkID获取Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByID(Board _Board, const int _MarkID, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByID(void* Board, int MarkID, void*& Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByID)(void* Board, int MarkID, void*& Mark);
    vSDK_Board_GetMarkByID vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByID>(G_PcbBaseDllLib->resolve("vSDK_Board_GetMarkByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkID, Mark);
    }
    return result;
}

 //根据Mark名称获取Mark
// VSDK_EXPORT int vSDK_Board_GetMarkByName(Board _Board, const char* _MarkName, Mark &_Mark);
int vSDK::vSDK_Board_GetMarkByName(void* Board, const char* MarkName, void*& Mark)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetMarkByName)(void* Board, const char* MarkName, void*& Mark);
    vSDK_Board_GetMarkByName vSDK_function= reinterpret_cast<vSDK_Board_GetMarkByName>(G_PcbBaseDllLib->resolve("vSDK_Board_GetMarkByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkName, Mark);
    }
    return result;
}

 //根据MarkID删除Mark
// VSDK_EXPORT int vSDK_Board_DeleteMarkByID(Board _Board, const int _MarkID);
int vSDK::vSDK_Board_DeleteMarkByID(void* Board, int MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_DeleteMarkByID)(void* Board, int MarkID);
    vSDK_Board_DeleteMarkByID vSDK_function= reinterpret_cast<vSDK_Board_DeleteMarkByID>(G_PcbBaseDllLib->resolve("vSDK_Board_DeleteMarkByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, MarkID);
    }
    return result;
}

 //根据序号（0~n）删除Mark，如要删除多个，循环时需从后往前删（大序号-->小序号）
// VSDK_EXPORT int vSDK_Board_DeleteMarkByIndex(Board _Board, const int _MarkIndex);
int vSDK::vSDK_Board_DeleteMarkByIndex(void* Board, int MarkIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_DeleteMarkByIndex)(void* Board, int MarkIndex);
    vSDK_Board_DeleteMarkByIndex vSDK_function= reinterpret_cast<vSDK_Board_DeleteMarkByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_DeleteMarkByIndex"));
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
    vSDK_Board_RefreshMarkList vSDK_function= reinterpret_cast<vSDK_Board_RefreshMarkList>(G_PcbBaseDllLib->resolve("vSDK_Board_RefreshMarkList"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

 //创建模糊匹配指针
// VSDK_EXPORT int vSDK_CreateRegex(void* &_regex);
int vSDK::vSDK_CreateRegex(void*& Regex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CreateRegex)(void*& Regex);
    vSDK_CreateRegex vSDK_function= reinterpret_cast<vSDK_CreateRegex>(G_PcbBaseDllLib->resolve("vSDK_CreateRegex"));
    if(vSDK_function)
    {
        result = vSDK_function(Regex);
    }
    return result;
}

 //执行判断字符串模糊匹配
// VSDK_EXPORT int vSDK_Regex_RegexStr(void* _regex, const char* _str, const char* _expression_str, bool &_bValue);
int vSDK::vSDK_Regex_RegexStr(void* Regex, const char* Str, const char* Expressionstr, bool& BValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Regex_RegexStr)(void* Regex, const char* Str, const char* Expressionstr, bool& BValue);
    vSDK_Regex_RegexStr vSDK_function= reinterpret_cast<vSDK_Regex_RegexStr>(G_PcbBaseDllLib->resolve("vSDK_Regex_RegexStr"));
    if(vSDK_function)
    {
        result = vSDK_function(Regex, Str, Expressionstr, BValue);
    }
    return result;
}

//BOM相关
// VSDK_EXPORT int vSDK_BOM_GetName(BOM _BOM, char* &_cBOMName);
int vSDK::vSDK_BOM_GetName(void* BOM, char*& CBOMName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetName)(void* BOM, char*& CBOMName);
    vSDK_BOM_GetName vSDK_function= reinterpret_cast<vSDK_BOM_GetName>(G_PcbBaseDllLib->resolve("vSDK_BOM_GetName"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, CBOMName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_GetPath(BOM _BOM, char* &_cBOMPath);
int vSDK::vSDK_BOM_GetPath(void* BOM, char*& CBOMPath)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPath)(void* BOM, char*& CBOMPath);
    vSDK_BOM_GetPath vSDK_function= reinterpret_cast<vSDK_BOM_GetPath>(G_PcbBaseDllLib->resolve("vSDK_BOM_GetPath"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, CBOMPath);
    }
    return result;
}

 //const int _Flag(主料或替代料标记；0-主料，1-替换料)
// VSDK_EXPORT int vSDK_BOM_AddPN(BOM _BOM, const char* _PNName, const int _Flag, PN &_PN);
int vSDK::vSDK_BOM_AddPN(void* BOM, const char* PNName, int Flag, void*& PN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_AddPN)(void* BOM, const char* PNName, int Flag, void*& PN);
    vSDK_BOM_AddPN vSDK_function= reinterpret_cast<vSDK_BOM_AddPN>(G_PcbBaseDllLib->resolve("vSDK_BOM_AddPN"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, PNName, Flag, PN);
    }
    return result;
}

 //获取BOM中PN数量
// VSDK_EXPORT int vSDK_BOM_GetPNListCount(BOM _BOM, int &_PNCount);
int vSDK::vSDK_BOM_GetPNListCount(void* BOM, int& PNCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPNListCount)(void* BOM, int& PNCount);
    vSDK_BOM_GetPNListCount vSDK_function= reinterpret_cast<vSDK_BOM_GetPNListCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_GetPNListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, PNCount);
    }
    return result;
}

 //根据序号（0~n），获取BOM中序号对应的PN
// VSDK_EXPORT int vSDK_BOM_GetPNByIndex(BOM _BOM, int _Index, PN &_PN);
int vSDK::vSDK_BOM_GetPNByIndex(void* BOM, int Index, void*& PN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_GetPNByIndex)(void* BOM, int Index, void*& PN);
    vSDK_BOM_GetPNByIndex vSDK_function= reinterpret_cast<vSDK_BOM_GetPNByIndex>(G_PcbBaseDllLib->resolve("vSDK_BOM_GetPNByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOM, Index, PN);
    }
    return result;
}

 //获取PN的PNName
// VSDK_EXPORT int vSDK_BOM_PN_GetPNName(PN _PN, char* &_PNName);
int vSDK::vSDK_BOM_PN_GetPNName(void* PN, char*& PNName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNName)(void* PN, char*& PNName);
    vSDK_BOM_PN_GetPNName vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNName>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPNName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PNName);
    }
    return result;
}

 //获取主料，替代料标记；0-主料，1-替换料
// VSDK_EXPORT int vSDK_BOM_PN_GetPNFlag(PN _PN, int &_Flag);
int vSDK::vSDK_BOM_PN_GetPNFlag(void* PN, int& Flag)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNFlag)(void* PN, int& Flag);
    vSDK_BOM_PN_GetPNFlag vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNFlag>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPNFlag"));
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
    vSDK_BOM_PN_AddAltPN vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddAltPN>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_AddAltPN"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CAltPN);
    }
    return result;
}

 //获取主料关联的替代料数量
// VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsCount(PN _PN, int &_AltPNCount);
int vSDK::vSDK_BOM_PN_GetAltPNsCount(void* PN, int& AltPNCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetAltPNsCount)(void* PN, int& AltPNCount);
    vSDK_BOM_PN_GetAltPNsCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetAltPNsCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetAltPNsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, AltPNCount);
    }
    return result;
}

 //根据序号（0~n），获取主料关联中序号对应的替代料
// VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsByIndex(PN _PN, const int _Index, char* &_cAltPN);
int vSDK::vSDK_BOM_PN_GetAltPNsByIndex(void* PN, int Index, char*& CAltPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetAltPNsByIndex)(void* PN, int Index, char*& CAltPN);
    vSDK_BOM_PN_GetAltPNsByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetAltPNsByIndex>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetAltPNsByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, CAltPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_AddPNParam(PN _PN, const char* _cKey, const char* _cValue);
int vSDK::vSDK_BOM_PN_AddPNParam(void* PN, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_AddPNParam)(void* PN, const char* CKey, const char* CValue);
    vSDK_BOM_PN_AddPNParam vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddPNParam>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_AddPNParam"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsCount(PN _PN, int &_ParamsCount);
int vSDK::vSDK_BOM_PN_GetPNParamsCount(void* PN, int& ParamsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNParamsCount)(void* PN, int& ParamsCount);
    vSDK_BOM_PN_GetPNParamsCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNParamsCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPNParamsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, ParamsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsByIndex(PN _PN, const int _Index, char* &_cKey, char* &_cValue);
int vSDK::vSDK_BOM_PN_GetPNParamsByIndex(void* PN, int Index, char*& CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPNParamsByIndex)(void* PN, int Index, char*& CKey, char*& CValue);
    vSDK_BOM_PN_GetPNParamsByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPNParamsByIndex>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPNParamsByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_AddPartName(PN _PN, const char* _cPartName);
int vSDK::vSDK_BOM_PN_AddPartName(void* PN, const char* CPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_AddPartName)(void* PN, const char* CPartName);
    vSDK_BOM_PN_AddPartName vSDK_function= reinterpret_cast<vSDK_BOM_PN_AddPartName>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_AddPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, CPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetPartNamesCount(void* PN, int& PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPartNamesCount)(void* PN, int& PartNameCount);
    vSDK_BOM_PN_GetPartNamesCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPartNamesCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPartNamesCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesByIndex(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetPartNamesByIndex(void* PN, int Index, char*& CPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetPartNamesByIndex)(void* PN, int Index, char*& CPartName);
    vSDK_BOM_PN_GetPartNamesByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetPartNamesByIndex>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetPartNamesByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, CPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartNameCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetCADLinkPartNameCount(void* PN, int& PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetCADLinkPartNameCount)(void* PN, int& PartNameCount);
    vSDK_BOM_PN_GetCADLinkPartNameCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetCADLinkPartNameCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetCADLinkPartNameCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartName(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetCADLinkPartName(void* PN, int Index, char*& CPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetCADLinkPartName)(void* PN, int Index, char*& CPartName);
    vSDK_BOM_PN_GetCADLinkPartName vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetCADLinkPartName>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetCADLinkPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, CPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameCount(PN _PN, int &_PartNameCount);
int vSDK::vSDK_BOM_PN_GetNoInCADPartNameCount(void* PN, int& PartNameCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetNoInCADPartNameCount)(void* PN, int& PartNameCount);
    vSDK_BOM_PN_GetNoInCADPartNameCount vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetNoInCADPartNameCount>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetNoInCADPartNameCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, PartNameCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameByIndex(PN _PN, const int _Index, char* &_cPartName);
int vSDK::vSDK_BOM_PN_GetNoInCADPartNameByIndex(void* PN, int Index, char*& CPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BOM_PN_GetNoInCADPartNameByIndex)(void* PN, int Index, char*& CPartName);
    vSDK_BOM_PN_GetNoInCADPartNameByIndex vSDK_function= reinterpret_cast<vSDK_BOM_PN_GetNoInCADPartNameByIndex>(G_PcbBaseDllLib->resolve("vSDK_BOM_PN_GetNoInCADPartNameByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PN, Index, CPartName);
    }
    return result;
}

 //转stp
 //const char* fn：物料颜色配置文件
// VSDK_EXPORT int vSDK_Component_InitMaterilList(const char* _cFilename);
int vSDK::vSDK_Component_InitMaterilList(const char* CFilename)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Component_InitMaterilList)(const char* CFilename);
    vSDK_Component_InitMaterilList vSDK_function= reinterpret_cast<vSDK_Component_InitMaterilList>(G_PcbBaseDllLib->resolve("vSDK_Component_InitMaterilList"));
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
    vSDK_Component_ComponentToFile_STP vSDK_function= reinterpret_cast<vSDK_Component_ComponentToFile_STP>(G_PcbBaseDllLib->resolve("vSDK_Component_ComponentToFile_STP"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyDataStr, PinDataStr, Strcomptype, CFilename);
    }
    return result;
}

 //构建Component结构
// VSDK_EXPORT int vSDK_Create_VayoComponent(void* &_ComponentData);
int vSDK::vSDK_Create_VayoComponent(void*& ComponentData)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_VayoComponent)(void*& ComponentData);
    vSDK_Create_VayoComponent vSDK_function= reinterpret_cast<vSDK_Create_VayoComponent>(G_PcbBaseDllLib->resolve("vSDK_Create_VayoComponent"));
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
    vSDK_Destroy_VayoComponent vSDK_function= reinterpret_cast<vSDK_Destroy_VayoComponent>(G_PcbBaseDllLib->resolve("vSDK_Destroy_VayoComponent"));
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
    vSDK_LoadDataFromString_Pins vSDK_function= reinterpret_cast<vSDK_LoadDataFromString_Pins>(G_PcbBaseDllLib->resolve("vSDK_LoadDataFromString_Pins"));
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
    vSDK_LoadDataFromString_BodyPins vSDK_function= reinterpret_cast<vSDK_LoadDataFromString_BodyPins>(G_PcbBaseDllLib->resolve("vSDK_LoadDataFromString_BodyPins"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, BodyDataStr, PinDataStr);
    }
    return result;
}

 //Body
// VSDK_EXPORT int vSDK_GetVayoComponent_BodyDatasCount(void* _ComponentData, int &_BodyPlanesCount);
int vSDK::vSDK_GetVayoComponent_BodyDatasCount(void* ComponentData, int& BodyPlanesCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_BodyDatasCount)(void* ComponentData, int& BodyPlanesCount);
    vSDK_GetVayoComponent_BodyDatasCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_BodyDatasCount>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_BodyDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, BodyPlanesCount);
    }
    return result;
}

 //根据Body序号_iIndex(0~n)获取PadSymbol的Shape
// VSDK_EXPORT int vSDK_GetVayoComponent_BodyDataByIndex(void* _ComponentData, const int _iIndex, double &_h1, double &_h2, char* &_ext_string, void* &_Shape);
int vSDK::vSDK_GetVayoComponent_BodyDataByIndex(void* ComponentData, int IIndex, double& H1, double& H2, char*& Extstring, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_BodyDataByIndex)(void* ComponentData, int IIndex, double& H1, double& H2, char*& Extstring, void*& Shape);
    vSDK_GetVayoComponent_BodyDataByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_BodyDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_BodyDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, H1, H2, Extstring, Shape);
    }
    return result;
}

 //Pin
// VSDK_EXPORT int vSDK_GetVayoComponent_PinCount(void* _ComponentData, int &_PinCount);
int vSDK::vSDK_GetVayoComponent_PinCount(void* ComponentData, int& PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinCount)(void* ComponentData, int& PinCount);
    vSDK_GetVayoComponent_PinCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinCount>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, int &_iPinID, int &_PadSymbol_Index, double &_x, double &_y, double &_angle_deg, double &_thinkness, int &_prop1);
int vSDK::vSDK_GetVayoComponent_PinDataByIndex(void* ComponentData, int IIndex, int& IPinID, int& PadSymbolIndex, double& X, double& Y, double& Angledeg, double& Thinkness, int& Prop1)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinDataByIndex)(void* ComponentData, int IIndex, int& IPinID, int& PadSymbolIndex, double& X, double& Y, double& Angledeg, double& Thinkness, int& Prop1);
    vSDK_GetVayoComponent_PinDataByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PinDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, IPinID, PadSymbolIndex, X, Y, Angledeg, Thinkness, Prop1);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PinPropByIndex(void* _ComponentData, const int _iIndex, char* &_PinName, char* &_PinNumber, int &_Used, int &_EType, int &_MType, int &_Side, int &_prop1, int &_prop2, int &_prop3, int &_prop4, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
int vSDK::vSDK_GetVayoComponent_PinPropByIndex(void* ComponentData, int IIndex, char*& PinName, char*& PinNumber, int& Used, int& EType, int& MType, int& Side, int& Prop1, int& Prop2, int& Prop3, int& Prop4, char*& CPINATTRIBUTE, char*& CPINTYPE, char*& Extstring)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PinPropByIndex)(void* ComponentData, int IIndex, char*& PinName, char*& PinNumber, int& Used, int& EType, int& MType, int& Side, int& Prop1, int& Prop2, int& Prop3, int& Prop4, char*& CPINATTRIBUTE, char*& CPINTYPE, char*& Extstring);
    vSDK_GetVayoComponent_PinPropByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PinPropByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PinPropByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, PinName, PinNumber, Used, EType, MType, Side, Prop1, Prop2, Prop3, Prop4, CPINATTRIBUTE, CPINTYPE, Extstring);
    }
    return result;
}

 //PadSymbol
// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolCount(void* _ComponentData, int &_PadSymbolCount);
int vSDK::vSDK_GetVayoComponent_PadSymbolCount(void* ComponentData, int& PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolCount)(void* ComponentData, int& PadSymbolCount);
    vSDK_GetVayoComponent_PadSymbolCount vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolCount>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PadSymbolCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PadSymbolCount);
    }
    return result;
}

 //根据PadSymbol序号_iIndex(0~n)获取PadSymbol的Shape
// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* &_Shape);
int vSDK::vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, int IIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolShapeByIndex)(void* ComponentData, int IIndex, void*& Shape);
    vSDK_GetVayoComponent_PadSymbolShapeByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PadSymbolShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolPropByIndex(void* _ComponentData, const int _iIndex, int &_LeadType, int &_Pin_Type, double &_Height, int &_EType, int &_MType, int &_Materil_ID, int &_Pin_3DType, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
int vSDK::vSDK_GetVayoComponent_PadSymbolPropByIndex(void* ComponentData, int IIndex, int& LeadType, int& PinType, double& Height, int& EType, int& MType, int& MaterilID, int& Pin3DType, char*& CPINATTRIBUTE, char*& CPINTYPE, char*& Extstring)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetVayoComponent_PadSymbolPropByIndex)(void* ComponentData, int IIndex, int& LeadType, int& PinType, double& Height, int& EType, int& MType, int& MaterilID, int& Pin3DType, char*& CPINATTRIBUTE, char*& CPINTYPE, char*& Extstring);
    vSDK_GetVayoComponent_PadSymbolPropByIndex vSDK_function= reinterpret_cast<vSDK_GetVayoComponent_PadSymbolPropByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetVayoComponent_PadSymbolPropByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, LeadType, PinType, Height, EType, MType, MaterilID, Pin3DType, CPINATTRIBUTE, CPINTYPE, Extstring);
    }
    return result;
}

 //--------
 //压入实物数据
// VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolCount(void* _ComponentData, const int _PadSymbolCount);
int vSDK::vSDK_SetVayoComponent_PadSymbolCount(void* ComponentData, int PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PadSymbolCount)(void* ComponentData, int PadSymbolCount);
    vSDK_SetVayoComponent_PadSymbolCount vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PadSymbolCount>(G_PcbBaseDllLib->resolve("vSDK_SetVayoComponent_PadSymbolCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PadSymbolCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* _Shape);
int vSDK::vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, int IIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PadSymbolShapeByIndex)(void* ComponentData, int IIndex, void* Shape);
    vSDK_SetVayoComponent_PadSymbolShapeByIndex vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PadSymbolShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_SetVayoComponent_PadSymbolShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PinCount(void* _ComponentData, const int _PinCount);
int vSDK::vSDK_SetVayoComponent_PinCount(void* ComponentData, int PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PinCount)(void* ComponentData, int PinCount);
    vSDK_SetVayoComponent_PinCount vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PinCount>(G_PcbBaseDllLib->resolve("vSDK_SetVayoComponent_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_SetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, const int _iPinID, const int _PadSymbol_Index, const double _x, const double _y, const double _angle_deg, const double _thinkness, const int _prop1);
int vSDK::vSDK_SetVayoComponent_PinDataByIndex(void* ComponentData, int IIndex, int IPinID, int PadSymbolIndex, double X, double Y, double Angledeg, double Thinkness, int Prop1)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_SetVayoComponent_PinDataByIndex)(void* ComponentData, int IIndex, int IPinID, int PadSymbolIndex, double X, double Y, double Angledeg, double Thinkness, int Prop1);
    vSDK_SetVayoComponent_PinDataByIndex vSDK_function= reinterpret_cast<vSDK_SetVayoComponent_PinDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_SetVayoComponent_PinDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, IIndex, IPinID, PadSymbolIndex, X, Y, Angledeg, Thinkness, Prop1);
    }
    return result;
}

 //实物图形转成实物字符串数据
// VSDK_EXPORT int vSDK_TransformPinsDataToString(void* _ComponentData, char* &_PinData_Str);
int vSDK::vSDK_TransformPinsDataToString(void* ComponentData, char*& PinDataStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_TransformPinsDataToString)(void* ComponentData, char*& PinDataStr);
    vSDK_TransformPinsDataToString vSDK_function= reinterpret_cast<vSDK_TransformPinsDataToString>(G_PcbBaseDllLib->resolve("vSDK_TransformPinsDataToString"));
    if(vSDK_function)
    {
        result = vSDK_function(ComponentData, PinDataStr);
    }
    return result;
}

 //--------
//DcodeTable
 //获取DcodeTable上对象Dcode数量
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeCount(DcodeTable _DcodeTable, int &_DcodeCount);
int vSDK::vSDK_DcodeTable_GetDcodeCount(void* DcodeTable, int& DcodeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeCount)(void* DcodeTable, int& DcodeCount);
    vSDK_DcodeTable_GetDcodeCount vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeCount>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_GetDcodeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeCount);
    }
    return result;
}

 //获取Dcode的基本信息根据序号
 //循环_DcodeCount，获取序号对应的Dcode形状数（Dcode有嵌套形状时，_iShapeCount > 1）
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeCount(DcodeTable _DcodeTable, const int _DcodeIndex, int &_ShapeCount);
int vSDK::vSDK_DcodeTable_GetDcodeShapeCount(void* DcodeTable, int DcodeIndex, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeShapeCount)(void* DcodeTable, int DcodeIndex, int& ShapeCount);
    vSDK_DcodeTable_GetDcodeShapeCount vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeShapeCount>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_GetDcodeShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeIndex, ShapeCount);
    }
    return result;
}

 //循环_DcodeCount和二级循环_iShapeCount，获取序号对应的Dcode的第几个图形Shape
// VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeByIndex(DcodeTable _DcodeTable, const int _DcodeIndex, const int _iShapeIndex, Shape* &_Shape);
int vSDK::vSDK_DcodeTable_GetDcodeShapeByIndex(void* DcodeTable, int DcodeIndex, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_GetDcodeShapeByIndex)(void* DcodeTable, int DcodeIndex, int IShapeIndex, void*& Shape);
    vSDK_DcodeTable_GetDcodeShapeByIndex vSDK_function= reinterpret_cast<vSDK_DcodeTable_GetDcodeShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_GetDcodeShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeIndex, IShapeIndex, Shape);
    }
    return result;
}

 //根据圆形大小及中心点坐标，查找单独圆形Dcode，存在获取单独圆形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindRoundDcodeIDBySize)(void* DcodeTable, double CenterX, double CenterY, double Size, int& DcodeID);
    vSDK_DcodeTable_FindRoundDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindRoundDcodeIDBySize>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_FindRoundDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Size, DcodeID);
    }
    return result;
}

 //根据矩形大小及中心点坐标，查找单独矩形Dcode，存在获取单独矩形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable _DcodeTable, const double _CenterX, const double _CenterY, const double _Length, const double _Width, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindRectangleDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Length, double Width, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindRectangleDcodeIDBySize)(void* DcodeTable, double CenterX, double CenterY, double Length, double Width, int& DcodeID);
    vSDK_DcodeTable_FindRectangleDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindRectangleDcodeIDBySize>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_FindRectangleDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Length, Width, DcodeID);
    }
    return result;
}

 //根据两点线段，查找单独两点线段Dcode，存在获取单独两点线段Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindLineDcodeIDBySize(DcodeTable _DcodeTable, const double _dSX, const double _dSY, const double _dEX, const double _dEY, const double _Width, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindLineDcodeIDBySize(void* DcodeTable, double DSX, double DSY, double DEX, double DEY, double Width, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindLineDcodeIDBySize)(void* DcodeTable, double DSX, double DSY, double DEX, double DEY, double Width, int& DcodeID);
    vSDK_DcodeTable_FindLineDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindLineDcodeIDBySize>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_FindLineDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DSX, DSY, DEX, DEY, Width, DcodeID);
    }
    return result;
}

 //根据多边形结点，查找单独多边形Dcode，存在获取多边形Dcode的DcodeID
// VSDK_EXPORT int vSDK_DcodeTable_FindPolygonDcodeIDBySize(DcodeTable _DcodeTable, ArcOrPoints* &_ArcOrPoints, const int _iCount, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindPolygonDcodeIDBySize(void* DcodeTable, void*& ArcOrPoints, int ICount, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindPolygonDcodeIDBySize)(void* DcodeTable, void*& ArcOrPoints, int ICount, int& DcodeID);
    vSDK_DcodeTable_FindPolygonDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindPolygonDcodeIDBySize>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_FindPolygonDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, ArcOrPoints, ICount, DcodeID);
    }
    return result;
}

 //Shape* _Shape为Line，Arc时，需先判断线宽的Dcode是否存在，如不存在需先创建线宽Dcode
// VSDK_EXPORT int vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
int vSDK::vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize)(void* DcodeTable, double CenterX, double CenterY, double Size, int& DcodeID);
    vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize vSDK_function= reinterpret_cast<vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize>(G_PcbBaseDllLib->resolve("vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, CenterX, CenterY, Size, DcodeID);
    }
    return result;
}

 //在D码表DcodeTable中创建新的Dcode
// VSDK_EXPORT int vSDK_Dcode_CreateDcode(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
int vSDK::vSDK_Dcode_CreateDcode(void* DcodeTable, const char* DcodeName, const char* DcodeAliasName, void*& DCode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_CreateDcode)(void* DcodeTable, const char* DcodeName, const char* DcodeAliasName, void*& DCode);
    vSDK_Dcode_CreateDcode vSDK_function= reinterpret_cast<vSDK_Dcode_CreateDcode>(G_PcbBaseDllLib->resolve("vSDK_Dcode_CreateDcode"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DcodeName, DcodeAliasName, DCode);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Dcode_AddDcodeStart(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
 //在新建的Dcode中加图形（Shape），支持加多个
// VSDK_EXPORT int vSDK_Dcode_AddDcodeShape(DcodeTable _DcodeTable, DCode _DCode, Shape* _Shape);
int vSDK::vSDK_Dcode_AddDcodeShape(void* DcodeTable, void* DCode, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_AddDcodeShape)(void* DcodeTable, void* DCode, void* Shape);
    vSDK_Dcode_AddDcodeShape vSDK_function= reinterpret_cast<vSDK_Dcode_AddDcodeShape>(G_PcbBaseDllLib->resolve("vSDK_Dcode_AddDcodeShape"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DCode, Shape);
    }
    return result;
}

 //新建的Dcode图形加完后，获取Dcode的DcodeID
// VSDK_EXPORT int vSDK_Dcode_AddDcodeEnd(DcodeTable _DcodeTable, DCode _DCode, int &_DcodeID);
int vSDK::vSDK_Dcode_AddDcodeEnd(void* DcodeTable, void* DCode, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Dcode_AddDcodeEnd)(void* DcodeTable, void* DCode, int& DcodeID);
    vSDK_Dcode_AddDcodeEnd vSDK_function= reinterpret_cast<vSDK_Dcode_AddDcodeEnd>(G_PcbBaseDllLib->resolve("vSDK_Dcode_AddDcodeEnd"));
    if(vSDK_function)
    {
        result = vSDK_function(DcodeTable, DCode, DcodeID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetLayers_ByCON(Board _Board, const char* _sUnit, const char* _cCONStr, int* &_LayerIDs, int &_LayersNum);
int vSDK::vSDK_GetLayers_ByCON(void* Board, const char* SUnit, const char* CCONStr, void*& LayerIDs, int& LayersNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetLayers_ByCON)(void* Board, const char* SUnit, const char* CCONStr, void*& LayerIDs, int& LayersNum);
    vSDK_GetLayers_ByCON vSDK_function= reinterpret_cast<vSDK_GetLayers_ByCON>(G_PcbBaseDllLib->resolve("vSDK_GetLayers_ByCON"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SUnit, CCONStr, LayerIDs, LayersNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetPartIDs_ByCON(const char* _exefile_path, const char* _sJobPath, Board _Board, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_PartIDs, int &_PartIDsNum);
int vSDK::vSDK_GetPartIDs_ByCON(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, void*& PartIDs, int& PartIDsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPartIDs_ByCON)(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, void*& PartIDs, int& PartIDsNum);
    vSDK_GetPartIDs_ByCON vSDK_function= reinterpret_cast<vSDK_GetPartIDs_ByCON>(G_PcbBaseDllLib->resolve("vSDK_GetPartIDs_ByCON"));
    if(vSDK_function)
    {
        result = vSDK_function(Exefilepath, SJobPath, Board, SUnit, ICONID, CCONStr, COUTStr, CExtStr, PartIDs, PartIDsNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetLayerObjs_ByCON(const char* _exefile_path, const char* _sJobPath, Pcb _Pcb, Board _Board, const int _iLayerID, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_LayerObjs, int &_ObjsNum);
int vSDK::vSDK_GetLayerObjs_ByCON(const char* Exefilepath, const char* SJobPath, void* Pcb, void* Board, int ILayerID, const char* SUnit, int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, void*& LayerObjs, int& ObjsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetLayerObjs_ByCON)(const char* Exefilepath, const char* SJobPath, void* Pcb, void* Board, int ILayerID, const char* SUnit, int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, void*& LayerObjs, int& ObjsNum);
    vSDK_GetLayerObjs_ByCON vSDK_function= reinterpret_cast<vSDK_GetLayerObjs_ByCON>(G_PcbBaseDllLib->resolve("vSDK_GetLayerObjs_ByCON"));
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
int vSDK::vSDK_GetPartIDs_ByOUT(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const char* COUTStr, int& IExcludedGroup, int& OUTCON, int& IPartFilter, void*& PartIDs, int& PartIDsNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetPartIDs_ByOUT)(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const char* COUTStr, int& IExcludedGroup, int& OUTCON, int& IPartFilter, void*& PartIDs, int& PartIDsNum);
    vSDK_GetPartIDs_ByOUT vSDK_function= reinterpret_cast<vSDK_GetPartIDs_ByOUT>(G_PcbBaseDllLib->resolve("vSDK_GetPartIDs_ByOUT"));
    if(vSDK_function)
    {
        result = vSDK_function(Exefilepath, SJobPath, Board, SUnit, COUTStr, IExcludedGroup, OUTCON, IPartFilter, PartIDs, PartIDsNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Analysis_ColorValue(const char* _sUnit, const char* _cCOLStr, int &_VenderNum);
int vSDK::vSDK_Analysis_ColorValue(const char* SUnit, const char* CCOLStr, int& VenderNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Analysis_ColorValue)(const char* SUnit, const char* CCOLStr, int& VenderNum);
    vSDK_Analysis_ColorValue vSDK_function= reinterpret_cast<vSDK_Analysis_ColorValue>(G_PcbBaseDllLib->resolve("vSDK_Analysis_ColorValue"));
    if(vSDK_function)
    {
        result = vSDK_function(SUnit, CCOLStr, VenderNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_GetColor_VenderRangeCountByIndex(const int _iIndex, char* &_cVender, int &_VenderRangeNum);
int vSDK::vSDK_GetColor_VenderRangeCountByIndex(int IIndex, char*& CVender, int& VenderRangeNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetColor_VenderRangeCountByIndex)(int IIndex, char*& CVender, int& VenderRangeNum);
    vSDK_GetColor_VenderRangeCountByIndex vSDK_function= reinterpret_cast<vSDK_GetColor_VenderRangeCountByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetColor_VenderRangeCountByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(IIndex, CVender, VenderRangeNum);
    }
    return result;
}

 //_iRangeValue(1:True,-1:False)，其他时，用范围值
// VSDK_EXPORT int vSDK_GetColor_VenderRangeMinMaxByIndex(const int _iIndex, const int _iVenderIndex, int &_iRangeValue, double &_RangeMin, double &_RangeMax);
int vSDK::vSDK_GetColor_VenderRangeMinMaxByIndex(int IIndex, int IVenderIndex, int& IRangeValue, double& RangeMin, double& RangeMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetColor_VenderRangeMinMaxByIndex)(int IIndex, int IVenderIndex, int& IRangeValue, double& RangeMin, double& RangeMax);
    vSDK_GetColor_VenderRangeMinMaxByIndex vSDK_function= reinterpret_cast<vSDK_GetColor_VenderRangeMinMaxByIndex>(G_PcbBaseDllLib->resolve("vSDK_GetColor_VenderRangeMinMaxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(IIndex, IVenderIndex, IRangeValue, RangeMin, RangeMax);
    }
    return result;
}

//Layer相关
// VSDK_EXPORT int vSDK_Layer_SetLayerID(Layer _Layer, int _LayerID);
int vSDK::vSDK_Layer_SetLayerID(void* Layer, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerID)(void* Layer, int LayerID);
    vSDK_Layer_SetLayerID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerID>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerID(Layer _Layer, int &_LayerID);
int vSDK::vSDK_Layer_GetLayerID(void* Layer, int& LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerID)(void* Layer, int& LayerID);
    vSDK_Layer_GetLayerID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerID"));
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
    vSDK_Layer_SetLayerName vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerName(Layer _Layer, char* &_LayerName);
int vSDK::vSDK_Layer_GetLayerName(void* Layer, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerName)(void* Layer, char*& LayerName);
    vSDK_Layer_GetLayerName vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerName"));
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
    vSDK_Layer_SetLayerSide vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerSide>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerSide(Layer _Layer, int &_LayerSide);
int vSDK::vSDK_Layer_GetLayerSide(void* Layer, int& LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerSide)(void* Layer, int& LayerSide);
    vSDK_Layer_GetLayerSide vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerSide>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerSide"));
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
    vSDK_Layer_SetLayerType vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerType>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerType"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerType(Layer _Layer, int &_LayerType);
int vSDK::vSDK_Layer_GetLayerType(void* Layer, int& LayerType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerType)(void* Layer, int& LayerType);
    vSDK_Layer_GetLayerType vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerType>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerType"));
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
    vSDK_Layer_SetLayerThickness vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerThickness>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerThickness(Layer _Layer, double &_LayerThickness);
int vSDK::vSDK_Layer_GetLayerThickness(void* Layer, double& LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerThickness)(void* Layer, double& LayerThickness);
    vSDK_Layer_GetLayerThickness vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerThickness>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerThickness"));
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
    vSDK_Layer_SetReshThickness vSDK_function= reinterpret_cast<vSDK_Layer_SetReshThickness>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetReshThickness"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, LayerThickness);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetReshThickness(Layer _Layer, double &_LayerThickness);
int vSDK::vSDK_Layer_GetReshThickness(void* Layer, double& LayerThickness)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetReshThickness)(void* Layer, double& LayerThickness);
    vSDK_Layer_GetReshThickness vSDK_function= reinterpret_cast<vSDK_Layer_GetReshThickness>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetReshThickness"));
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
    vSDK_Layer_SetPositive vSDK_function= reinterpret_cast<vSDK_Layer_SetPositive>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, IsPositive);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPositive(Layer _Layer, bool &_isPositive);
int vSDK::vSDK_Layer_GetPositive(void* Layer, bool& IsPositive)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPositive)(void* Layer, bool& IsPositive);
    vSDK_Layer_GetPositive vSDK_function= reinterpret_cast<vSDK_Layer_GetPositive>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, IsPositive);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerSort(Layer _Layer, int _iLayerSort);
int vSDK::vSDK_Layer_SetLayerSort(void* Layer, int ILayerSort)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerSort)(void* Layer, int ILayerSort);
    vSDK_Layer_SetLayerSort vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerSort>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerSort"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, ILayerSort);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerSort(Layer _Layer, int &_iLayerSort);
int vSDK::vSDK_Layer_GetLayerSort(void* Layer, int& ILayerSort)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerSort)(void* Layer, int& ILayerSort);
    vSDK_Layer_GetLayerSort vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerSort>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerSort"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, ILayerSort);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetStartName(Layer _Layer, const char* _cStartName);
int vSDK::vSDK_Layer_SetStartName(void* Layer, const char* CStartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetStartName)(void* Layer, const char* CStartName);
    vSDK_Layer_SetStartName vSDK_function= reinterpret_cast<vSDK_Layer_SetStartName>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetStartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CStartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetStartName(Layer _Layer, char* &_cStartName);
int vSDK::vSDK_Layer_GetStartName(void* Layer, char*& CStartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetStartName)(void* Layer, char*& CStartName);
    vSDK_Layer_GetStartName vSDK_function= reinterpret_cast<vSDK_Layer_GetStartName>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetStartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CStartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetEndName(Layer _Layer, const char* _cEndName);
int vSDK::vSDK_Layer_SetEndName(void* Layer, const char* CEndName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetEndName)(void* Layer, const char* CEndName);
    vSDK_Layer_SetEndName vSDK_function= reinterpret_cast<vSDK_Layer_SetEndName>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetEndName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CEndName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetEndName(Layer _Layer, char* &_cEndName);
int vSDK::vSDK_Layer_GetEndName(void* Layer, char*& CEndName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetEndName)(void* Layer, char*& CEndName);
    vSDK_Layer_GetEndName vSDK_function= reinterpret_cast<vSDK_Layer_GetEndName>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetEndName"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, CEndName);
    }
    return result;
}

 //获取层附加属性的数量
// VSDK_EXPORT int vSDK_Layer_GetPropertyCount(Layer _Layer, int &_PropertyCount);
int vSDK::vSDK_Layer_GetPropertyCount(void* Layer, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPropertyCount)(void* Layer, int& PropertyCount);
    vSDK_Layer_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, PropertyCount);
    }
    return result;
}

 //根据序号（0~n），获取层附加属性对应的Key和值
// VSDK_EXPORT int vSDK_Layer_GetPropertyByIndex(Layer _Layer, int _iIndex, char* &_ckey, char* &_cvalue);
int vSDK::vSDK_Layer_GetPropertyByIndex(void* Layer, int IIndex, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPropertyByIndex)(void* Layer, int IIndex, char*& Ckey, char*& Cvalue);
    vSDK_Layer_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, IIndex, Ckey, Cvalue);
    }
    return result;
}

 //给层添加附加属性Key和值
// VSDK_EXPORT int vSDK_Layer_AddProperty(Layer _Layer, const char* _ckey, const char* _cvalue);
int vSDK::vSDK_Layer_AddProperty(void* Layer, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddProperty)(void* Layer, const char* Ckey, const char* Cvalue);
    vSDK_Layer_AddProperty vSDK_function= reinterpret_cast<vSDK_Layer_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPropertyByKey(Layer _Layer, const char* _Key, char* &_cValue);
int vSDK::vSDK_Layer_GetLayerPropertyByKey(void* Layer, const char* Key, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPropertyByKey)(void* Layer, const char* Key, char*& CValue);
    vSDK_Layer_GetLayerPropertyByKey vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPropertyByKey>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, Key, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPropertyExist(Board _Board, const char* _LayerName, const char* _Key, bool &_IfExist);
int vSDK::vSDK_Layer_GetLayerPropertyExist(void* Board, const char* LayerName, const char* Key, bool& IfExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPropertyExist)(void* Board, const char* LayerName, const char* Key, bool& IfExist);
    vSDK_Layer_GetLayerPropertyExist vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPropertyExist>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPropertyExist"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key, IfExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddLayerProperty(Board _Board, char* _LayerName, char* _Key, char* _Value);
int vSDK::vSDK_Layer_AddLayerProperty(void* Board, const char* LayerName, const char* Key, const char* Value)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddLayerProperty)(void* Board, const char* LayerName, const char* Key, const char* Value);
    vSDK_Layer_AddLayerProperty vSDK_function= reinterpret_cast<vSDK_Layer_AddLayerProperty>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddLayerProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key, Value);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_DeleteLayerProperty(Board _Board, char* _LayerName, char* _Key);
int vSDK::vSDK_Layer_DeleteLayerProperty(void* Board, const char* LayerName, const char* Key)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DeleteLayerProperty)(void* Board, const char* LayerName, const char* Key);
    vSDK_Layer_DeleteLayerProperty vSDK_function= reinterpret_cast<vSDK_Layer_DeleteLayerProperty>(G_PcbBaseDllLib->resolve("vSDK_Layer_DeleteLayerProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerName, Key);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerBound(Layer _Layer, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
int vSDK::vSDK_Layer_GetLayerBound(void* Layer, double& DMinX, double& DMinY, double& DMaxX, double& DMaxY, bool& BBoundExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerBound)(void* Layer, double& DMinX, double& DMinY, double& DMaxX, double& DMaxY, bool& BBoundExist);
    vSDK_Layer_GetLayerBound vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerBound>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerBound"));
    if(vSDK_function)
    {
        result = vSDK_function(Layer, DMinX, DMinY, DMaxX, DMaxY, BBoundExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDCodeTableIndexByLayerId(Board _Board, const int _LayerID, int &_DCodeTableIndex);
int vSDK::vSDK_Layer_GetDCodeTableIndexByLayerId(void* Board, int LayerID, int& DCodeTableIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDCodeTableIndexByLayerId)(void* Board, int LayerID, int& DCodeTableIndex);
    vSDK_Layer_GetDCodeTableIndexByLayerId vSDK_function= reinterpret_cast<vSDK_Layer_GetDCodeTableIndexByLayerId>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetDCodeTableIndexByLayerId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, DCodeTableIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDcodeCountByLayerId(Board _Board, const int _LayerId, int &_DcodeCount, DcodeTable &_DcodeTable);
int vSDK::vSDK_Layer_GetDcodeCountByLayerId(void* Board, int LayerId, int& DcodeCount, void*& DcodeTable)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDcodeCountByLayerId)(void* Board, int LayerId, int& DcodeCount, void*& DcodeTable);
    vSDK_Layer_GetDcodeCountByLayerId vSDK_function= reinterpret_cast<vSDK_Layer_GetDcodeCountByLayerId>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetDcodeCountByLayerId"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, DcodeCount, DcodeTable);
    }
    return result;
}

 //只支持圆心为(0, 0)的圆形Dcode；用于圆头线获取线头DCode
// VSDK_EXPORT int vSDK_Layer_ByCircleSize_GetDCodeID(Board _Board, const int _LayerId, double _Size, int &_DcodeID);
int vSDK::vSDK_Layer_ByCircleSize_GetDCodeID(void* Board, int LayerId, double Size, int& DcodeID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ByCircleSize_GetDCodeID)(void* Board, int LayerId, double Size, int& DcodeID);
    vSDK_Layer_ByCircleSize_GetDCodeID vSDK_function= reinterpret_cast<vSDK_Layer_ByCircleSize_GetDCodeID>(G_PcbBaseDllLib->resolve("vSDK_Layer_ByCircleSize_GetDCodeID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, Size, DcodeID);
    }
    return result;
}

 //加载层，要获取层上object，已经加载了层
// VSDK_EXPORT int vSDK_Layer_LoadLayerByLayerID(Board _Board, const int _LayerID);
int vSDK::vSDK_Layer_LoadLayerByLayerID(void* Board, int LayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_LoadLayerByLayerID)(void* Board, int LayerID);
    vSDK_Layer_LoadLayerByLayerID vSDK_function= reinterpret_cast<vSDK_Layer_LoadLayerByLayerID>(G_PcbBaseDllLib->resolve("vSDK_Layer_LoadLayerByLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID);
    }
    return result;
}

 //获取层图形的范围，前提已经加载了层
// VSDK_EXPORT int vSDK_Layer_GetLayerBoundByLayerID(Board _Board, int LayerId, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
int vSDK::vSDK_Layer_GetLayerBoundByLayerID(void* Board, int LayerId, double& DMinX, double& DMinY, double& DMaxX, double& DMaxY, bool& BBoundExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerBoundByLayerID)(void* Board, int LayerId, double& DMinX, double& DMinY, double& DMaxX, double& DMaxY, bool& BBoundExist);
    vSDK_Layer_GetLayerBoundByLayerID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerBoundByLayerID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerBoundByLayerID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, DMinX, DMinY, DMaxX, DMaxY, BBoundExist);
    }
    return result;
}

 //获取层上对象数量
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectCount(Board _Board, int _LayerID, int &_iObjectCount);
int vSDK::vSDK_Layer_GetLayerObjectCount(void* Board, int LayerID, int& IObjectCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectCount)(void* Board, int LayerID, int& IObjectCount);
    vSDK_Layer_GetLayerObjectCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectCount);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object的Positive（true：正片，false：负片）
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectPositive(Board _Board, int _LayerID, int _iObjectIndex, bool &_Positive);
int vSDK::vSDK_Layer_GetLayerObjectPositive(void* Board, int LayerID, int IObjectIndex, bool& Positive)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectPositive)(void* Board, int LayerID, int IObjectIndex, bool& Positive);
    vSDK_Layer_GetLayerObjectPositive vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectPositive>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectPositive"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Positive);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object的图形类型；1：Pad，2：Line，3：ARC，4：Polygon或嵌套Polygons, 5:两点线段，11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectType(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeType);
int vSDK::vSDK_Layer_GetLayerObjectType(void* Board, int LayerID, int IObjectIndex, int& IShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectType)(void* Board, int LayerID, int IObjectIndex, int& IShapeType);
    vSDK_Layer_GetLayerObjectType vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectType>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectType"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IShapeType);
    }
    return result;
}

 //获取序号对应的Object的DCodeIndex
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDCodeIndex(Board _Board, int _LayerID, int _iObjectIndex, int &_DCodeIndex);
int vSDK::vSDK_Layer_GetLayerObjectDCodeIndex(void* Board, int LayerID, int IObjectIndex, int& DCodeIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDCodeIndex)(void* Board, int LayerID, int IObjectIndex, int& DCodeIndex);
    vSDK_Layer_GetLayerObjectDCodeIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDCodeIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectDCodeIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DCodeIndex);
    }
    return result;
}

 //获取序号对应的Object的基本参数信息
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfos(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum);
int vSDK::vSDK_Layer_GetLayerObjectInfos(void* Board, int LayerID, int IObjectIndex, int& IObjFeatureType, void* Type, void* TypeNum, void* TypeStr, void* TypeStrNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectInfos)(void* Board, int LayerID, int IObjectIndex, int& IObjFeatureType, void* Type, void* TypeNum, void* TypeStr, void* TypeStrNum);
    vSDK_Layer_GetLayerObjectInfos vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectInfos>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectInfos"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IObjFeatureType, Type, TypeNum, TypeStr, TypeStrNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfosEx(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum, int* codeID, char* &SymbolName_Buffer, int buffer_size, double &Symbol_size_w, double &Symbol_size_h, double &Symbol_Angle, int* Symbol_Mir, int* positive_or_negativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CW_Or_CCW, double &DX, double &DY);
int vSDK::vSDK_Layer_GetLayerObjectInfosEx(void* Board, int LayerID, int IObjectIndex, int& IObjFeatureType, void* Type, void* TypeNum, void* TypeStr, void* TypeStrNum, void* CodeID, char*& SymbolNameBuffer, int Buffersize, double& Symbolsizew, double& Symbolsizeh, double& SymbolAngle, void* SymbolMir, void* Positiveornegativet, double& X, double& Y, double& Xs, double& Ys, double& Xe, double& Ye, double& Xc, double& Yc, void* CWOrCCW, double& DX, double& DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectInfosEx)(void* Board, int LayerID, int IObjectIndex, int& IObjFeatureType, void* Type, void* TypeNum, void* TypeStr, void* TypeStrNum, void* CodeID, char*& SymbolNameBuffer, int Buffersize, double& Symbolsizew, double& Symbolsizeh, double& SymbolAngle, void* SymbolMir, void* Positiveornegativet, double& X, double& Y, double& Xs, double& Ys, double& Xe, double& Ye, double& Xc, double& Yc, void* CWOrCCW, double& DX, double& DY);
    vSDK_Layer_GetLayerObjectInfosEx vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectInfosEx>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectInfosEx"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IObjFeatureType, Type, TypeNum, TypeStr, TypeStrNum, CodeID, SymbolNameBuffer, Buffersize, Symbolsizew, Symbolsizeh, SymbolAngle, SymbolMir, Positiveornegativet, X, Y, Xs, Ys, Xe, Ye, Xc, Yc, CWOrCCW, DX, DY);
    }
    return result;
}

 //循环_iObjectCount，获取序号对应的Object形状数（嵌套多边形和Dcode有嵌套形状时，_iShapeCount > 1）
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeCount(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeCount);
int vSDK::vSDK_Layer_GetLayerObjectShapeCount(void* Board, int LayerID, int IObjectIndex, int& IShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectShapeCount)(void* Board, int LayerID, int IObjectIndex, int& IShapeCount);
    vSDK_Layer_GetLayerObjectShapeCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IShapeCount);
    }
    return result;
}

 //循环_iObjectCount和二级循环_iShapeCount，获取序号对应的Object的第几个图形Shape
 //Shape* &_Shape使用完需vSDK_Shape_DestroyShape
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeByIndex(Board _Board, int _LayerID, int _iObjectIndex, int _iShapeIndex, int &_Mirror, double &_Angle, int &_DcodeId, Shape* &_Shape);
int vSDK::vSDK_Layer_GetLayerObjectShapeByIndex(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, int& Mirror, double& Angle, int& DcodeId, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectShapeByIndex)(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, int& Mirror, double& Angle, int& DcodeId, void*& Shape);
    vSDK_Layer_GetLayerObjectShapeByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, IShapeIndex, Mirror, Angle, DcodeId, Shape);
    }
    return result;
}

 //加Object，根据Dcode
// VSDK_EXPORT int vSDK_Layer_AddShapeByDcode(Board _Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByDcode(void* Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByDcode)(void* Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int& LayerObjectId);
    vSDK_Layer_AddShapeByDcode vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByDcode>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeByDcode"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Mirror, Angle, DcodeId, PositiveNegative, X, Y, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByLine(Board _Board, int LayerId, int NetID, Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByLine(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByLine)(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId);
    vSDK_Layer_AddShapeByLine vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByLine>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Shape, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByArc(Board _Board, int LayerId, int NetID, Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByArc(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByArc)(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId);
    vSDK_Layer_AddShapeByArc vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByArc>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, Shape, LayerObjectId);
    }
    return result;
}

 //有嵌套多边形时，需调用Start，End
// VSDK_EXPORT int vSDK_Layer_AddShapeGroupPolygonsStart(Board _Board, int LayerId, int NetID, bool PositiveNegative, void* &_GroupPolygons, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeGroupPolygonsStart(void* Board, int LayerId, int NetID, bool PositiveNegative, void*& GroupPolygons, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeGroupPolygonsStart)(void* Board, int LayerId, int NetID, bool PositiveNegative, void*& GroupPolygons, int& LayerObjectId);
    vSDK_Layer_AddShapeGroupPolygonsStart vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeGroupPolygonsStart>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeGroupPolygonsStart"));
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
    vSDK_Layer_AddShapeGroupPolygonsEnd vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeGroupPolygonsEnd>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeGroupPolygonsEnd"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, GroupPolygons);
    }
    return result;
}

 //如无嵌套，void* _GroupPolygons传nullptr
// VSDK_EXPORT int vSDK_Layer_AddShapeByPolygon(Board _Board, int LayerId, int NetID, void* _GroupPolygons, Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByPolygon(void* Board, int LayerId, int NetID, void* GroupPolygons, void* Shape, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByPolygon)(void* Board, int LayerId, int NetID, void* GroupPolygons, void* Shape, int& LayerObjectId);
    vSDK_Layer_AddShapeByPolygon vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByPolygon>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, NetID, GroupPolygons, Shape, LayerObjectId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_AddShapeByContinuousLine(Board _Board, int LayerId, int NetID, Shape* _Shape, int &LayerObjectId);
int vSDK::vSDK_Layer_AddShapeByContinuousLine(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddShapeByContinuousLine)(void* Board, int LayerId, int NetID, void* Shape, int& LayerObjectId);
    vSDK_Layer_AddShapeByContinuousLine vSDK_function= reinterpret_cast<vSDK_Layer_AddShapeByContinuousLine>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddShapeByContinuousLine"));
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
int vSDK::vSDK_Layer_AddText(void* Board, int LayerID, const char* SText, double DX, double DY, int IAlignment, double DAngle, int IMirror, int ITrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, const char* SFont, double DFontHeight, double DFontWidth, double DFontGap, int IFontType, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddText)(void* Board, int LayerID, const char* SText, double DX, double DY, int IAlignment, double DAngle, int IMirror, int ITrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, const char* SFont, double DFontHeight, double DFontWidth, double DFontGap, int IFontType, int& LayerObjectId);
    vSDK_Layer_AddText vSDK_function= reinterpret_cast<vSDK_Layer_AddText>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddText"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, SText, DX, DY, IAlignment, DAngle, IMirror, ITrend, TextWMin, TextWMax, TextHMin, TextHMax, SFont, DFontHeight, DFontWidth, DFontGap, IFontType, LayerObjectId);
    }
    return result;
}

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetObject_Text(Board _Board, const int layerid, const int objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType);
int vSDK::vSDK_Layer_GetObject_Text(void* Board, int Layerid, int Objid, char*& SText, double& DX, double& DY, int& IAlignment, double& DAngle, int& IMirror, int& ITrend, double& TextWMin, double& TextWMax, double& TextHMin, double& TextHMax, char*& SFont, double& DFontHeight, double& DFontWidth, double& DFontGap, int& IFontType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetObject_Text)(void* Board, int Layerid, int Objid, char*& SText, double& DX, double& DY, int& IAlignment, double& DAngle, int& IMirror, int& ITrend, double& TextWMin, double& TextWMax, double& TextHMin, double& TextHMax, char*& SFont, double& DFontHeight, double& DFontWidth, double& DFontGap, int& IFontType);
    vSDK_Layer_GetObject_Text vSDK_function= reinterpret_cast<vSDK_Layer_GetObject_Text>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetObject_Text"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Layerid, Objid, SText, DX, DY, IAlignment, DAngle, IMirror, ITrend, TextWMin, TextWMax, TextHMin, TextHMax, SFont, DFontHeight, DFontWidth, DFontGap, IFontType);
    }
    return result;
}

 //const char* _sImageName复制图片的新名称，添加之前需Copy原始图片文件到当前的PCB目录下
 //const char* _sImageOriginalFullPath原始图片文件的全路径，作为描述信息保存
 //double dImageWidth, //图片显示宽度
 //double dImageHeight, //图片显示高度
// VSDK_EXPORT int vSDK_Layer_AddObjectImage(Board _Board, int layerID, const char* _sImageName, const char* _sImageOriginalFullPath, double dX, double dY,int iAlignment,double dAngle,int iMirror, double dImageWidth, double dImageHeight, int iImageType, int &LayerObjectId);
int vSDK::vSDK_Layer_AddObjectImage(void* Board, int LayerID, const char* SImageName, const char* SImageOriginalFullPath, double DX, double DY, int IAlignment, double DAngle, int IMirror, double DImageWidth, double DImageHeight, int IImageType, int& LayerObjectId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_AddObjectImage)(void* Board, int LayerID, const char* SImageName, const char* SImageOriginalFullPath, double DX, double DY, int IAlignment, double DAngle, int IMirror, double DImageWidth, double DImageHeight, int IImageType, int& LayerObjectId);
    vSDK_Layer_AddObjectImage vSDK_function= reinterpret_cast<vSDK_Layer_AddObjectImage>(G_PcbBaseDllLib->resolve("vSDK_Layer_AddObjectImage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, SImageName, SImageOriginalFullPath, DX, DY, IAlignment, DAngle, IMirror, DImageWidth, DImageHeight, IImageType, LayerObjectId);
    }
    return result;
}

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
// VSDK_EXPORT int vSDK_Layer_GetObject_Image(Board _Board, const int layerid, const int objid, char* &_cImageName, char* &_cImageOriginalFullPath, double &dX, double &dY,int &iAlignment,double &dAngle,int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType);
int vSDK::vSDK_Layer_GetObject_Image(void* Board, int Layerid, int Objid, char*& CImageName, char*& CImageOriginalFullPath, double& DX, double& DY, int& IAlignment, double& DAngle, int& IMirror, double& DImageWidth, double& DImageHeight, int& IImageType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetObject_Image)(void* Board, int Layerid, int Objid, char*& CImageName, char*& CImageOriginalFullPath, double& DX, double& DY, int& IAlignment, double& DAngle, int& IMirror, double& DImageWidth, double& DImageHeight, int& IImageType);
    vSDK_Layer_GetObject_Image vSDK_function= reinterpret_cast<vSDK_Layer_GetObject_Image>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetObject_Image"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Layerid, Objid, CImageName, CImageOriginalFullPath, DX, DY, IAlignment, DAngle, IMirror, DImageWidth, DImageHeight, IImageType);
    }
    return result;
}

 //----------------------------------------
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, const int _iValue);
int vSDK::vSDK_Layer_SetLayerObjectTypeValue(void* Board, int LayerId, int LayerObjectId, int Type, int IValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectTypeValue)(void* Board, int LayerId, int LayerObjectId, int Type, int IValue);
    vSDK_Layer_SetLayerObjectTypeValue vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectTypeValue>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectTypeValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Type, IValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, int &_iValue);
int vSDK::vSDK_Layer_GetLayerObjectTypeValue(void* Board, int LayerId, int LayerObjectId, int Type, int& IValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectTypeValue)(void* Board, int LayerId, int LayerObjectId, int Type, int& IValue);
    vSDK_Layer_GetLayerObjectTypeValue vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectTypeValue>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectTypeValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Type, IValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeID(Board _Board, int LayerId, const int LayerObjectId, int &_DcodeID, bool &_DcodeExist);
int vSDK::vSDK_Layer_GetLayerObjectDcodeID(void* Board, int LayerId, int LayerObjectId, int& DcodeID, bool& DcodeExist)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDcodeID)(void* Board, int LayerId, int LayerObjectId, int& DcodeID, bool& DcodeExist);
    vSDK_Layer_GetLayerObjectDcodeID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDcodeID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectDcodeID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, DcodeID, DcodeExist);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, const int NetID);
int vSDK::vSDK_Layer_SetLayerObjectNetID(void* Board, int LayerId, int LayerObjectId, int NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectNetID)(void* Board, int LayerId, int LayerObjectId, int NetID);
    vSDK_Layer_SetLayerObjectNetID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectNetID>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, int &NetID);
int vSDK::vSDK_Layer_GetLayerObjectNetID(void* Board, int LayerId, int LayerObjectId, int& NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectNetID)(void* Board, int LayerId, int LayerObjectId, int& NetID);
    vSDK_Layer_GetLayerObjectNetID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectNetID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, const int PartID);
int vSDK::vSDK_Layer_SetLayerPadPartID(void* Board, int LayerId, int LayerObjectId, int PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPartID)(void* Board, int LayerId, int LayerObjectId, int PartID);
    vSDK_Layer_SetLayerPadPartID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPartID>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, int &PartID);
int vSDK::vSDK_Layer_GetLayerPadPartID(void* Board, int LayerId, int LayerObjectId, int& PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPartID)(void* Board, int LayerId, int LayerObjectId, int& PartID);
    vSDK_Layer_GetLayerPadPartID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPartID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, const int PinID);
int vSDK::vSDK_Layer_SetLayerPadPinID(void* Board, int LayerId, int LayerObjectId, int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPinID)(void* Board, int LayerId, int LayerObjectId, int PinID);
    vSDK_Layer_SetLayerPadPinID vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPinID>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, int &PinID);
int vSDK::vSDK_Layer_GetLayerPadPinID(void* Board, int LayerId, int LayerObjectId, int& PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPinID)(void* Board, int LayerId, int LayerObjectId, int& PinID);
    vSDK_Layer_GetLayerPadPinID vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPinID>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, PinID);
    }
    return result;
}

 //SMD 1:NO,2:YES,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, const int SMD);
int vSDK::vSDK_Layer_SetLayerPadSMD(void* Board, int LayerId, int LayerObjectId, int SMD)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadSMD)(void* Board, int LayerId, int LayerObjectId, int SMD);
    vSDK_Layer_SetLayerPadSMD vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadSMD>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadSMD"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, SMD);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, int &SMD);
int vSDK::vSDK_Layer_GetLayerPadSMD(void* Board, int LayerId, int LayerObjectId, int& SMD)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadSMD)(void* Board, int LayerId, int LayerObjectId, int& SMD);
    vSDK_Layer_GetLayerPadSMD vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadSMD>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadSMD"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, SMD);
    }
    return result;
}

 //PLATED 1:NO,2:YES,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, const int Plated);
int vSDK::vSDK_Layer_SetLayerPadPlated(void* Board, int LayerId, int LayerObjectId, int Plated)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadPlated)(void* Board, int LayerId, int LayerObjectId, int Plated);
    vSDK_Layer_SetLayerPadPlated vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadPlated>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadPlated"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Plated);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, int &Plated);
int vSDK::vSDK_Layer_GetLayerPadPlated(void* Board, int LayerId, int LayerObjectId, int& Plated)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadPlated)(void* Board, int LayerId, int LayerObjectId, int& Plated);
    vSDK_Layer_GetLayerPadPlated vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadPlated>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadPlated"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Plated);
    }
    return result;
}

 //USAGE 1:PIN,2:VIA,4:NONE
// VSDK_EXPORT int vSDK_Layer_SetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, const int Usage);
int vSDK::vSDK_Layer_SetLayerPadUsage(void* Board, int LayerId, int LayerObjectId, int Usage)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadUsage)(void* Board, int LayerId, int LayerObjectId, int Usage);
    vSDK_Layer_SetLayerPadUsage vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadUsage>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadUsage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Usage);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, int &Usage);
int vSDK::vSDK_Layer_GetLayerPadUsage(void* Board, int LayerId, int LayerObjectId, int& Usage)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadUsage)(void* Board, int LayerId, int LayerObjectId, int& Usage);
    vSDK_Layer_GetLayerPadUsage vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadUsage>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadUsage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Usage);
    }
    return result;
}

 //Testpoint 1:NO,2:YES
// VSDK_EXPORT int vSDK_Layer_SetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, const int Testpoint);
int vSDK::vSDK_Layer_SetLayerPadTestpoint(void* Board, int LayerId, int LayerObjectId, int Testpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadTestpoint)(void* Board, int LayerId, int LayerObjectId, int Testpoint);
    vSDK_Layer_SetLayerPadTestpoint vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadTestpoint>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadTestpoint"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Testpoint);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, int &Testpoint);
int vSDK::vSDK_Layer_GetLayerPadTestpoint(void* Board, int LayerId, int LayerObjectId, int& Testpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadTestpoint)(void* Board, int LayerId, int LayerObjectId, int& Testpoint);
    vSDK_Layer_GetLayerPadTestpoint vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadTestpoint>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadTestpoint"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Testpoint);
    }
    return result;
}

 //Fiducial 1:NO,2:YES
// VSDK_EXPORT int vSDK_Layer_SetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, const int Fiducial);
int vSDK::vSDK_Layer_SetLayerPadFiducial(void* Board, int LayerId, int LayerObjectId, int Fiducial)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerPadFiducial)(void* Board, int LayerId, int LayerObjectId, int Fiducial);
    vSDK_Layer_SetLayerPadFiducial vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerPadFiducial>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerPadFiducial"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Fiducial);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, int &Fiducial);
int vSDK::vSDK_Layer_GetLayerPadFiducial(void* Board, int LayerId, int LayerObjectId, int& Fiducial)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerPadFiducial)(void* Board, int LayerId, int LayerObjectId, int& Fiducial);
    vSDK_Layer_GetLayerPadFiducial vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerPadFiducial>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerPadFiducial"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, Fiducial);
    }
    return result;
}

 //----------------------------------------
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Layer_SetLayerObjectExtendedParameter(void* Board, int LayerId, int LayerObjectId, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectExtendedParameter)(void* Board, int LayerId, int LayerObjectId, const char* CKey, const char* CValue);
    vSDK_Layer_SetLayerObjectExtendedParameter vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectExtendedParameter>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectExtendedParameter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Layer_GetLayerObjectExtendedParameter(void* Board, int LayerId, int LayerObjectId, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectExtendedParameter)(void* Board, int LayerId, int LayerObjectId, const char* CKey, char*& CValue);
    vSDK_Layer_GetLayerObjectExtendedParameter vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectExtendedParameter>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectExtendedParameter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, LayerObjectId, CKey, CValue);
    }
    return result;
}

 //Object的编辑
 //非焊盘Line修改坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectLinePosition(Board _Board, int LayerID, int iObjectIndex,double StartX,double StartY,double EndX,double EndY);
int vSDK::vSDK_Layer_SetLayerObjectLinePosition(void* Board, int LayerID, int IObjectIndex, double StartX, double StartY, double EndX, double EndY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectLinePosition)(void* Board, int LayerID, int IObjectIndex, double StartX, double StartY, double EndX, double EndY);
    vSDK_Layer_SetLayerObjectLinePosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectLinePosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectLinePosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, StartX, StartY, EndX, EndY);
    }
    return result;
}

 //非焊盘Line修改线宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectLineWidth(Board _Board, int LayerID, int iObjectIndex,double LineWidth);
int vSDK::vSDK_Layer_SetLayerObjectLineWidth(void* Board, int LayerID, int IObjectIndex, double LineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectLineWidth)(void* Board, int LayerID, int IObjectIndex, double LineWidth);
    vSDK_Layer_SetLayerObjectLineWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectLineWidth>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectLineWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, LineWidth);
    }
    return result;
}

 //非焊盘ARC修改坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcPosition(Board _Board, int LayerID, int iObjectIndex,double CenterX,double CenterY,double Radius,double StartAngle,double AngleRotate);
int vSDK::vSDK_Layer_SetLayerObjectArcPosition(void* Board, int LayerID, int IObjectIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectArcPosition)(void* Board, int LayerID, int IObjectIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate);
    vSDK_Layer_SetLayerObjectArcPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectArcPosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectArcPosition"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, CenterX, CenterY, Radius, StartAngle, AngleRotate);
    }
    return result;
}

 //非焊盘ARC修改宽
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcWidth(Board _Board, int LayerID, int iObjectIndex,double Width);
int vSDK::vSDK_Layer_SetLayerObjectArcWidth(void* Board, int LayerID, int IObjectIndex, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectArcWidth)(void* Board, int LayerID, int IObjectIndex, double Width);
    vSDK_Layer_SetLayerObjectArcWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectArcWidth>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectArcWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Width);
    }
    return result;
}

 //非焊盘Polygon修改图形
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPolygon(Board _Board, int LayerID, int iObjectIndex,Shape* _Shape);
int vSDK::vSDK_Layer_SetLayerObjectPolygon(void* Board, int LayerID, int IObjectIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPolygon)(void* Board, int LayerID, int IObjectIndex, void* Shape);
    vSDK_Layer_SetLayerObjectPolygon vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPolygon>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, Shape);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodes(Board _Board, int LayerId, int iObjectIndex, int &_Num);//根据层对象Id获取对象Dcode List
// VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeShapeCount(Board _Board, int LayerId, int iObjectIndex, int &_iShapeCount);
int vSDK::vSDK_Layer_GetLayerObjectDcodeShapeCount(void* Board, int LayerId, int IObjectIndex, int& IShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectDcodeShapeCount)(void* Board, int LayerId, int IObjectIndex, int& IShapeCount);
    vSDK_Layer_GetLayerObjectDcodeShapeCount vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectDcodeShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectDcodeShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerId, IObjectIndex, IShapeCount);
    }
    return result;
}

 //修改组合图形坐标
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPosition(Board _Board, int LayerID, int iObjectIndex, double _X, double _Y);
int vSDK::vSDK_Layer_SetLayerObjectPadPosition(void* Board, int LayerID, int IObjectIndex, double X, double Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadPosition)(void* Board, int LayerID, int IObjectIndex, double X, double Y);
    vSDK_Layer_SetLayerObjectPadPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadPosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadPosition"));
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
    vSDK_Layer_SetLayerObjectPadCircleRadius vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadCircleRadius>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadCircleRadius"));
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
    vSDK_Layer_SetLayerObjectPadRectangle vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadRectangle>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadRectangle"));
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
    vSDK_Layer_SetLayerObjectPadLinePosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadLinePosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadLinePosition"));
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
    vSDK_Layer_SetLayerObjectPadLineWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadLineWidth>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadLineWidth"));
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
    vSDK_Layer_SetLayerObjectPadArcPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcPosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcPosition"));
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
    vSDK_Layer_SetLayerObjectPadArcThreeDropPosition vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcThreeDropPosition>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcThreeDropPosition"));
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
    vSDK_Layer_SetLayerObjectPadArcWidth vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadArcWidth>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadArcWidth"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Width);
    }
    return result;
}

 //焊盘类型多边形修改
// VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPolygon(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, Shape* _Shape);
int vSDK::vSDK_Layer_SetLayerObjectPadPolygon(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetLayerObjectPadPolygon)(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, void* Shape);
    vSDK_Layer_SetLayerObjectPadPolygon vSDK_function= reinterpret_cast<vSDK_Layer_SetLayerObjectPadPolygon>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetLayerObjectPadPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, IObjectIndex, DcodesIndex, Shape);
    }
    return result;
}

 //删除,镜像旋转移动
// VSDK_EXPORT int vSDK_Layer_Create_DeleteOrOffsetData(void* &_VYPCB_LayerObjs);
int vSDK::vSDK_Layer_Create_DeleteOrOffsetData(void*& VYPCBLayerObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_Create_DeleteOrOffsetData)(void*& VYPCBLayerObjs);
    vSDK_Layer_Create_DeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_Create_DeleteOrOffsetData>(G_PcbBaseDllLib->resolve("vSDK_Layer_Create_DeleteOrOffsetData"));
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
    vSDK_Layer_Destroy_DeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_Destroy_DeleteOrOffsetData>(G_PcbBaseDllLib->resolve("vSDK_Layer_Destroy_DeleteOrOffsetData"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetDeleteOrOffsetData(void* _VYPCB_LayerObjs, const int _iLayerID, int* _objids, const int _obj_num);
int vSDK::vSDK_Layer_SetDeleteOrOffsetData(void* VYPCBLayerObjs, int ILayerID, void* Objids, int Objnum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetDeleteOrOffsetData)(void* VYPCBLayerObjs, int ILayerID, void* Objids, int Objnum);
    vSDK_Layer_SetDeleteOrOffsetData vSDK_function= reinterpret_cast<vSDK_Layer_SetDeleteOrOffsetData>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetDeleteOrOffsetData"));
    if(vSDK_function)
    {
        result = vSDK_function(VYPCBLayerObjs, ILayerID, Objids, Objnum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetDeleteOrOffsetData_Count(void* _VYPCB_LayerObjs, int &_LayerObjs_num);
int vSDK::vSDK_Layer_GetDeleteOrOffsetData_Count(void* VYPCBLayerObjs, int& LayerObjsnum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetDeleteOrOffsetData_Count)(void* VYPCBLayerObjs, int& LayerObjsnum);
    vSDK_Layer_GetDeleteOrOffsetData_Count vSDK_function= reinterpret_cast<vSDK_Layer_GetDeleteOrOffsetData_Count>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetDeleteOrOffsetData_Count"));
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
int vSDK::vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(void* Board, int IModeType, void* SelectLayersobjs, int ISelectLayersobjsNum, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer)(void* Board, int IModeType, void* SelectLayersobjs, int ISelectLayersobjsNum, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer vSDK_function= reinterpret_cast<vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer>(G_PcbBaseDllLib->resolve("vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IModeType, SelectLayersobjs, ISelectLayersobjsNum, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //整层偏移
// VSDK_EXPORT int vSDK_Layer_OffsetLayer(Board* _Board, const int _LayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_OffsetLayer(void* Board, int LayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_OffsetLayer)(void* Board, int LayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_OffsetLayer vSDK_function= reinterpret_cast<vSDK_Layer_OffsetLayer>(G_PcbBaseDllLib->resolve("vSDK_Layer_OffsetLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, LayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //--------------------------------------------------------------
 //创建多边形选择范围，用层上指定的object作为选择范围的存储仓库
// VSDK_EXPORT int vSDK_Layer_CreatePolygonSelObjs(void* &_PolygonSelObjs);
int vSDK::vSDK_Layer_CreatePolygonSelObjs(void*& PolygonSelObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreatePolygonSelObjs)(void*& PolygonSelObjs);
    vSDK_Layer_CreatePolygonSelObjs vSDK_function= reinterpret_cast<vSDK_Layer_CreatePolygonSelObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_CreatePolygonSelObjs"));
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
    vSDK_Layer_DestroyPolygonSelObjs vSDK_function= reinterpret_cast<vSDK_Layer_DestroyPolygonSelObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_DestroyPolygonSelObjs"));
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
    vSDK_Layer_SetPolygonSelObjs_ObjData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_ObjData>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_ObjData"));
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
    vSDK_Layer_SetPolygonSelObjs_RoundData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_RoundData>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_RoundData"));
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
    vSDK_Layer_SetPolygonSelObjs_PolygonData vSDK_function= reinterpret_cast<vSDK_Layer_SetPolygonSelObjs_PolygonData>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetPolygonSelObjs_PolygonData"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, Points, ICount);
    }
    return result;
}

 //选择范围存储仓库中数据数量
// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsCount(void* _PolygonSelObjs, int &_Count);
int vSDK::vSDK_Layer_GetPolygonSelObjsCount(void* PolygonSelObjs, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjsCount)(void* PolygonSelObjs, int& Count);
    vSDK_Layer_GetPolygonSelObjsCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjsCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPolygonSelObjsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, Count);
    }
    return result;
}

 //根据序号获取对应的数据类型，1：Object；2：Round；3：Polygon
// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iType);
int vSDK::vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* PolygonSelObjs, int IIndex, int& IType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjsTypeByIndex)(void* PolygonSelObjs, int IIndex, int& IType);
    vSDK_Layer_GetPolygonSelObjsTypeByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjsTypeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPolygonSelObjsTypeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, IType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
int vSDK::vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* PolygonSelObjs, int IIndex, int& ILayerID, int& IObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex)(void* PolygonSelObjs, int IIndex, int& ILayerID, int& IObjID);
    vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, ILayerID, IObjID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* _PolygonSelObjs, const int _iIndex, double &_dX, double &_dY, double &_dDia);
int vSDK::vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* PolygonSelObjs, int IIndex, double& DX, double& DY, double& DDia)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex)(void* PolygonSelObjs, int IIndex, double& DX, double& DY, double& DDia);
    vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, DX, DY, DDia);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* _PolygonSelObjs, const int _iIndex, void* &_Points, int &_iCount);
int vSDK::vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* PolygonSelObjs, int IIndex, void*& Points, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex)(void* PolygonSelObjs, int IIndex, void*& Points, int& ICount);
    vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PolygonSelObjs, IIndex, Points, ICount);
    }
    return result;
}

 //创建选中层上的Object数据的存储仓库
// VSDK_EXPORT int vSDK_Layer_CreateSelectObjs(void* &_SelectObjs);
int vSDK::vSDK_Layer_CreateSelectObjs(void*& SelectObjs)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreateSelectObjs)(void*& SelectObjs);
    vSDK_Layer_CreateSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_CreateSelectObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_CreateSelectObjs"));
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
    vSDK_Layer_DestroySelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_DestroySelectObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_DestroySelectObjs"));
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
    vSDK_Layer_SetSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_SetSelectObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetSelectObjs"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, ILayerID, IObjID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetSelectObjsCount(void* _SelectObjs, int &_Count);
int vSDK::vSDK_Layer_GetSelectObjsCount(void* SelectObjs, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetSelectObjsCount)(void* SelectObjs, int& Count);
    vSDK_Layer_GetSelectObjsCount vSDK_function= reinterpret_cast<vSDK_Layer_GetSelectObjsCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetSelectObjsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetSelectObjByIndex(void* _SelectObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
int vSDK::vSDK_Layer_GetSelectObjByIndex(void* SelectObjs, int IIndex, int& ILayerID, int& IObjID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetSelectObjByIndex)(void* SelectObjs, int IIndex, int& ILayerID, int& IObjID);
    vSDK_Layer_GetSelectObjByIndex vSDK_function= reinterpret_cast<vSDK_Layer_GetSelectObjByIndex>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetSelectObjByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(SelectObjs, IIndex, ILayerID, IObjID);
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
int vSDK::vSDK_Layer_PointOrRect_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int Type, double X, double Y, double RectMaxX, double RectMaxY, void* SelectObjs, int& SelectObjsCount, double& SelRecCx, double& SelRecCy, double& SelRecW, double& SelRecH)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PointOrRect_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int Type, double X, double Y, double RectMaxX, double RectMaxY, void* SelectObjs, int& SelectObjsCount, double& SelRecCx, double& SelRecCy, double& SelRecW, double& SelRecH);
    vSDK_Layer_PointOrRect_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_PointOrRect_SelectInLayers>(G_PcbBaseDllLib->resolve("vSDK_Layer_PointOrRect_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, Type, X, Y, RectMaxX, RectMaxY, SelectObjs, SelectObjsCount, SelRecCx, SelRecCy, SelRecW, SelRecH);
    }
    return result;
}

 //基本运用，选中Profile层内的object
 //int selectType, //3: All; 其他：Pad
// VSDK_EXPORT int vSDK_Layer_LayerRange_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, const int _LayerID, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_LayerRange_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int LayerID, void* SelectObjs, int& SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_LayerRange_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int LayerID, void* SelectObjs, int& SelectObjsCount);
    vSDK_Layer_LayerRange_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_LayerRange_SelectInLayers>(G_PcbBaseDllLib->resolve("vSDK_Layer_LayerRange_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, LayerID, SelectObjs, SelectObjsCount);
    }
    return result;
}

 //根据范围在指定的层上筛选
// VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_PolygonSelObjs_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, void* PolygonSelObjs, int PolygonSelObjsCount, void* SelectObjs, int& SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PolygonSelObjs_SelectInLayers)(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, void* PolygonSelObjs, int PolygonSelObjsCount, void* SelectObjs, int& SelectObjsCount);
    vSDK_Layer_PolygonSelObjs_SelectInLayers vSDK_function= reinterpret_cast<vSDK_Layer_PolygonSelObjs_SelectInLayers>(G_PcbBaseDllLib->resolve("vSDK_Layer_PolygonSelObjs_SelectInLayers"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, SelLayerIDs, SelLayerIDCount, SelectType, PolygonSelObjs, PolygonSelObjsCount, SelectObjs, SelectObjsCount);
    }
    return result;
}

 //在已知的object数据集合中再根据范围筛选
// VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_InSelectObjs(Board _Board, void* _Sel_Objs, int _Sel_Count, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
int vSDK::vSDK_Layer_PolygonSelObjs_InSelectObjs(void* Board, void* SelObjs, int SelCount, int SelectType, void* PolygonSelObjs, int PolygonSelObjsCount, void* SelectObjs, int& SelectObjsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_PolygonSelObjs_InSelectObjs)(void* Board, void* SelObjs, int SelCount, int SelectType, void* PolygonSelObjs, int PolygonSelObjsCount, void* SelectObjs, int& SelectObjsCount);
    vSDK_Layer_PolygonSelObjs_InSelectObjs vSDK_function= reinterpret_cast<vSDK_Layer_PolygonSelObjs_InSelectObjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_PolygonSelObjs_InSelectObjs"));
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
    vSDK_Layer_InitLayerDoUndo vSDK_function= reinterpret_cast<vSDK_Layer_InitLayerDoUndo>(G_PcbBaseDllLib->resolve("vSDK_Layer_InitLayerDoUndo"));
    if(vSDK_function)
    {
        result = vSDK_function(Board);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_ExecuteLayer_do(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_ExecuteLayer_do(void* Board, int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExecuteLayer_do)(void* Board, int ILayerID);
    vSDK_Layer_ExecuteLayer_do vSDK_function= reinterpret_cast<vSDK_Layer_ExecuteLayer_do>(G_PcbBaseDllLib->resolve("vSDK_Layer_ExecuteLayer_do"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_ExecuteLayer_undo(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_ExecuteLayer_undo(void* Board, int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ExecuteLayer_undo)(void* Board, int ILayerID);
    vSDK_Layer_ExecuteLayer_undo vSDK_function= reinterpret_cast<vSDK_Layer_ExecuteLayer_undo>(G_PcbBaseDllLib->resolve("vSDK_Layer_ExecuteLayer_undo"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_CanExecuteundoCount(Board _Board, int &_iCount);
int vSDK::vSDK_Layer_CanExecuteundoCount(void* Board, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CanExecuteundoCount)(void* Board, int& ICount);
    vSDK_Layer_CanExecuteundoCount vSDK_function= reinterpret_cast<vSDK_Layer_CanExecuteundoCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_CanExecuteundoCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ICount);
    }
    return result;
}

 //刷新层上object的面积
// VSDK_EXPORT int vSDK_Layer_RefreshLayerObjsArea(Board _Board, const int _iLayerID);
int vSDK::vSDK_Layer_RefreshLayerObjsArea(void* Board, int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_RefreshLayerObjsArea)(void* Board, int ILayerID);
    vSDK_Layer_RefreshLayerObjsArea vSDK_function= reinterpret_cast<vSDK_Layer_RefreshLayerObjsArea>(G_PcbBaseDllLib->resolve("vSDK_Layer_RefreshLayerObjsArea"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ILayerID);
    }
    return result;
}

 //创建object变化替换数据存储仓库
// VSDK_EXPORT int vSDK_Layer_CreatePCBChangeObjectShapeDatas(void* &_PCBChangeObjectShapeDatas);
int vSDK::vSDK_Layer_CreatePCBChangeObjectShapeDatas(void*& PCBChangeObjectShapeDatas)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CreatePCBChangeObjectShapeDatas)(void*& PCBChangeObjectShapeDatas);
    vSDK_Layer_CreatePCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_CreatePCBChangeObjectShapeDatas>(G_PcbBaseDllLib->resolve("vSDK_Layer_CreatePCBChangeObjectShapeDatas"));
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
    vSDK_Layer_DestroyPCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_DestroyPCBChangeObjectShapeDatas>(G_PcbBaseDllLib->resolve("vSDK_Layer_DestroyPCBChangeObjectShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_SetPCBChangeObjectShapeDatas(void* _PCBChangeObjectShapeDatas, const int _iObjID, Shape* _Shape);
int vSDK::vSDK_Layer_SetPCBChangeObjectShapeDatas(void* PCBChangeObjectShapeDatas, int IObjID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_SetPCBChangeObjectShapeDatas)(void* PCBChangeObjectShapeDatas, int IObjID, void* Shape);
    vSDK_Layer_SetPCBChangeObjectShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_SetPCBChangeObjectShapeDatas>(G_PcbBaseDllLib->resolve("vSDK_Layer_SetPCBChangeObjectShapeDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas, IObjID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* _PCBChangeObjectShapeDatas, int &_Count);
int vSDK::vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* PCBChangeObjectShapeDatas, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetPCBChangeObjectShapeDatasCount)(void* PCBChangeObjectShapeDatas, int& Count);
    vSDK_Layer_GetPCBChangeObjectShapeDatasCount vSDK_function= reinterpret_cast<vSDK_Layer_GetPCBChangeObjectShapeDatasCount>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetPCBChangeObjectShapeDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PCBChangeObjectShapeDatas, Count);
    }
    return result;
}

 //自动避让，裁剪后object的替换
// VSDK_EXPORT int vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(Board _Board, const int _LayerID, void* _PCBChangeObjectShapeDatas, const int _iChangeObjectShapeDatasNum);
int vSDK::vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(void* Board, int LayerID, void* PCBChangeObjectShapeDatas, int IChangeObjectShapeDatasNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_ChangeLayerSelectobjsByShapeDatas)(void* Board, int LayerID, void* PCBChangeObjectShapeDatas, int IChangeObjectShapeDatasNum);
    vSDK_Layer_ChangeLayerSelectobjsByShapeDatas vSDK_function= reinterpret_cast<vSDK_Layer_ChangeLayerSelectobjsByShapeDatas>(G_PcbBaseDllLib->resolve("vSDK_Layer_ChangeLayerSelectobjsByShapeDatas"));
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
    vSDK_Layer_CopyLayerAllobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyLayerAllobjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_CopyLayerAllobjs"));
    if(vSDK_function)
    {
        result = vSDK_function(FromBoard, FromLayerid, ToBoard, ToLayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

 //复制层上选中的objects到指定层
// VSDK_EXPORT int vSDK_Layer_CopyLayerSelectobjs(Board _FromBoard, int _FromLayerid, int* Selectobjs, int iSelectobjsNum, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
int vSDK::vSDK_Layer_CopyLayerSelectobjs(void* FromBoard, int FromLayerid, void* Selectobjs, int ISelectobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CopyLayerSelectobjs)(void* FromBoard, int FromLayerid, void* Selectobjs, int ISelectobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_CopyLayerSelectobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyLayerSelectobjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_CopyLayerSelectobjs"));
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
int vSDK::vSDK_Layer_CopyMultipleLayerSelectobjs(int IModeType, void* FromBoard, void* SelectLayersobjs, int ISelectLayersobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_CopyMultipleLayerSelectobjs)(int IModeType, void* FromBoard, void* SelectLayersobjs, int ISelectLayersobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);
    vSDK_Layer_CopyMultipleLayerSelectobjs vSDK_function= reinterpret_cast<vSDK_Layer_CopyMultipleLayerSelectobjs>(G_PcbBaseDllLib->resolve("vSDK_Layer_CopyMultipleLayerSelectobjs"));
    if(vSDK_function)
    {
        result = vSDK_function(IModeType, FromBoard, SelectLayersobjs, ISelectLayersobjsNum, ToBoard, ToLayerID, Ox, Oy, MirrorX, MirrorY, RotateAngle, OffsetX, OffsetY);
    }
    return result;
}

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
    vSDK_LayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_LayerShape_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetLayerName(LayerShape _LayerShape, char* &LayerName);
int vSDK::vSDK_LayerShape_GetLayerName(void* LayerShape, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetLayerName)(void* LayerShape, char*& LayerName);
    vSDK_LayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_LayerShape_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_AddShape(Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, LayerShape &_LayerShape);
int vSDK::vSDK_LayerShape_AddShape(void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_AddShape)(void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset, void*& LayerShape);
    vSDK_LayerShape_AddShape vSDK_function= reinterpret_cast<vSDK_LayerShape_AddShape>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, LayerShape);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_LayerShape_GetShapeExposure(LayerShape _LayerShape, bool &PositiveNegative);
int vSDK::vSDK_LayerShape_GetShapeExposure(void* LayerShape, bool& PositiveNegative)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeExposure)(void* LayerShape, bool& PositiveNegative);
    vSDK_LayerShape_GetShapeExposure vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeExposure>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_GetShapeExposure"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, PositiveNegative);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetShapeCount(LayerShape _LayerShape, int &_ShapeCount);
int vSDK::vSDK_LayerShape_GetShapeCount(void* LayerShape, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeCount)(void* LayerShape, int& ShapeCount);
    vSDK_LayerShape_GetShapeCount vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeCount>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_LayerShape_GetShapeByIndex(LayerShape _LayerShape, int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, Shape* &_Shape);
int vSDK::vSDK_LayerShape_GetShapeByIndex(void* LayerShape, int Index, double& XOrigin, double& YOrigin, int& Mirror, double& Angle, double& XOffset, double& YOffset, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LayerShape_GetShapeByIndex)(void* LayerShape, int Index, double& XOrigin, double& YOrigin, int& Mirror, double& Angle, double& XOffset, double& YOffset, void*& Shape);
    vSDK_LayerShape_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_LayerShape_GetShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_LayerShape_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(LayerShape, Index, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Shape);
    }
    return result;
}

 //检查单个License号使用
// VSDK_EXPORT int vSDK_License_CheckIdentity(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckIdentity(int ILicenseCode, char*& CRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckIdentity)(int ILicenseCode, char*& CRetStr);
    vSDK_License_CheckIdentity vSDK_function= reinterpret_cast<vSDK_License_CheckIdentity>(G_PcbBaseDllLib->resolve("vSDK_License_CheckIdentity"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, CRetStr);
    }
    return result;
}

 //软件启动时，调用
// VSDK_EXPORT int vSDK_License_CheckSoftStart(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckSoftStart(int ILicenseCode, char*& CRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckSoftStart)(int ILicenseCode, char*& CRetStr);
    vSDK_License_CheckSoftStart vSDK_function= reinterpret_cast<vSDK_License_CheckSoftStart>(G_PcbBaseDllLib->resolve("vSDK_License_CheckSoftStart"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, CRetStr);
    }
    return result;
}

 //软件主程序每隔3分钟握手时，调用
// VSDK_EXPORT int vSDK_License_CheckDogAndLicense(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_CheckDogAndLicense(int ILicenseCode, char*& CRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_CheckDogAndLicense)(int ILicenseCode, char*& CRetStr);
    vSDK_License_CheckDogAndLicense vSDK_function= reinterpret_cast<vSDK_License_CheckDogAndLicense>(G_PcbBaseDllLib->resolve("vSDK_License_CheckDogAndLicense"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, CRetStr);
    }
    return result;
}

 //软件退出时，调用
// VSDK_EXPORT int vSDK_License_ExitSystem(int _iLicenseCode, char* &_cRet_Str);
int vSDK::vSDK_License_ExitSystem(int ILicenseCode, char*& CRetStr)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_License_ExitSystem)(int ILicenseCode, char*& CRetStr);
    vSDK_License_ExitSystem vSDK_function= reinterpret_cast<vSDK_License_ExitSystem>(G_PcbBaseDllLib->resolve("vSDK_License_ExitSystem"));
    if(vSDK_function)
    {
        result = vSDK_function(ILicenseCode, CRetStr);
    }
    return result;
}

//Mark相关
 //设置Mark的MarkName
// VSDK_EXPORT int vSDK_Mark_SetMarkName(Mark _Mark, const char* _MarkName);
int vSDK::vSDK_Mark_SetMarkName(void* Mark, const char* MarkName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkName)(void* Mark, const char* MarkName);
    vSDK_Mark_SetMarkName vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkName>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetMarkName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkName);
    }
    return result;
}

 //获取Mark的MarkName
// VSDK_EXPORT int vSDK_Mark_GetMarkName(Mark _Mark, char* &_MarkName);
int vSDK::vSDK_Mark_GetMarkName(void* Mark, char*& MarkName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkName)(void* Mark, char*& MarkName);
    vSDK_Mark_GetMarkName vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkName>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkID(Mark _Mark, const int _MarkID);
int vSDK::vSDK_Mark_SetMarkID(void* Mark, int MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkID)(void* Mark, int MarkID);
    vSDK_Mark_SetMarkID vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkID>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetMarkID"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkID(Mark _Mark, int &_MarkID);
int vSDK::vSDK_Mark_GetMarkID(void* Mark, int& MarkID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkID)(void* Mark, int& MarkID);
    vSDK_Mark_GetMarkID vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkID>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkID"));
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
    vSDK_Mark_SetLayerName vSDK_function= reinterpret_cast<vSDK_Mark_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetLayerName(Mark _Mark, char* &LayerName);
int vSDK::vSDK_Mark_GetLayerName(void* Mark, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetLayerName)(void* Mark, char*& LayerName);
    vSDK_Mark_GetLayerName vSDK_function= reinterpret_cast<vSDK_Mark_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkPos(Mark _Mark, const double _MarkPosX, const double _MarkPosY);
int vSDK::vSDK_Mark_SetMarkPos(void* Mark, double MarkPosX, double MarkPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkPos)(void* Mark, double MarkPosX, double MarkPosY);
    vSDK_Mark_SetMarkPos vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkPos>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetMarkPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkPosX, MarkPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkPos(Mark _Mark, double &_MarkPosX, double &_MarkPosY);
int vSDK::vSDK_Mark_GetMarkPos(void* Mark, double& MarkPosX, double& MarkPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkPos)(void* Mark, double& MarkPosX, double& MarkPosY);
    vSDK_Mark_GetMarkPos vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkPos>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkPosX, MarkPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkAngle(Mark _Mark, const double _MarkAngle);
int vSDK::vSDK_Mark_SetMarkAngle(void* Mark, double MarkAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkAngle)(void* Mark, double MarkAngle);
    vSDK_Mark_SetMarkAngle vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkAngle>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetMarkAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkAngle(Mark _Mark, double &_MarkAngle);
int vSDK::vSDK_Mark_GetMarkAngle(void* Mark, double& MarkAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkAngle)(void* Mark, double& MarkAngle);
    vSDK_Mark_GetMarkAngle vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkAngle>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_SetMarkSize(Mark _Mark, const double _MarkSize);
int vSDK::vSDK_Mark_SetMarkSize(void* Mark, double MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_SetMarkSize)(void* Mark, double MarkSize);
    vSDK_Mark_SetMarkSize vSDK_function= reinterpret_cast<vSDK_Mark_SetMarkSize>(G_PcbBaseDllLib->resolve("vSDK_Mark_SetMarkSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkSize);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkSize(Mark _Mark, double &_MarkSize);
int vSDK::vSDK_Mark_GetMarkSize(void* Mark, double& MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkSize)(void* Mark, double& MarkSize);
    vSDK_Mark_GetMarkSize vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkSize>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkSize"));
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
    vSDK_Mark_AddProperty vSDK_function= reinterpret_cast<vSDK_Mark_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Mark_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_FindPropertyVal(Mark _Mark, const char* ckey, char* &cvalue);
int vSDK::vSDK_Mark_FindPropertyVal(void* Mark, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_FindPropertyVal)(void* Mark, const char* Ckey, char*& Cvalue);
    vSDK_Mark_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Mark_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Mark_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetPropertyCount(Mark _Mark, int &_PropertyCount);
int vSDK::vSDK_Mark_GetPropertyCount(void* Mark, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetPropertyCount)(void* Mark, int& PropertyCount);
    vSDK_Mark_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Mark_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetPropertyByIndex(Mark _Mark, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Mark_GetPropertyByIndex(void* Mark, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetPropertyByIndex)(void* Mark, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Mark_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Mark_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Index, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetShapeType(Mark _Mark, int &_ShapeType);
int vSDK::vSDK_Mark_GetShapeType(void* Mark, int& ShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetShapeType)(void* Mark, int& ShapeType);
    vSDK_Mark_GetShapeType vSDK_function= reinterpret_cast<vSDK_Mark_GetShapeType>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetShapeType"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, ShapeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetShapeSize(Mark _Mark, double &_Size);
int vSDK::vSDK_Mark_GetShapeSize(void* Mark, double& Size)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetShapeSize)(void* Mark, double& Size);
    vSDK_Mark_GetShapeSize vSDK_function= reinterpret_cast<vSDK_Mark_GetShapeSize>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetShapeSize"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Size);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_AddShape(Mark _Mark, Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset);
int vSDK::vSDK_Mark_AddShape(void* Mark, void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_AddShape)(void* Mark, void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset);
    vSDK_Mark_AddShape vSDK_function= reinterpret_cast<vSDK_Mark_AddShape>(G_PcbBaseDllLib->resolve("vSDK_Mark_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Mark_GetMarkData(Mark _Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize);
int vSDK::vSDK_Mark_GetMarkData(void* Mark, int& MarkID, char*& MarkName, char*& LayerName, double& MarkPosX, double& MarkPosY, double& MarkAngle, double& MarkSize)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Mark_GetMarkData)(void* Mark, int& MarkID, char*& MarkName, char*& LayerName, double& MarkPosX, double& MarkPosY, double& MarkAngle, double& MarkSize);
    vSDK_Mark_GetMarkData vSDK_function= reinterpret_cast<vSDK_Mark_GetMarkData>(G_PcbBaseDllLib->resolve("vSDK_Mark_GetMarkData"));
    if(vSDK_function)
    {
        result = vSDK_function(Mark, MarkID, MarkName, LayerName, MarkPosX, MarkPosY, MarkAngle, MarkSize);
    }
    return result;
}

//存储计算距离结果的结构
 //加入的数据请先转为统一单位为mm
 //创建数据运算数据存储仓库，注意：void* &_ShapeConter，使用完需用vSDK_Delete_ShapeConter释放
// VSDK_EXPORT int vSDK_CreateShapeConter(void* &_ShapeConter);
int vSDK::vSDK_CreateShapeConter(void*& ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CreateShapeConter)(void*& ShapeConter);
    vSDK_CreateShapeConter vSDK_function= reinterpret_cast<vSDK_CreateShapeConter>(G_PcbBaseDllLib->resolve("vSDK_CreateShapeConter"));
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
    vSDK_Clear_ShapeConter vSDK_function= reinterpret_cast<vSDK_Clear_ShapeConter>(G_PcbBaseDllLib->resolve("vSDK_Clear_ShapeConter"));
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
    vSDK_Delete_ShapeConter vSDK_function= reinterpret_cast<vSDK_Delete_ShapeConter>(G_PcbBaseDllLib->resolve("vSDK_Delete_ShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter);
    }
    return result;
}

 //向数据存储仓库中加入圆形图形，_iID：为编号，计算后返回对应的编号
// VSDK_EXPORT int vSDK_ShapeConter_AddRound(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Diameter);
int vSDK::vSDK_ShapeConter_AddRound(void* ShapeConter, int IID, double Dcx, double Dcy, double Diameter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddRound)(void* ShapeConter, int IID, double Dcx, double Dcy, double Diameter);
    vSDK_ShapeConter_AddRound vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddRound>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_AddRound"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Dcx, Dcy, Diameter);
    }
    return result;
}

 //向数据存储仓库中加入矩形图形
// VSDK_EXPORT int vSDK_ShapeConter_AddRectangle(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Length, double _Width);
int vSDK::vSDK_ShapeConter_AddRectangle(void* ShapeConter, int IID, double Dcx, double Dcy, double Length, double Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddRectangle)(void* ShapeConter, int IID, double Dcx, double Dcy, double Length, double Width);
    vSDK_ShapeConter_AddRectangle vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddRectangle>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_AddRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Dcx, Dcy, Length, Width);
    }
    return result;
}

 //向数据存储仓库中加入两点线段
// VSDK_EXPORT int vSDK_ShapeConter_AddLine(void* _ShapeConter, const int _iID, double StartX, double StartY, double EndX, double EndY, double LineWidth);
int vSDK::vSDK_ShapeConter_AddLine(void* ShapeConter, int IID, double StartX, double StartY, double EndX, double EndY, double LineWidth)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddLine)(void* ShapeConter, int IID, double StartX, double StartY, double EndX, double EndY, double LineWidth);
    vSDK_ShapeConter_AddLine vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddLine>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_AddLine"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, StartX, StartY, EndX, EndY, LineWidth);
    }
    return result;
}

 //向数据存储仓库中加入多边形, void* _Points来自于int vSDK_Shape_CreatePoints(void* &_Points)
// VSDK_EXPORT int vSDK_ShapeConter_AddPolygon(void* _ShapeConter, const int _iID, void* _Points, int _iCount);
int vSDK::vSDK_ShapeConter_AddPolygon(void* ShapeConter, int IID, void* Points, int ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddPolygon)(void* ShapeConter, int IID, void* Points, int ICount);
    vSDK_ShapeConter_AddPolygon vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddPolygon>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_AddPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IID, Points, ICount);
    }
    return result;
}

 //向数据存储仓库中加入图形
// VSDK_EXPORT int vSDK_ShapeConter_AddShape(void* _ShapeConter, const int _iID, Shape* _Shape);
int vSDK::vSDK_ShapeConter_AddShape(void* ShapeConter, int IID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_AddShape)(void* ShapeConter, int IID, void* Shape);
    vSDK_ShapeConter_AddShape vSDK_function= reinterpret_cast<vSDK_ShapeConter_AddShape>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_AddShape"));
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
int vSDK::vSDK_Layer_GetLayerObjectToShapeConter(void* Board, int IMode, int ICurData, int IlayerID, int Iobjid, int Subindex, void* ShapeConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Layer_GetLayerObjectToShapeConter)(void* Board, int IMode, int ICurData, int IlayerID, int Iobjid, int Subindex, void* ShapeConter);
    vSDK_Layer_GetLayerObjectToShapeConter vSDK_function= reinterpret_cast<vSDK_Layer_GetLayerObjectToShapeConter>(G_PcbBaseDllLib->resolve("vSDK_Layer_GetLayerObjectToShapeConter"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IMode, ICurData, IlayerID, Iobjid, Subindex, ShapeConter);
    }
    return result;
}

 //----------------------
 //获取数据存储仓库中图形数量
// VSDK_EXPORT int vSDK_ShapeConter_GetShapeCount(void* _ShapeConter, int &_ShapeCount);
int vSDK::vSDK_ShapeConter_GetShapeCount(void* ShapeConter, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetShapeCount)(void* ShapeConter, int& ShapeCount);
    vSDK_ShapeConter_GetShapeCount vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetShapeCount>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ShapeCount);
    }
    return result;
}

 //注意：Shape* &_Shape使用完需释放
// VSDK_EXPORT int vSDK_ShapeConter_GetShapeByIndex(void* _ShapeConter, const int _iIndex, Shape* &_Shape);
int vSDK::vSDK_ShapeConter_GetShapeByIndex(void* ShapeConter, int IIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetShapeByIndex)(void* ShapeConter, int IIndex, void*& Shape);
    vSDK_ShapeConter_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, IIndex, Shape);
    }
    return result;
}

 //----------------------
 //创建记录计算结果数组
// VSDK_EXPORT int vSDK_Create_CALC_OBJTOOBJ_DIS_List(void* &_OBJTOOBJ_DIS_List);
int vSDK::vSDK_Create_CALC_OBJTOOBJ_DIS_List(void*& OBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_OBJTOOBJ_DIS_List)(void*& OBJTOOBJDISList);
    vSDK_Create_CALC_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_OBJTOOBJ_DIS_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_OBJTOOBJ_DIS_List"));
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
    vSDK_Delete_CALC_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_OBJTOOBJ_DIS_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(OBJTOOBJDISList);
    }
    return result;
}

 //根据下标获取数组中各个值
// VSDK_EXPORT int vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* _OBJTOOBJ_DIS_List, const int _iIndex, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
int vSDK::vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* OBJTOOBJDISList, int IIndex, int& Aobj, double& Axmindis, double& Aymindis, int& Bobj, double& Bxmindis, double& Bymindis, double& Dis)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex)(void* OBJTOOBJDISList, int IIndex, int& Aobj, double& Axmindis, double& Aymindis, int& Bobj, double& Bxmindis, double& Bymindis, double& Dis);
    vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex vSDK_function= reinterpret_cast<vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex>(G_PcbBaseDllLib->resolve("vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(OBJTOOBJDISList, IIndex, Aobj, Axmindis, Aymindis, Bobj, Bxmindis, Bymindis, Dis);
    }
    return result;
}

 //计算距离，返回满足的（_dMin <= value < _dMax）
 //CALC_OBJTOOBJ_DIS：返回的结构aobj，bobj为加入图形的编号，不是同一个图形请编不同的号
// VSDK_EXPORT int vSDK_ShapeConter_GetDistance(void* _Shape1Conter, void* _Shape2Conter, double _dMin, double _dMax, void* _OBJTOOBJ_DIS_List, int &_Num);
int vSDK::vSDK_ShapeConter_GetDistance(void* Shape1Conter, void* Shape2Conter, double DMin, double DMax, void* OBJTOOBJDISList, int& Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetDistance)(void* Shape1Conter, void* Shape2Conter, double DMin, double DMax, void* OBJTOOBJDISList, int& Num);
    vSDK_ShapeConter_GetDistance vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetDistance>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetDistance"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, DMin, DMax, OBJTOOBJDISList, Num);
    }
    return result;
}

 //计算碰撞
// VSDK_EXPORT int vSDK_ShapeConter_GetTouch(void* _Shape1Conter, void* _Shape2Conter, void* _OBJTOOBJ_DIS_List, int &_Num);
int vSDK::vSDK_ShapeConter_GetTouch(void* Shape1Conter, void* Shape2Conter, void* OBJTOOBJDISList, int& Num)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetTouch)(void* Shape1Conter, void* Shape2Conter, void* OBJTOOBJDISList, int& Num);
    vSDK_ShapeConter_GetTouch vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetTouch>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetTouch"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape1Conter, Shape2Conter, OBJTOOBJDISList, Num);
    }
    return result;
}

 //两组图形求交集,c=a^b，
// VSDK_EXPORT int vSDK_ShapeConter_GetIntersection(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
int vSDK::vSDK_ShapeConter_GetIntersection(void* Shape1Conter, void* Shape2Conter, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_GetIntersection)(void* Shape1Conter, void* Shape2Conter, void* ResultConter);
    vSDK_ShapeConter_GetIntersection vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetIntersection>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetIntersection"));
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
    vSDK_ShapeConter_GetXOR vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetXOR>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetXOR"));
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
    vSDK_ShapeConter_GetCUT vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetCUT>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetCUT"));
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
    vSDK_ShapeConter_Zoom vSDK_function= reinterpret_cast<vSDK_ShapeConter_Zoom>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_Zoom"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, ZoomR);
    }
    return result;
}

 //图形放大、缩小;_zoomR正值：放大，负值：缩小;_iJoinType(多边形倒角，1:圆角，2：直角，其他原始);_MiterLimit:倒角值
// VSDK_EXPORT int vSDK_ShapeConter_Zoom2(void* _ShapeConter, double _zoomR, const int _iJoinType, double _MiterLimit);
int vSDK::vSDK_ShapeConter_Zoom2(void* ShapeConter, double ZoomR, int IJoinType, double MiterLimit)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ShapeConter_Zoom2)(void* ShapeConter, double ZoomR, int IJoinType, double MiterLimit);
    vSDK_ShapeConter_Zoom2 vSDK_function= reinterpret_cast<vSDK_ShapeConter_Zoom2>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_Zoom2"));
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
    vSDK_ShapeConter_GetConour vSDK_function= reinterpret_cast<vSDK_ShapeConter_GetConour>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_GetConour"));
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
    vSDK_ShapeConter_ExportGerber vSDK_function= reinterpret_cast<vSDK_ShapeConter_ExportGerber>(G_PcbBaseDllLib->resolve("vSDK_ShapeConter_ExportGerber"));
    if(vSDK_function)
    {
        result = vSDK_function(ShapeConter, GerberFileName);
    }
    return result;
}

 //--------------------
 //创建运算前层属性设置数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYERPROPERTY_List(void* &_CALC_LAYERPROPERTY_List);
int vSDK::vSDK_Create_CALC_LAYERPROPERTY_List(void*& CALCLAYERPROPERTYList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYERPROPERTY_List)(void*& CALCLAYERPROPERTYList);
    vSDK_Create_CALC_LAYERPROPERTY_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYERPROPERTY_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_LAYERPROPERTY_List"));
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
    vSDK_Delete_CALC_LAYERPROPERTY_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYERPROPERTY_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_LAYERPROPERTY_List"));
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
    vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList);
    }
    return result;
}

 //运算前层属性设置数组中添加层ID及对应的属性
// VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_SetData(void* _CALC_LAYERPROPERTY_List, const int _iLayerID, const double _dLayerThickness, const int _positive_or_negativet);
int vSDK::vSDK_CALC_LAYERPROPERTY_List_SetData(void* CALCLAYERPROPERTYList, int ILayerID, double DLayerThickness, int Positiveornegativet)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYERPROPERTY_List_SetData)(void* CALCLAYERPROPERTYList, int ILayerID, double DLayerThickness, int Positiveornegativet);
    vSDK_CALC_LAYERPROPERTY_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_List_SetData>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYERPROPERTY_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList, ILayerID, DLayerThickness, Positiveornegativet);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_GetCount(void* _CALC_LAYERPROPERTY_List, int &_iCount);
int vSDK::vSDK_CALC_LAYERPROPERTY_List_GetCount(void* CALCLAYERPROPERTYList, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYERPROPERTY_List_GetCount)(void* CALCLAYERPROPERTYList, int& ICount);
    vSDK_CALC_LAYERPROPERTY_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_LAYERPROPERTY_List_GetCount>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYERPROPERTY_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERPROPERTYList, ICount);
    }
    return result;
}

 //给底层设置运算前层属性
// VSDK_EXPORT int vSDK_Board_PcbLayer_SetLayersPropertys(Board _Board, void* _CALC_LAYERPROPERTY_List, const int _LayerPropertyCount);
int vSDK::vSDK_Board_PcbLayer_SetLayersPropertys(void* Board, void* CALCLAYERPROPERTYList, int LayerPropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_SetLayersPropertys)(void* Board, void* CALCLAYERPROPERTYList, int LayerPropertyCount);
    vSDK_Board_PcbLayer_SetLayersPropertys vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_SetLayersPropertys>(G_PcbBaseDllLib->resolve("vSDK_Board_PcbLayer_SetLayersPropertys"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CALCLAYERPROPERTYList, LayerPropertyCount);
    }
    return result;
}

 //判断Profile是否封闭
// VSDK_EXPORT int vSDK_Board_PcbLayer_CheckProfile(Pcb _Pcb, Board _Board, const int _ProfileLayerID, int &_IsClose);
int vSDK::vSDK_Board_PcbLayer_CheckProfile(void* Pcb, void* Board, int ProfileLayerID, int& IsClose)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_CheckProfile)(void* Pcb, void* Board, int ProfileLayerID, int& IsClose);
    vSDK_Board_PcbLayer_CheckProfile vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_CheckProfile>(G_PcbBaseDllLib->resolve("vSDK_Board_PcbLayer_CheckProfile"));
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
int vSDK::vSDK_Contouring_ProfileLayer(void* Board, int ProfileLayerID, double DMinWidth, void* ResultConter)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Contouring_ProfileLayer)(void* Board, int ProfileLayerID, double DMinWidth, void* ResultConter);
    vSDK_Contouring_ProfileLayer vSDK_function= reinterpret_cast<vSDK_Contouring_ProfileLayer>(G_PcbBaseDllLib->resolve("vSDK_Contouring_ProfileLayer"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ProfileLayerID, DMinWidth, ResultConter);
    }
    return result;
}

 //--------------------
 //创建筛选objs所用层数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYER_List(void* &_CALC_LAYER_List);
int vSDK::vSDK_Create_CALC_LAYER_List(void*& CALCLAYERList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYER_List)(void*& CALCLAYERList);
    vSDK_Create_CALC_LAYER_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYER_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_LAYER_List"));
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
    vSDK_Delete_CALC_LAYER_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYER_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_LAYER_List"));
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
    vSDK_CALC_LAYER_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_ClearData>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYER_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList);
    }
    return result;
}

 //筛选objs所用层数组中添加层ID
// VSDK_EXPORT int vSDK_CALC_LAYER_List_SetData(void* _CALC_LAYER_List, const int _iLayerID);
int vSDK::vSDK_CALC_LAYER_List_SetData(void* CALCLAYERList, int ILayerID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_List_SetData)(void* CALCLAYERList, int ILayerID);
    vSDK_CALC_LAYER_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_SetData>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYER_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList, ILayerID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_LAYER_List_GetCount(void* _CALC_LAYER_List, int &_iCount);
int vSDK::vSDK_CALC_LAYER_List_GetCount(void* CALCLAYERList, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_List_GetCount)(void* CALCLAYERList, int& ICount);
    vSDK_CALC_LAYER_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_List_GetCount>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYER_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCLAYERList, ICount);
    }
    return result;
}

 //创建筛选objs所用PADTYPE数组
// VSDK_EXPORT int vSDK_Create_CALC_PADTYPE_List(void* &_CALC_PADTYPE_List);
int vSDK::vSDK_Create_CALC_PADTYPE_List(void*& CALCPADTYPEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PADTYPE_List)(void*& CALCPADTYPEList);
    vSDK_Create_CALC_PADTYPE_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PADTYPE_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_PADTYPE_List"));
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
    vSDK_Delete_CALC_PADTYPE_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PADTYPE_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_PADTYPE_List"));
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
    vSDK_CALC_PADTYPE_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_ClearData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PADTYPE_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList);
    }
    return result;
}

 //筛选objs所用PADTYPE数组中添加数据
// VSDK_EXPORT int vSDK_CALC_PADTYPE_List_SetData(void* _CALC_PADTYPE_List, const int _iType, const int _iValue);
int vSDK::vSDK_CALC_PADTYPE_List_SetData(void* CALCPADTYPEList, int IType, int IValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PADTYPE_List_SetData)(void* CALCPADTYPEList, int IType, int IValue);
    vSDK_CALC_PADTYPE_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_SetData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PADTYPE_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList, IType, IValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PADTYPE_List_GetCount(void* _CALC_PADTYPE_List, int &_iCount);
int vSDK::vSDK_CALC_PADTYPE_List_GetCount(void* CALCPADTYPEList, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PADTYPE_List_GetCount)(void* CALCPADTYPEList, int& ICount);
    vSDK_CALC_PADTYPE_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PADTYPE_List_GetCount>(G_PcbBaseDllLib->resolve("vSDK_CALC_PADTYPE_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPADTYPEList, ICount);
    }
    return result;
}

 //创建筛选objs所用扩展参数数组
// VSDK_EXPORT int vSDK_Create_CALC_PARAMVALUE_List(void* &_CALC_PARAMVALUE_List);
int vSDK::vSDK_Create_CALC_PARAMVALUE_List(void*& CALCPARAMVALUEList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PARAMVALUE_List)(void*& CALCPARAMVALUEList);
    vSDK_Create_CALC_PARAMVALUE_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PARAMVALUE_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_PARAMVALUE_List"));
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
    vSDK_Delete_CALC_PARAMVALUE_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PARAMVALUE_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_PARAMVALUE_List"));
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
    vSDK_CALC_PARAMVALUE_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_ClearData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PARAMVALUE_List_ClearData"));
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
    vSDK_CALC_PARAMVALUE_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_SetData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PARAMVALUE_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_GetCount(void* _CALC_PARAMVALUE_List, int &_iCount);
int vSDK::vSDK_CALC_PARAMVALUE_List_GetCount(void* CALCPARAMVALUEList, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PARAMVALUE_List_GetCount)(void* CALCPARAMVALUEList, int& ICount);
    vSDK_CALC_PARAMVALUE_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PARAMVALUE_List_GetCount>(G_PcbBaseDllLib->resolve("vSDK_CALC_PARAMVALUE_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARAMVALUEList, ICount);
    }
    return result;
}

 //创建筛选所用PART数组
// VSDK_EXPORT int vSDK_Create_CALC_PART_List(void* &_CALC_PART_List);
int vSDK::vSDK_Create_CALC_PART_List(void*& CALCPARTList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_PART_List)(void*& CALCPARTList);
    vSDK_Create_CALC_PART_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_PART_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_PART_List"));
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
    vSDK_Delete_CALC_PART_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_PART_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_PART_List"));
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
    vSDK_CALC_PART_List_ClearData vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_ClearData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PART_List_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList);
    }
    return result;
}

 //计算所用PART数组设置大小
// VSDK_EXPORT int vSDK_CALC_PART_List_SetMaxPartID(void* _CALC_PART_List, const int _iMaxPartID);
int vSDK::vSDK_CALC_PART_List_SetMaxPartID(void* CALCPARTList, int IMaxPartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_SetMaxPartID)(void* CALCPARTList, int IMaxPartID);
    vSDK_CALC_PART_List_SetMaxPartID vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_SetMaxPartID>(G_PcbBaseDllLib->resolve("vSDK_CALC_PART_List_SetMaxPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, IMaxPartID);
    }
    return result;
}

 //计算所用PART数组中添加数据
 //1、先申请vSDK_Create_CALC_PART_List；2、设置vSDK_CALC_PART_List_SetMaxPartID
// VSDK_EXPORT int vSDK_CALC_PART_List_SetData(void* _CALC_PART_List, const int _iPartID, const int _iPartSide, const char* _cPartName, const double _dPartX, const double _dPartY, const double _dPartAngle);
int vSDK::vSDK_CALC_PART_List_SetData(void* CALCPARTList, int IPartID, int IPartSide, const char* CPartName, double DPartX, double DPartY, double DPartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_SetData)(void* CALCPARTList, int IPartID, int IPartSide, const char* CPartName, double DPartX, double DPartY, double DPartAngle);
    vSDK_CALC_PART_List_SetData vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_SetData>(G_PcbBaseDllLib->resolve("vSDK_CALC_PART_List_SetData"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, IPartID, IPartSide, CPartName, DPartX, DPartY, DPartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CALC_PART_List_GetCount(void* _CALC_PART_List, int &_iCount);
int vSDK::vSDK_CALC_PART_List_GetCount(void* CALCPARTList, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_PART_List_GetCount)(void* CALCPARTList, int& ICount);
    vSDK_CALC_PART_List_GetCount vSDK_function= reinterpret_cast<vSDK_CALC_PART_List_GetCount>(G_PcbBaseDllLib->resolve("vSDK_CALC_PART_List_GetCount"));
    if(vSDK_function)
    {
        result = vSDK_function(CALCPARTList, ICount);
    }
    return result;
}

 //创建记录计算结果数组
// VSDK_EXPORT int vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void* &_LAYER_OBJTOOBJ_DIS_List);
int vSDK::vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void*& LAYEROBJTOOBJDISList)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List)(void*& LAYEROBJTOOBJDISList);
    vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List>(G_PcbBaseDllLib->resolve("vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List"));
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
    vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List vSDK_function= reinterpret_cast<vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List>(G_PcbBaseDllLib->resolve("vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List"));
    if(vSDK_function)
    {
        result = vSDK_function(LAYEROBJTOOBJDISList);
    }
    return result;
}

 //根据下标获取数组中各个值
// VSDK_EXPORT int vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* _LAYER_OBJTOOBJ_DIS_List, const int _iIndex, int &_alayerid, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_blayerid, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
int vSDK::vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* LAYEROBJTOOBJDISList, int IIndex, int& Alayerid, int& Aobj, double& Axmindis, double& Aymindis, int& Blayerid, int& Bobj, double& Bxmindis, double& Bymindis, double& Dis)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex)(void* LAYEROBJTOOBJDISList, int IIndex, int& Alayerid, int& Aobj, double& Axmindis, double& Aymindis, int& Blayerid, int& Bobj, double& Bxmindis, double& Bymindis, double& Dis);
    vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex vSDK_function= reinterpret_cast<vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex>(G_PcbBaseDllLib->resolve("vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(LAYEROBJTOOBJDISList, IIndex, Alayerid, Aobj, Axmindis, Aymindis, Blayerid, Bobj, Bxmindis, Bymindis, Dis);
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
int vSDK::vSDK_Board_PcbLayer_ObjtoObj_Distance(void* Board, int CheckType, void* CheckLayIDlistfrom, int CheckLayIDNumfrom, int CheckGroupfrom, void* PadTypefrom, int PadTypeNumfrom, void* Partidsfrom, int PartidsNumfrom, void* ObjextTypefrom, int ObjextTypeNumfrom, void* CheckLayIDlistto, int CheckLayIDNumto, int CheckGroupto, void* PadTypeto, int PadTypeNumto, void* Partidsto, int PartidsNumto, void* ObjextTypeto, int ObjextTypeNumto, double MinDis, double MaxDis, int CalcModal, void* Con1SelectObjNum, void* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, void* ResultNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_ObjtoObj_Distance)(void* Board, int CheckType, void* CheckLayIDlistfrom, int CheckLayIDNumfrom, int CheckGroupfrom, void* PadTypefrom, int PadTypeNumfrom, void* Partidsfrom, int PartidsNumfrom, void* ObjextTypefrom, int ObjextTypeNumfrom, void* CheckLayIDlistto, int CheckLayIDNumto, int CheckGroupto, void* PadTypeto, int PadTypeNumto, void* Partidsto, int PartidsNumto, void* ObjextTypeto, int ObjextTypeNumto, double MinDis, double MaxDis, int CalcModal, void* Con1SelectObjNum, void* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, void* ResultNum);
    vSDK_Board_PcbLayer_ObjtoObj_Distance vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_ObjtoObj_Distance>(G_PcbBaseDllLib->resolve("vSDK_Board_PcbLayer_ObjtoObj_Distance"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CheckType, CheckLayIDlistfrom, CheckLayIDNumfrom, CheckGroupfrom, PadTypefrom, PadTypeNumfrom, Partidsfrom, PartidsNumfrom, ObjextTypefrom, ObjextTypeNumfrom, CheckLayIDlistto, CheckLayIDNumto, CheckGroupto, PadTypeto, PadTypeNumto, Partidsto, PartidsNumto, ObjextTypeto, ObjextTypeNumto, MinDis, MaxDis, CalcModal, Con1SelectObjNum, Con2SelectObjNum, LAYEROBJTOOBJDISList, ResultNum);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(Board _Board, int checkType, const char* _cJsonStr, double minDis, double maxDis, int calcModal, int* _con1_SelectObjNum, int* _con2_SelectObjNum, void* _LAYER_OBJTOOBJ_DIS_List, int* _resultNum);
int vSDK::vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(void* Board, int CheckType, const char* CJsonStr, double MinDis, double MaxDis, int CalcModal, void* Con1SelectObjNum, void* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, void* ResultNum)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson)(void* Board, int CheckType, const char* CJsonStr, double MinDis, double MaxDis, int CalcModal, void* Con1SelectObjNum, void* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, void* ResultNum);
    vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson vSDK_function= reinterpret_cast<vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson>(G_PcbBaseDllLib->resolve("vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CheckType, CJsonStr, MinDis, MaxDis, CalcModal, Con1SelectObjNum, Con2SelectObjNum, LAYEROBJTOOBJDISList, ResultNum);
    }
    return result;
}

 //关联新BOM或MFGMPN_COMPONENT_PNDATAS_Get_PN_Count为0时，初始化数据结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_InitDatas(Pcb _Pcb);
int vSDK::vSDK_MFGMPN_COMPONENT_InitDatas(void* Pcb)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_InitDatas)(void* Pcb);
    vSDK_MFGMPN_COMPONENT_InitDatas vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_InitDatas>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_InitDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb);
    }
    return result;
}

 //获取物料关联实物数据存储结构中物料的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(void* Pcb, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count)(void* Pcb, int& ICount);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, ICount);
    }
    return result;
}

 //根据序号获取对应的物料结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PNDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(void* Pcb, int IIndex, void*& PNDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex)(void* Pcb, int IIndex, void*& PNDATA);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, PNDATA);
    }
    return result;
}

 //根据物料名称获取对应的物料结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(Pcb _Pcb, const char* _cPN_NAME, void* &_PNDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(void* Pcb, const char* CPNNAME, void*& PNDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName)(void* Pcb, const char* CPNNAME, void*& PNDATA);
    vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CPNNAME, PNDATA);
    }
    return result;
}

 //物料关联实物_COMP_INDEX，给物料设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* _BOMCOMP_PN_DATA, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* BOMCOMPPNDATA, int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX)(void* BOMCOMPPNDATA, int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX"));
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
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CCOMPNAME);
    }
    return result;
}

 //获取物料基本参数值，从初始化等来
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* _BOMCOMP_PN_DATA, int &_iISBOM, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* BOMCOMPPNDATA, int& IISBOM, char*& CPNNAME, char*& CMPNNAME, char*& CMFGNAME, char*& CDESC, int& COMPINDEX, char*& CCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor)(void* BOMCOMPPNDATA, int& IISBOM, char*& CPNNAME, char*& CMPNNAME, char*& CMFGNAME, char*& CDESC, int& COMPINDEX, char*& CCOMPNAME);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IISBOM, CPNNAME, CMPNNAME, CMFGNAME, CDESC, COMPINDEX, CCOMPNAME);
    }
    return result;
}

 //给物料关联实物数据设置参数（Key-Value）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* _BOMCOMP_PN_DATA, const char* _cKey, const char* _cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* BOMCOMPPNDATA, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property)(void* BOMCOMPPNDATA, const char* CKey, const char* CValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property"));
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
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* BOMCOMPPNDATA, int IIndex, char*& CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex)(void* BOMCOMPPNDATA, int IIndex, char*& CKey, char*& CValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* _BOMCOMP_PN_DATA, const char* _cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* BOMCOMPPNDATA, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey)(void* BOMCOMPPNDATA, const char* CKey, char*& CValue);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, CKey, CValue);
    }
    return result;
}

 //物料关联的替代料
 //获取主物料关联的替代料数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* BOMCOMPPNDATA, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count)(void* BOMCOMPPNDATA, int& ICount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, ICount);
    }
    return result;
}

 //根据序号获取对应的替代料结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, void* &_AltPN);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* BOMCOMPPNDATA, int IIndex, void*& AltPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex)(void* BOMCOMPPNDATA, int IIndex, void*& AltPN);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, AltPN);
    }
    return result;
}

 //给替代料设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* _BOMCOMP_AltPN, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* BOMCOMPAltPN, int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX)(void* BOMCOMPAltPN, int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX"));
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
    vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CCOMPNAME);
    }
    return result;
}

 //获取替代料基本参数值，从初始化等来
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* _BOMCOMP_AltPN, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* BOMCOMPAltPN, char*& CPNNAME, char*& CMPNNAME, char*& CMFGNAME, char*& CDESC, int& COMPINDEX, char*& CCOMPNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor)(void* BOMCOMPAltPN, char*& CPNNAME, char*& CMPNNAME, char*& CMFGNAME, char*& CDESC, int& COMPINDEX, char*& CCOMPNAME);
    vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPAltPN, CPNNAME, CMPNNAME, CMFGNAME, CDESC, COMPINDEX, CCOMPNAME);
    }
    return result;
}

 //物料关联的元件序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* BOMCOMPPNDATA, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count)(void* BOMCOMPPNDATA, int& ICount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, ICount);
    }
    return result;
}

 //int &_PartIndex为PARTDATA结构中的序号，vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, int &_PartIndex);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* BOMCOMPPNDATA, int IIndex, int& PartIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex)(void* BOMCOMPPNDATA, int IIndex, int& PartIndex);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, PartIndex);
    }
    return result;
}

 //物料关联的外形名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* BOMCOMPPNDATA, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count)(void* BOMCOMPPNDATA, int& ICount);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, ICount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cShapeName);
int vSDK::vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* BOMCOMPPNDATA, int IIndex, char*& CShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex)(void* BOMCOMPPNDATA, int IIndex, char*& CShapeName);
    vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPNDATA, IIndex, CShapeName);
    }
    return result;
}

 //--------
 //Part相关，偏移补偿都最终设置在元件上
 //获取关联实物结构中，元件的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PART_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PART_Count(void* Pcb, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PART_Count)(void* Pcb, int& ICount);
    vSDK_MFGMPN_COMPONENT_Get_PART_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PART_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PART_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, ICount);
    }
    return result;
}

 //根据序号获取对应的关联实物结构中元件结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PARTDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(void* Pcb, int IIndex, void*& PARTDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex)(void* Pcb, int IIndex, void*& PARTDATA);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, PARTDATA);
    }
    return result;
}

 //获取元件对应的元件编号和元件名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* _BOMCOMP_PART, int &PART_ID, char* &_cPART_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* BOMCOMPPART, int& PARTID, char*& CPARTNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor)(void* BOMCOMPPART, int& PARTID, char*& CPARTNAME);
    vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, PARTID, CPARTNAME);
    }
    return result;
}

 //给元件设置关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, const int _COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* BOMCOMPPART, int COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX)(void* BOMCOMPPART, int COMPINDEX);
    vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, COMPINDEX);
    }
    return result;
}

 //获取元件关联的实物序号
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, int &_COMP_INDEX);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* BOMCOMPPART, int& COMPINDEX)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX)(void* BOMCOMPPART, int& COMPINDEX);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, COMPINDEX);
    }
    return result;
}

 //给元件设置偏移量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* _BOMCOMP_PART, const double _OFFSET_X, const double _OFFSET_Y, const double _OFFSET_R);
int vSDK::vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* BOMCOMPPART, double OFFSETX, double OFFSETY, double OFFSETR)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset)(void* BOMCOMPPART, double OFFSETX, double OFFSETY, double OFFSETR);
    vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPPART, OFFSETX, OFFSETY, OFFSETR);
    }
    return result;
}

 //获取元件的偏移量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* _BOMCOMP_PART, double &_OFFSET_X, double &_OFFSET_Y, double &_OFFSET_R);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* BOMCOMPPART, double& OFFSETX, double& OFFSETY, double& OFFSETR)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset)(void* BOMCOMPPART, double& OFFSETX, double& OFFSETY, double& OFFSETR);
    vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset"));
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
int vSDK::vSDK_MFGMPN_COMPONENT_Add_MFG(void* Pcb, const char* CMFGNAME, void*& BOMCOMPMFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Add_MFG)(void* Pcb, const char* CMFGNAME, void*& BOMCOMPMFGDATA);
    vSDK_MFGMPN_COMPONENT_Add_MFG vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Add_MFG>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Add_MFG"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CMFGNAME, BOMCOMPMFGDATA);
    }
    return result;
}

 //获取物料关联实物数据存储结构中供应商的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFG_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFG_Count(void* Pcb, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFG_Count)(void* Pcb, int& ICount);
    vSDK_MFGMPN_COMPONENT_Get_MFG_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFG_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFG_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, ICount);
    }
    return result;
}

 //根据序号获取对应的供应商结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_MFGDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(void* Pcb, int IIndex, void*& MFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex)(void* Pcb, int IIndex, void*& MFGDATA);
    vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, MFGDATA);
    }
    return result;
}

 //根据供应商名称获取对应的供应商结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(Pcb _Pcb, const char* _cMFG_NAME, void* &_MFGDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(void* Pcb, const char* CMFGNAME, void*& MFGDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName)(void* Pcb, const char* CMFGNAME, void*& MFGDATA);
    vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName"));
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
    vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPMFGDATA, CALIASMFGNAME);
    }
    return result;
}

 //获取供应商对应的供应商名称和供应商别名
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* _BOMCOMP_MFG_DATA, int &_iMFG_ID, char* &_cMFG_NAME, char* &_cALIAS_MFG_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* BOMCOMPMFGDATA, int& IMFGID, char*& CMFGNAME, char*& CALIASMFGNAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor)(void* BOMCOMPMFGDATA, int& IMFGID, char*& CMFGNAME, char*& CALIASMFGNAME);
    vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPMFGDATA, IMFGID, CMFGNAME, CALIASMFGNAME);
    }
    return result;
}

 //--------
 //Component相关
 //根据实物名称向物料关联实物数据存储结构中添加生成一个实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Add_COMP(Pcb _Pcb, const char* _cCOMP_NAME, int &_COMP_INDEX, void* &_BOMCOMP_COMP_DATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Add_COMP(void* Pcb, const char* CCOMPNAME, int& COMPINDEX, void*& BOMCOMPCOMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Add_COMP)(void* Pcb, const char* CCOMPNAME, int& COMPINDEX, void*& BOMCOMPCOMPDATA);
    vSDK_MFGMPN_COMPONENT_Add_COMP vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Add_COMP>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Add_COMP"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CCOMPNAME, COMPINDEX, BOMCOMPCOMPDATA);
    }
    return result;
}

 //获取物料关联实物数据存储结构中实物的数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMP_Count(Pcb _Pcb, int &_iCount);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMP_Count(void* Pcb, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMP_Count)(void* Pcb, int& ICount);
    vSDK_MFGMPN_COMPONENT_Get_COMP_Count vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMP_Count>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMP_Count"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, ICount);
    }
    return result;
}

 //根据序号获取对应的实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_COMPDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(void* Pcb, int IIndex, void*& COMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex)(void* Pcb, int IIndex, void*& COMPDATA);
    vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, COMPDATA);
    }
    return result;
}

 //根据实物名称获取对应的实物结构
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(Pcb _Pcb, const char* _cCOMP_NAME, void* &_COMPDATA);
int vSDK::vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(void* Pcb, const char* CCOMPNAME, void*& COMPDATA)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName)(void* Pcb, const char* CCOMPNAME, void*& COMPDATA);
    vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, CCOMPNAME, COMPDATA);
    }
    return result;
}

 //给实物结构设置基本数据
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* _BOMCOMP_COMP_DATA, const char* _cPKG_AliasName, const int _PIN_COUNT, const double _PITCH, const double _PKG_LENGTH, const double _PKG_WIDTH, const double _PKG_HEIGHT);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* BOMCOMPCOMPDATA, const char* CPKGAliasName, int PINCOUNT, double PITCH, double PKGLENGTH, double PKGWIDTH, double PKGHEIGHT)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData)(void* BOMCOMPCOMPDATA, const char* CPKGAliasName, int PINCOUNT, double PITCH, double PKGLENGTH, double PKGWIDTH, double PKGHEIGHT);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CPKGAliasName, PINCOUNT, PITCH, PKGLENGTH, PKGWIDTH, PKGHEIGHT);
    }
    return result;
}

 //给实物结构设置COMPTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPTYPE_ID, const char* _cCOMPTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* BOMCOMPCOMPDATA, int COMPTYPEID, const char* CCOMPTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE)(void* BOMCOMPCOMPDATA, int COMPTYPEID, const char* CCOMPTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPTYPEID, CCOMPTYPENAME);
    }
    return result;
}

 //给实物结构设置COMPSUBTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPSUBTYPE_ID, const char* _cCOMPSUBTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* BOMCOMPCOMPDATA, int COMPSUBTYPEID, const char* CCOMPSUBTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE)(void* BOMCOMPCOMPDATA, int COMPSUBTYPEID, const char* CCOMPSUBTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE"));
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
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA"));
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
    vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CKey, CValue);
    }
    return result;
}

 //------
 //从实物结构获取基本数据
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* _BOMCOMP_COMP_DATA, char* &_cPKG_AliasName, int &_PIN_COUNT, double &_PITCH, double &_PKG_LENGTH, double &_PKG_WIDTH, double &_PKG_HEIGHT);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* BOMCOMPCOMPDATA, char*& CPKGAliasName, int& PINCOUNT, double& PITCH, double& PKGLENGTH, double& PKGWIDTH, double& PKGHEIGHT)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData)(void* BOMCOMPCOMPDATA, char*& CPKGAliasName, int& PINCOUNT, double& PITCH, double& PKGLENGTH, double& PKGWIDTH, double& PKGHEIGHT);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CPKGAliasName, PINCOUNT, PITCH, PKGLENGTH, PKGWIDTH, PKGHEIGHT);
    }
    return result;
}

 //从实物结构获取COMPTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPTYPE_ID, char* &_cCOMPTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* BOMCOMPCOMPDATA, int& COMPTYPEID, char*& CCOMPTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE)(void* BOMCOMPCOMPDATA, int& COMPTYPEID, char*& CCOMPTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPTYPEID, CCOMPTYPENAME);
    }
    return result;
}

 //从实物结构获取COMPSUBTYPE
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPSUBTYPE_ID, char* &_cCOMPSUBTYPE_NAME);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* BOMCOMPCOMPDATA, int& COMPSUBTYPEID, char*& CCOMPSUBTYPENAME)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE)(void* BOMCOMPCOMPDATA, int& COMPSUBTYPEID, char*& CCOMPSUBTYPENAME);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, COMPSUBTYPEID, CCOMPSUBTYPENAME);
    }
    return result;
}

 //从实物结构获取图形数据（加密字符串）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* _BOMCOMP_COMP_DATA, char* &_cGRAPHICS_OUTLINE, char* &_cGRAPHICS_PINS, char* &_cGRAPHICS_POLARITY);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* BOMCOMPCOMPDATA, char*& CGRAPHICSOUTLINE, char*& CGRAPHICSPINS, char*& CGRAPHICSPOLARITY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA)(void* BOMCOMPCOMPDATA, char*& CGRAPHICSOUTLINE, char*& CGRAPHICSPINS, char*& CGRAPHICSPOLARITY);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CGRAPHICSOUTLINE, CGRAPHICSPINS, CGRAPHICSPOLARITY);
    }
    return result;
}

 //从实物结构获取参数数量
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* _BOMCOMP_COMP_DATA, int &_PropertyCount);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* BOMCOMPCOMPDATA, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount)(void* BOMCOMPCOMPDATA, int& PropertyCount);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, PropertyCount);
    }
    return result;
}

 //根据序号从实物结构获取对应的参数（Key-Value）
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* _BOMCOMP_COMP_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* BOMCOMPCOMPDATA, int IIndex, char*& CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex)(void* BOMCOMPCOMPDATA, int IIndex, char*& CKey, char*& CValue);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, IIndex, CKey, CValue);
    }
    return result;
}

 //根据参数Key从实物结构获取对应的参数值Value
// VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* _BOMCOMP_COMP_DATA, const char* _cKey, char* &_cValue);
int vSDK::vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* BOMCOMPCOMPDATA, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey)(void* BOMCOMPCOMPDATA, const char* CKey, char*& CValue);
    vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey vSDK_function= reinterpret_cast<vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey>(G_PcbBaseDllLib->resolve("vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey"));
    if(vSDK_function)
    {
        result = vSDK_function(BOMCOMPCOMPDATA, CKey, CValue);
    }
    return result;
}

 //------
// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void*& Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByCircle)(double X, double Y, double Diameter, bool PositiveNegative, void*& Baseshape);
    vSDK_BaseShape_CreateShapeByCircle vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByCircle>(G_PcbBaseDllLib->resolve("vSDK_BaseShape_CreateShapeByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(X, Y, Diameter, PositiveNegative, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void*& Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByRectangle)(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void*& Baseshape);
    vSDK_BaseShape_CreateShapeByRectangle vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByRectangle>(G_PcbBaseDllLib->resolve("vSDK_BaseShape_CreateShapeByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Length, Width, PositiveNegative, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void*& Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByLine)(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void*& Baseshape);
    vSDK_BaseShape_CreateShapeByLine vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByLine>(G_PcbBaseDllLib->resolve("vSDK_BaseShape_CreateShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineWidth, PositiveNegative, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void*& Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByArc)(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void*& Baseshape);
    vSDK_BaseShape_CreateShapeByArc vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByArc>(G_PcbBaseDllLib->resolve("vSDK_BaseShape_CreateShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Radius, StartAngle, AngleRotate, LineWidth, PositiveNegative, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_BaseShape_CreateShapeByPolygon(DArcPoint* _ArcOrPoints, int Count, bool PositiveNegative, void* &_base_shape);
int vSDK::vSDK_BaseShape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, void*& Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_BaseShape_CreateShapeByPolygon)(void* ArcOrPoints, int Count, bool PositiveNegative, void*& Baseshape);
    vSDK_BaseShape_CreateShapeByPolygon vSDK_function= reinterpret_cast<vSDK_BaseShape_CreateShapeByPolygon>(G_PcbBaseDllLib->resolve("vSDK_BaseShape_CreateShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count, PositiveNegative, Baseshape);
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
    vSDK_ComponentsShapes_ClearData vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_ClearData>(G_PcbBaseDllLib->resolve("vSDK_ComponentsShapes_ClearData"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb);
    }
    return result;
}

 //添加个实物图形存储结构
// VSDK_EXPORT int vSDK_ComponentsShapes_AddCompShape(Pcb _Pcb, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_AddCompShape(void* Pcb, void*& BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_AddCompShape)(void* Pcb, void*& BodyPinsShapes);
    vSDK_ComponentsShapes_AddCompShape vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_AddCompShape>(G_PcbBaseDllLib->resolve("vSDK_ComponentsShapes_AddCompShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, BodyPinsShapes);
    }
    return result;
}

 //根据序号获取实物图形存储结构
// VSDK_EXPORT int vSDK_ComponentsShapes_GetCompShape(Pcb _Pcb, const int _iIndex, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_GetCompShape(void* Pcb, int IIndex, void*& BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_GetCompShape)(void* Pcb, int IIndex, void*& BodyPinsShapes);
    vSDK_ComponentsShapes_GetCompShape vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_GetCompShape>(G_PcbBaseDllLib->resolve("vSDK_ComponentsShapes_GetCompShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IIndex, BodyPinsShapes);
    }
    return result;
}

 //根据_iPartMaxID创建元件对应的扩展实物图形数据
// VSDK_EXPORT int vSDK_ComponentsShapes_CreatePartCompByPartMaxID(Pcb _Pcb, const int _iPartMaxID);
int vSDK::vSDK_ComponentsShapes_CreatePartCompByPartMaxID(void* Pcb, int IPartMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_CreatePartCompByPartMaxID)(void* Pcb, int IPartMaxID);
    vSDK_ComponentsShapes_CreatePartCompByPartMaxID vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_CreatePartCompByPartMaxID>(G_PcbBaseDllLib->resolve("vSDK_ComponentsShapes_CreatePartCompByPartMaxID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pcb, IPartMaxID);
    }
    return result;
}

 //根据PartID获取对应的实物图形存储结构,需先调用ComponentsShapes_CreatePartCompByPartMaxID
// VSDK_EXPORT int vSDK_ComponentsShapes_GetPartCompShapeByPartID(Pcb _Pcb, const int _iPartID, void* &_BodyPinsShapes);
int vSDK::vSDK_ComponentsShapes_GetPartCompShapeByPartID(void* Pcb, int IPartID, void*& BodyPinsShapes)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentsShapes_GetPartCompShapeByPartID)(void* Pcb, int IPartID, void*& BodyPinsShapes);
    vSDK_ComponentsShapes_GetPartCompShapeByPartID vSDK_function= reinterpret_cast<vSDK_ComponentsShapes_GetPartCompShapeByPartID>(G_PcbBaseDllLib->resolve("vSDK_ComponentsShapes_GetPartCompShapeByPartID"));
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
    vSDK_ComponentShape_ClearData vSDK_function= reinterpret_cast<vSDK_ComponentShape_ClearData>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_ClearData"));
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
    vSDK_ComponentShape_SetOutline vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetOutline>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_SetOutline"));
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
    vSDK_ComponentShape_SetBodys vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetBodys>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_SetBodys"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, Baseshape);
    }
    return result;
}

 //给实物图形存储结构中添加引脚，_iPinMaxID最大的引脚ID
// VSDK_EXPORT int vSDK_ComponentShape_CreatePinByPinMaxID(void* _BodyPinsShapes, const int _iPinMaxID);
int vSDK::vSDK_ComponentShape_CreatePinByPinMaxID(void* BodyPinsShapes, int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_CreatePinByPinMaxID)(void* BodyPinsShapes, int IPinMaxID);
    vSDK_ComponentShape_CreatePinByPinMaxID vSDK_function= reinterpret_cast<vSDK_ComponentShape_CreatePinByPinMaxID>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_CreatePinByPinMaxID"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinMaxID);
    }
    return result;
}

 //根据引脚ID给对应的引脚添加引脚图形数据
// VSDK_EXPORT int vSDK_ComponentShape_SetPinShape(void* _BodyPinsShapes, const int _iPinID, void* _base_shape);
int vSDK::vSDK_ComponentShape_SetPinShape(void* BodyPinsShapes, int IPinID, void* Baseshape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinShape)(void* BodyPinsShapes, int IPinID, void* Baseshape);
    vSDK_ComponentShape_SetPinShape vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinShape>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_SetPinShape"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, Baseshape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ComponentShape_SetPinData(void* _BodyPinsShapes, const int _iPinID, char* _cPinName, char* _cPinNumber, double dPinX, double dPinY, double dPinAngle, char* _cPinType, char* _cPinAttribute, char* _cPinModel);
int vSDK::vSDK_ComponentShape_SetPinData(void* BodyPinsShapes, int IPinID, const char* CPinName, const char* CPinNumber, double DPinX, double DPinY, double DPinAngle, const char* CPinType, const char* CPinAttribute, const char* CPinModel)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinData)(void* BodyPinsShapes, int IPinID, const char* CPinName, const char* CPinNumber, double DPinX, double DPinY, double DPinAngle, const char* CPinType, const char* CPinAttribute, const char* CPinModel);
    vSDK_ComponentShape_SetPinData vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinData>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_SetPinData"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, CPinName, CPinNumber, DPinX, DPinY, DPinAngle, CPinType, CPinAttribute, CPinModel);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ComponentShape_SetPinKayValues(void* _BodyPinsShapes, const int _iPinID, char* _cKey, char* _cValue);
int vSDK::vSDK_ComponentShape_SetPinKayValues(void* BodyPinsShapes, int IPinID, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ComponentShape_SetPinKayValues)(void* BodyPinsShapes, int IPinID, const char* CKey, const char* CValue);
    vSDK_ComponentShape_SetPinKayValues vSDK_function= reinterpret_cast<vSDK_ComponentShape_SetPinKayValues>(G_PcbBaseDllLib->resolve("vSDK_ComponentShape_SetPinKayValues"));
    if(vSDK_function)
    {
        result = vSDK_function(BodyPinsShapes, IPinID, CKey, CValue);
    }
    return result;
}

//Net相关
 //设置Net的NetName(网络名称)
// VSDK_EXPORT int vSDK_Net_SetNetName(Net _Net, const char* NetName);
int vSDK::vSDK_Net_SetNetName(void* Net, const char* NetName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_SetNetName)(void* Net, const char* NetName);
    vSDK_Net_SetNetName vSDK_function= reinterpret_cast<vSDK_Net_SetNetName>(G_PcbBaseDllLib->resolve("vSDK_Net_SetNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetName);
    }
    return result;
}

 //获取Net的NetName(基板名称)
// VSDK_EXPORT int vSDK_Net_GetNetName(Net _Net, char* &NetName);
int vSDK::vSDK_Net_GetNetName(void* Net, char*& NetName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetName)(void* Net, char*& NetName);
    vSDK_Net_GetNetName vSDK_function= reinterpret_cast<vSDK_Net_GetNetName>(G_PcbBaseDllLib->resolve("vSDK_Net_GetNetName"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_SetNetID(Net _Net, const int NetId);
int vSDK::vSDK_Net_SetNetID(void* Net, int NetId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_SetNetID)(void* Net, int NetId);
    vSDK_Net_SetNetID vSDK_function= reinterpret_cast<vSDK_Net_SetNetID>(G_PcbBaseDllLib->resolve("vSDK_Net_SetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetNetID(Net _Net, int &NetId);
int vSDK::vSDK_Net_GetNetID(void* Net, int& NetId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetID)(void* Net, int& NetId);
    vSDK_Net_GetNetID vSDK_function= reinterpret_cast<vSDK_Net_GetNetID>(G_PcbBaseDllLib->resolve("vSDK_Net_GetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddPartPinID(Net _Net, const int _iPartID, const int _iPinID, const int _iTestpoint);
int vSDK::vSDK_Net_AddPartPinID(void* Net, int IPartID, int IPinID, int ITestpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddPartPinID)(void* Net, int IPartID, int IPinID, int ITestpoint);
    vSDK_Net_AddPartPinID vSDK_function= reinterpret_cast<vSDK_Net_AddPartPinID>(G_PcbBaseDllLib->resolve("vSDK_Net_AddPartPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IPartID, IPinID, ITestpoint);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddViaID(Net _Net, const int _iViaID);
int vSDK::vSDK_Net_AddViaID(void* Net, int IViaID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddViaID)(void* Net, int IViaID);
    vSDK_Net_AddViaID vSDK_function= reinterpret_cast<vSDK_Net_AddViaID>(G_PcbBaseDllLib->resolve("vSDK_Net_AddViaID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IViaID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddLayerObjectID(Net _Net, const int _iLayerID, const int _iObjectID);
int vSDK::vSDK_Net_AddLayerObjectID(void* Net, int ILayerID, int IObjectID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddLayerObjectID)(void* Net, int ILayerID, int IObjectID);
    vSDK_Net_AddLayerObjectID vSDK_function= reinterpret_cast<vSDK_Net_AddLayerObjectID>(G_PcbBaseDllLib->resolve("vSDK_Net_AddLayerObjectID"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, ILayerID, IObjectID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_PinDatasCount(Net _Net, int &PinDatasCount);
int vSDK::vSDK_Net_PinDatasCount(void* Net, int& PinDatasCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_PinDatasCount)(void* Net, int& PinDatasCount);
    vSDK_Net_PinDatasCount vSDK_function= reinterpret_cast<vSDK_Net_PinDatasCount>(G_PcbBaseDllLib->resolve("vSDK_Net_PinDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, PinDatasCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_ViaDatasCount(Net _Net, int &ViaDatasCount);
int vSDK::vSDK_Net_ViaDatasCount(void* Net, int& ViaDatasCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_ViaDatasCount)(void* Net, int& ViaDatasCount);
    vSDK_Net_ViaDatasCount vSDK_function= reinterpret_cast<vSDK_Net_ViaDatasCount>(G_PcbBaseDllLib->resolve("vSDK_Net_ViaDatasCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, ViaDatasCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_LayerObjectsCount(Net _Net, int &LayerObjectsCount);
int vSDK::vSDK_Net_LayerObjectsCount(void* Net, int& LayerObjectsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_LayerObjectsCount)(void* Net, int& LayerObjectsCount);
    vSDK_Net_LayerObjectsCount vSDK_function= reinterpret_cast<vSDK_Net_LayerObjectsCount>(G_PcbBaseDllLib->resolve("vSDK_Net_LayerObjectsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, LayerObjectsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetPartPinIDByIndex(Net _Net, const int _iIndex, int &_iPartID, int &_iPinID, int &_iTestpoint);
int vSDK::vSDK_Net_GetPartPinIDByIndex(void* Net, int IIndex, int& IPartID, int& IPinID, int& ITestpoint)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPartPinIDByIndex)(void* Net, int IIndex, int& IPartID, int& IPinID, int& ITestpoint);
    vSDK_Net_GetPartPinIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetPartPinIDByIndex>(G_PcbBaseDllLib->resolve("vSDK_Net_GetPartPinIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, IPartID, IPinID, ITestpoint);
    }
    return result;
}

 //int &_iViaID;（vSDK_Board_AddVia）Via对应的下标+1
// VSDK_EXPORT int vSDK_Net_GetViaIDByIndex(Net _Net, const int _iIndex, int &_iViaID);
int vSDK::vSDK_Net_GetViaIDByIndex(void* Net, int IIndex, int& IViaID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetViaIDByIndex)(void* Net, int IIndex, int& IViaID);
    vSDK_Net_GetViaIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetViaIDByIndex>(G_PcbBaseDllLib->resolve("vSDK_Net_GetViaIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, IViaID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetLayerObjectIDByIndex(Net _Net, const int _iIndex, int &_iLayerID, int &_iObjectID);
int vSDK::vSDK_Net_GetLayerObjectIDByIndex(void* Net, int IIndex, int& ILayerID, int& IObjectID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetLayerObjectIDByIndex)(void* Net, int IIndex, int& ILayerID, int& IObjectID);
    vSDK_Net_GetLayerObjectIDByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetLayerObjectIDByIndex>(G_PcbBaseDllLib->resolve("vSDK_Net_GetLayerObjectIDByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, IIndex, ILayerID, IObjectID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_AddProperty(Net _Net, const char* ckey, const char* cvalue);
int vSDK::vSDK_Net_AddProperty(void* Net, const char* Ckey, const char* Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_AddProperty)(void* Net, const char* Ckey, const char* Cvalue);
    vSDK_Net_AddProperty vSDK_function= reinterpret_cast<vSDK_Net_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Net_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_FindPropertyVal(Net _Net, const char* ckey, char* &cvalue);
int vSDK::vSDK_Net_FindPropertyVal(void* Net, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_FindPropertyVal)(void* Net, const char* Ckey, char*& Cvalue);
    vSDK_Net_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Net_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Net_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetPropertyCount(Net _Net, int &_PropertyCount);
int vSDK::vSDK_Net_GetPropertyCount(void* Net, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPropertyCount)(void* Net, int& PropertyCount);
    vSDK_Net_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Net_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Net_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetPropertyByIndex(Net _Net, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Net_GetPropertyByIndex(void* Net, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetPropertyByIndex)(void* Net, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Net_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Net_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Net_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, Index, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Net_GetNetData(Net _Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount);
int vSDK::vSDK_Net_GetNetData(void* Net, int& NetId, char*& NetName, int& PinDatasCount, int& ViaDatasCount, int& LayerObjectsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Net_GetNetData)(void* Net, int& NetId, char*& NetName, int& PinDatasCount, int& ViaDatasCount, int& LayerObjectsCount);
    vSDK_Net_GetNetData vSDK_function= reinterpret_cast<vSDK_Net_GetNetData>(G_PcbBaseDllLib->resolve("vSDK_Net_GetNetData"));
    if(vSDK_function)
    {
        result = vSDK_function(Net, NetId, NetName, PinDatasCount, ViaDatasCount, LayerObjectsCount);
    }
    return result;
}

//Package相关
// VSDK_EXPORT int vSDK_Package_SetPackageName(Package _Package, const char* PackageName);
int vSDK::vSDK_Package_SetPackageName(void* Package, const char* PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetPackageName)(void* Package, const char* PackageName);
    vSDK_Package_SetPackageName vSDK_function= reinterpret_cast<vSDK_Package_SetPackageName>(G_PcbBaseDllLib->resolve("vSDK_Package_SetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageName(Package _Package, char* &PackageName);
int vSDK::vSDK_Package_GetPackageName(void* Package, char*& PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageName)(void* Package, char*& PackageName);
    vSDK_Package_GetPackageName vSDK_function= reinterpret_cast<vSDK_Package_GetPackageName>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackageName"));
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
    vSDK_Package_SetCadShapeName vSDK_function= reinterpret_cast<vSDK_Package_SetCadShapeName>(G_PcbBaseDllLib->resolve("vSDK_Package_SetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetCadShapeName(Package _Package, char* &PackageName);
int vSDK::vSDK_Package_GetCadShapeName(void* Package, char*& PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetCadShapeName)(void* Package, char*& PackageName);
    vSDK_Package_GetCadShapeName vSDK_function= reinterpret_cast<vSDK_Package_GetCadShapeName>(G_PcbBaseDllLib->resolve("vSDK_Package_GetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_SetPackageID(Package _Package, const int PackageId);
int vSDK::vSDK_Package_SetPackageID(void* Package, int PackageId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetPackageID)(void* Package, int PackageId);
    vSDK_Package_SetPackageID vSDK_function= reinterpret_cast<vSDK_Package_SetPackageID>(G_PcbBaseDllLib->resolve("vSDK_Package_SetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageID(Package _Package, int &PackageId);
int vSDK::vSDK_Package_GetPackageID(void* Package, int& PackageId)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageID)(void* Package, int& PackageId);
    vSDK_Package_GetPackageID vSDK_function= reinterpret_cast<vSDK_Package_GetPackageID>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PackageId);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_SetBound(Package _Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax);
int vSDK::vSDK_Package_SetBound(void* Package, double BoundXMin, double BoundYMin, double BoundXMax, double BoundYMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_SetBound)(void* Package, double BoundXMin, double BoundYMin, double BoundXMax, double BoundYMax);
    vSDK_Package_SetBound vSDK_function= reinterpret_cast<vSDK_Package_SetBound>(G_PcbBaseDllLib->resolve("vSDK_Package_SetBound"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, BoundXMin, BoundYMin, BoundXMax, BoundYMax);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetBound(Package _Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax);
int vSDK::vSDK_Package_GetBound(void* Package, double& BoundXMin, double& BoundYMin, double& BoundXMax, double& BoundYMax)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetBound)(void* Package, double& BoundXMin, double& BoundYMin, double& BoundXMax, double& BoundYMax);
    vSDK_Package_GetBound vSDK_function= reinterpret_cast<vSDK_Package_GetBound>(G_PcbBaseDllLib->resolve("vSDK_Package_GetBound"));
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
    vSDK_Package_AddProperty vSDK_function= reinterpret_cast<vSDK_Package_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Package_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Ckey, Cvalue);
    }
    return result;
}

 //查找获取封装附加属性Key所对用的值
// VSDK_EXPORT int vSDK_Package_FindPropertyVal(Package _Package, const char* ckey, char* &cvalue);
int vSDK::vSDK_Package_FindPropertyVal(void* Package, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_FindPropertyVal)(void* Package, const char* Ckey, char*& Cvalue);
    vSDK_Package_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Package_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Package_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Ckey, Cvalue);
    }
    return result;
}

 //获取封装附加属性的数量
// VSDK_EXPORT int vSDK_Package_GetPropertyCount(Package _Package, int &_PropertyCount);
int vSDK::vSDK_Package_GetPropertyCount(void* Package, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPropertyCount)(void* Package, int& PropertyCount);
    vSDK_Package_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Package_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PropertyCount);
    }
    return result;
}

 //根据序号（0~n），获取封装附加属性对应的Key和值
// VSDK_EXPORT int vSDK_Package_GetPropertyByIndex(Package _Package, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Package_GetPropertyByIndex(void* Package, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPropertyByIndex)(void* Package, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Package_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, Ckey, Cvalue);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackagePin(Package _Package, Pin &_Pin);
int vSDK::vSDK_Package_AddPackagePin(void* Package, void*& Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePin)(void* Package, void*& Pin);
    vSDK_Package_AddPackagePin vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePin>(G_PcbBaseDllLib->resolve("vSDK_Package_AddPackagePin"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Pin);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_AddPackagePin2(Package _Package, const int PinID, const char* PinName, Pin &_Pin);
int vSDK::vSDK_Package_AddPackagePin2(void* Package, int PinID, const char* PinName, void*& Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePin2)(void* Package, int PinID, const char* PinName, void*& Pin);
    vSDK_Package_AddPackagePin2 vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePin2>(G_PcbBaseDllLib->resolve("vSDK_Package_AddPackagePin2"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinID, PinName, Pin);
    }
    return result;
}

 //获取封装最大的PINID
// VSDK_EXPORT int vSDK_Package_GetPackageMaxPinID(Package _Package, int &_iMaxPinID);
int vSDK::vSDK_Package_GetPackageMaxPinID(void* Package, int& IMaxPinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageMaxPinID)(void* Package, int& IMaxPinID);
    vSDK_Package_GetPackageMaxPinID vSDK_function= reinterpret_cast<vSDK_Package_GetPackageMaxPinID>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackageMaxPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, IMaxPinID);
    }
    return result;
}

 //获取封装的引脚数量
// VSDK_EXPORT int vSDK_Package_GetPackagePinListCount(Package _Package, int &_PinCount);
int vSDK::vSDK_Package_GetPackagePinListCount(void* Package, int& PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinListCount)(void* Package, int& PinCount);
    vSDK_Package_GetPackagePinListCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinListCount>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackagePinListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的引脚Pin
// VSDK_EXPORT int vSDK_Package_GetPackagePinByIndex(Package _Package, int _PinIndex, Pin &_Pin);
int vSDK::vSDK_Package_GetPackagePinByIndex(void* Package, int PinIndex, void*& Pin)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinByIndex)(void* Package, int PinIndex, void*& Pin);
    vSDK_Package_GetPackagePinByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinByIndex>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackagePinByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinIndex, Pin);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackageLayerShape(Package _Package, const char* LayerName, LayerShape &_LayerShape);
int vSDK::vSDK_Package_AddPackageLayerShape(void* Package, const char* LayerName, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackageLayerShape)(void* Package, const char* LayerName, void*& LayerShape);
    vSDK_Package_AddPackageLayerShape vSDK_function= reinterpret_cast<vSDK_Package_AddPackageLayerShape>(G_PcbBaseDllLib->resolve("vSDK_Package_AddPackageLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, LayerName, LayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeCount(Package _Package, int &_LayerShapeCount);
int vSDK::vSDK_Package_GetPackageLayerShapeCount(void* Package, int& LayerShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageLayerShapeCount)(void* Package, int& LayerShapeCount);
    vSDK_Package_GetPackageLayerShapeCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackageLayerShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackageLayerShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, LayerShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的LayerShape
// VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeByIndex(Package _Package, int _Index, LayerShape &_LayerShape);
int vSDK::vSDK_Package_GetPackageLayerShapeByIndex(void* Package, int Index, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackageLayerShapeByIndex)(void* Package, int Index, void*& LayerShape);
    vSDK_Package_GetPackageLayerShapeByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackageLayerShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackageLayerShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, LayerShape);
    }
    return result;
}

 //--------
// VSDK_EXPORT int vSDK_Package_AddPackagePinLayerShape(Package _Package, const int PinID, PinLayerShape &_PinLayerShape);
int vSDK::vSDK_Package_AddPackagePinLayerShape(void* Package, int PinID, void*& PinLayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_AddPackagePinLayerShape)(void* Package, int PinID, void*& PinLayerShape);
    vSDK_Package_AddPackagePinLayerShape vSDK_function= reinterpret_cast<vSDK_Package_AddPackagePinLayerShape>(G_PcbBaseDllLib->resolve("vSDK_Package_AddPackagePinLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinID, PinLayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeCount(Package _Package, int &_PinLayerShapeCount);
int vSDK::vSDK_Package_GetPackagePinLayerShapeCount(void* Package, int& PinLayerShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinLayerShapeCount)(void* Package, int& PinLayerShapeCount);
    vSDK_Package_GetPackagePinLayerShapeCount vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinLayerShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackagePinLayerShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Package中序号对应的PinLayerShape
// VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeByIndex(Package _Package, int _Index, PinLayerShape &_PinLayerShape);
int vSDK::vSDK_Package_GetPackagePinLayerShapeByIndex(void* Package, int Index, void*& PinLayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_GetPackagePinLayerShapeByIndex)(void* Package, int Index, void*& PinLayerShape);
    vSDK_Package_GetPackagePinLayerShapeByIndex vSDK_function= reinterpret_cast<vSDK_Package_GetPackagePinLayerShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Package_GetPackagePinLayerShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, Index, PinLayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_SetPinID(Package _Package, PinLayerShape _PinLayerShape, const int PinID);
int vSDK::vSDK_Package_PinLayerShape_SetPinID(void* Package, void* PinLayerShape, int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_SetPinID)(void* Package, void* PinLayerShape, int PinID);
    vSDK_Package_PinLayerShape_SetPinID vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_SetPinID>(G_PcbBaseDllLib->resolve("vSDK_Package_PinLayerShape_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetPinID(Package _Package, PinLayerShape _PinLayerShape, int &PinID);
int vSDK::vSDK_Package_PinLayerShape_GetPinID(void* Package, void* PinLayerShape, int& PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetPinID)(void* Package, void* PinLayerShape, int& PinID);
    vSDK_Package_PinLayerShape_GetPinID vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetPinID>(G_PcbBaseDllLib->resolve("vSDK_Package_PinLayerShape_GetPinID"));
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
    vSDK_Package_PinLayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Package_PinLayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerName(Package _Package, PinLayerShape _PinLayerShape, char* &LayerName);
int vSDK::vSDK_Package_PinLayerShape_GetLayerName(void* Package, void* PinLayerShape, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetLayerName)(void* Package, void* PinLayerShape, char*& LayerName);
    vSDK_Package_PinLayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Package_PinLayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerShape(Package _Package, PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
int vSDK::vSDK_Package_PinLayerShape_GetLayerShape(void* Package, void* PinLayerShape, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Package_PinLayerShape_GetLayerShape)(void* Package, void* PinLayerShape, void*& LayerShape);
    vSDK_Package_PinLayerShape_GetLayerShape vSDK_function= reinterpret_cast<vSDK_Package_PinLayerShape_GetLayerShape>(G_PcbBaseDllLib->resolve("vSDK_Package_PinLayerShape_GetLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Package, PinLayerShape, LayerShape);
    }
    return result;
}

 //--------获取封装或元件组织好的图形数据
 //PackageShapes _PackageShapes可以用以下两个函数获取
 //1、vSDK_Board_Package_GetPackageShapesByID，根据PackageID获取封装的图形集
 //2、vSDK_Board_Part_GetPackageShapesByID，根据PartID获取元件的图形集（经过元件中心坐标，角度，正反面转换过的图形集）
 //注意Shape* &_Shape用完必须删除（释放内存）
 //获取Outline的图形数据根据顺序号
// VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeCount(PackageShapes _PackageShapes, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetOutlineShapeCount(void* PackageShapes, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOutlineShapeCount)(void* PackageShapes, int& ShapeCount);
    vSDK_PackageShapes_GetOutlineShapeCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOutlineShapeCount>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetOutlineShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ShapeCount);
    }
    return result;
}

 //根据序号（0~n），获取Outline的图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeByIndex(PackageShapes _PackageShapes, const int _iShape_Index, Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetOutlineShapeByIndex(void* PackageShapes, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOutlineShapeByIndex)(void* PackageShapes, int IShapeIndex, void*& Shape);
    vSDK_PackageShapes_GetOutlineShapeByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOutlineShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetOutlineShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IShapeIndex, Shape);
    }
    return result;
}

 //获取PackageShapes非引脚图形数据的层数量，如SILKSCREEN层
// VSDK_EXPORT int vSDK_PackageShapes_GetLayerShapes_LayerCount(PackageShapes _PackageShapes, int &_LayerCount);
int vSDK::vSDK_PackageShapes_GetLayerShapes_LayerCount(void* PackageShapes, int& LayerCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetLayerShapes_LayerCount)(void* PackageShapes, int& LayerCount);
    vSDK_PackageShapes_GetLayerShapes_LayerCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetLayerShapes_LayerCount>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetLayerShapes_LayerCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, LayerCount);
    }
    return result;
}

 //根据层序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据数量
// VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_ShapesCount(PackageShapes _PackageShapes, const int _iLayer_Index, char* &_cLayerName, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetOneLayer_ShapesCount(void* PackageShapes, int ILayerIndex, char*& CLayerName, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOneLayer_ShapesCount)(void* PackageShapes, int ILayerIndex, char*& CLayerName, int& ShapeCount);
    vSDK_PackageShapes_GetOneLayer_ShapesCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOneLayer_ShapesCount>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetOneLayer_ShapesCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ILayerIndex, CLayerName, ShapeCount);
    }
    return result;
}

 //根据层序号（0~n）和图形序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(PackageShapes _PackageShapes, const int _iLayer_Index, const int _iShape_Index, Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(void* PackageShapes, int ILayerIndex, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetOneLayer_OneShapesByIndex)(void* PackageShapes, int ILayerIndex, int IShapeIndex, void*& Shape);
    vSDK_PackageShapes_GetOneLayer_OneShapesByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetOneLayer_OneShapesByIndex>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetOneLayer_OneShapesByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, ILayerIndex, IShapeIndex, Shape);
    }
    return result;
}

 //根据引脚编号获取对应引脚的图形数据数量
 //const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeCount(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_PackageShapes_GetPinShapeCount(void* PackageShapes, int IPinID, int ITopBotDrill, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeCount)(void* PackageShapes, int IPinID, int ITopBotDrill, int& ShapeCount);
    vSDK_PackageShapes_GetPinShapeCount vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeCount>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetPinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形数据
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, Shape* &_Shape);
int vSDK::vSDK_PackageShapes_GetPinShapeByIndex(void* PackageShapes, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeByIndex)(void* PackageShapes, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape);
    vSDK_PackageShapes_GetPinShapeByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetPinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形Box
// VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeBoxByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_PackageShapes_GetPinShapeBoxByIndex(void* PackageShapes, int IPinID, int ITopBotDrill, int IShapeIndex, double& MinX, double& MinY, double& MaxX, double& MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PackageShapes_GetPinShapeBoxByIndex)(void* PackageShapes, int IPinID, int ITopBotDrill, int IShapeIndex, double& MinX, double& MinY, double& MaxX, double& MaxY);
    vSDK_PackageShapes_GetPinShapeBoxByIndex vSDK_function= reinterpret_cast<vSDK_PackageShapes_GetPinShapeBoxByIndex>(G_PcbBaseDllLib->resolve("vSDK_PackageShapes_GetPinShapeBoxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PackageShapes, IPinID, ITopBotDrill, IShapeIndex, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

 //设置PadGroup的PadGroupName
// VSDK_EXPORT int vSDK_PadGroup_SetPadGroupName(PadGroup _PadGroup, const char* _PadGroupName);
int vSDK::vSDK_PadGroup_SetPadGroupName(void* PadGroup, const char* PadGroupName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_SetPadGroupName)(void* PadGroup, const char* PadGroupName);
    vSDK_PadGroup_SetPadGroupName vSDK_function= reinterpret_cast<vSDK_PadGroup_SetPadGroupName>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_SetPadGroupName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupName);
    }
    return result;
}

 //获取PadGroup的PadGroupName
// VSDK_EXPORT int vSDK_PadGroup_GetPadGroupName(PadGroup _PadGroup, char* &_PadGroupName);
int vSDK::vSDK_PadGroup_GetPadGroupName(void* PadGroup, char*& PadGroupName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadGroupName)(void* PadGroup, char*& PadGroupName);
    vSDK_PadGroup_GetPadGroupName vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadGroupName>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPadGroupName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_SetPadGroupID(PadGroup _PadGroup, const int _PadGroupID);
int vSDK::vSDK_PadGroup_SetPadGroupID(void* PadGroup, int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_SetPadGroupID)(void* PadGroup, int PadGroupID);
    vSDK_PadGroup_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_PadGroup_SetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPadGroupID(PadGroup _PadGroup, int &_PadGroupID);
int vSDK::vSDK_PadGroup_GetPadGroupID(void* PadGroup, int& PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadGroupID)(void* PadGroup, int& PadGroupID);
    vSDK_PadGroup_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_AddPadSymbol(PadGroup _PadGroup, const char* _LayerName, const int _SymbolID, const char* _SymbolName, PadSymbol &_PadSymbol);
int vSDK::vSDK_PadGroup_AddPadSymbol(void* PadGroup, const char* LayerName, int SymbolID, const char* SymbolName, void*& PadSymbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_AddPadSymbol)(void* PadGroup, const char* LayerName, int SymbolID, const char* SymbolName, void*& PadSymbol);
    vSDK_PadGroup_AddPadSymbol vSDK_function= reinterpret_cast<vSDK_PadGroup_AddPadSymbol>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_AddPadSymbol"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, LayerName, SymbolID, SymbolName, PadSymbol);
    }
    return result;
}

 //获取PadGroup中PadSymbol数量
// VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolListCount(PadGroup _PadGroup, int &_PadSymbolCount);
int vSDK::vSDK_PadGroup_GetPadSymbolListCount(void* PadGroup, int& PadSymbolCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadSymbolListCount)(void* PadGroup, int& PadSymbolCount);
    vSDK_PadGroup_GetPadSymbolListCount vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadSymbolListCount>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPadSymbolListCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PadSymbolCount);
    }
    return result;
}

 //根据序号（0~n），获取PadGroup中序号对应的PadSymbol
// VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolByIndex(PadGroup _PadGroup, int _PadSymbolIndex, PadSymbol &_PadSymbol);
int vSDK::vSDK_PadGroup_GetPadSymbolByIndex(void* PadGroup, int PadSymbolIndex, void*& PadSymbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPadSymbolByIndex)(void* PadGroup, int PadSymbolIndex, void*& PadSymbol);
    vSDK_PadGroup_GetPadSymbolByIndex vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPadSymbolByIndex>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPadSymbolByIndex"));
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
    vSDK_PadGroup_AddProperty vSDK_function= reinterpret_cast<vSDK_PadGroup_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_FindPropertyVal(PadGroup _PadGroup, const char* ckey, char* &cvalue);
int vSDK::vSDK_PadGroup_FindPropertyVal(void* PadGroup, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_FindPropertyVal)(void* PadGroup, const char* Ckey, char*& Cvalue);
    vSDK_PadGroup_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_PadGroup_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPropertyCount(PadGroup _PadGroup, int &_PropertyCount);
int vSDK::vSDK_PadGroup_GetPropertyCount(void* PadGroup, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPropertyCount)(void* PadGroup, int& PropertyCount);
    vSDK_PadGroup_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadGroup_GetPropertyByIndex(PadGroup _PadGroup, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_PadGroup_GetPropertyByIndex(void* PadGroup, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadGroup_GetPropertyByIndex)(void* PadGroup, int Index, char*& Ckey, char*& Cvalue);
    vSDK_PadGroup_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_PadGroup_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_PadGroup_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(PadGroup, Index, Ckey, Cvalue);
    }
    return result;
}

 //设置PadSymbol的LayerName
// VSDK_EXPORT int vSDK_PadSymbol_SetLayerName(PadSymbol _PadSymbol, const char* _LayerName);
int vSDK::vSDK_PadSymbol_SetLayerName(void* PadSymbol, const char* LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetLayerName)(void* PadSymbol, const char* LayerName);
    vSDK_PadSymbol_SetLayerName vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName);
    }
    return result;
}

 //获取PadSymbol的LayerName
// VSDK_EXPORT int vSDK_PadSymbol_GetLayerName(PadSymbol _PadSymbol, char* &_LayerName);
int vSDK::vSDK_PadSymbol_GetLayerName(void* PadSymbol, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetLayerName)(void* PadSymbol, char*& LayerName);
    vSDK_PadSymbol_GetLayerName vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetSymbolID(PadSymbol _PadSymbol, const int _SymbolID);
int vSDK::vSDK_PadSymbol_SetSymbolID(void* PadSymbol, int SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetSymbolID)(void* PadSymbol, int SymbolID);
    vSDK_PadSymbol_SetSymbolID vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetSymbolID>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_SetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetSymbolID(PadSymbol _PadSymbol, int &_SymbolID);
int vSDK::vSDK_PadSymbol_GetSymbolID(void* PadSymbol, int& SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetSymbolID)(void* PadSymbol, int& SymbolID);
    vSDK_PadSymbol_GetSymbolID vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetSymbolID>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolPos(PadSymbol _PadSymbol, const double _PadSymbolPosX, const double _PadSymbolPosY);
int vSDK::vSDK_PadSymbol_SetPadSymbolPos(void* PadSymbol, double PadSymbolPosX, double PadSymbolPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolPos)(void* PadSymbol, double PadSymbolPosX, double PadSymbolPosY);
    vSDK_PadSymbol_SetPadSymbolPos vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolPos>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_SetPadSymbolPos"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolPosX, PadSymbolPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolPos(PadSymbol _PadSymbol, double &_PadSymbolPosX, double &_PadSymbolPosY);
int vSDK::vSDK_PadSymbol_GetPadSymbolPos(void* PadSymbol, double& PadSymbolPosX, double& PadSymbolPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolPos)(void* PadSymbol, double& PadSymbolPosX, double& PadSymbolPosY);
    vSDK_PadSymbol_GetPadSymbolPos vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolPos>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetPadSymbolPos"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolPosX, PadSymbolPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolMirror(PadSymbol _PadSymbol, const int _Mirror);
int vSDK::vSDK_PadSymbol_SetPadSymbolMirror(void* PadSymbol, int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolMirror)(void* PadSymbol, int Mirror);
    vSDK_PadSymbol_SetPadSymbolMirror vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolMirror>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_SetPadSymbolMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolMirror(PadSymbol _PadSymbol, int &_Mirror);
int vSDK::vSDK_PadSymbol_GetPadSymbolMirror(void* PadSymbol, int& Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolMirror)(void* PadSymbol, int& Mirror);
    vSDK_PadSymbol_GetPadSymbolMirror vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolMirror>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetPadSymbolMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolAngle(PadSymbol _PadSymbol, const double _PadSymbolAngle);
int vSDK::vSDK_PadSymbol_SetPadSymbolAngle(void* PadSymbol, double PadSymbolAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_SetPadSymbolAngle)(void* PadSymbol, double PadSymbolAngle);
    vSDK_PadSymbol_SetPadSymbolAngle vSDK_function= reinterpret_cast<vSDK_PadSymbol_SetPadSymbolAngle>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_SetPadSymbolAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolAngle(PadSymbol _PadSymbol, double &_PadSymbolAngle);
int vSDK::vSDK_PadSymbol_GetPadSymbolAngle(void* PadSymbol, double& PadSymbolAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolAngle)(void* PadSymbol, double& PadSymbolAngle);
    vSDK_PadSymbol_GetPadSymbolAngle vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolAngle>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetPadSymbolAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, PadSymbolAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolData(PadSymbol _PadSymbol, char* &_LayerName, int &_SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror);
int vSDK::vSDK_PadSymbol_GetPadSymbolData(void* PadSymbol, char*& LayerName, int& SymbolID, double& PadSymbolPosX, double& PadSymbolPosY, double& PadSymbolAngle, int& Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PadSymbol_GetPadSymbolData)(void* PadSymbol, char*& LayerName, int& SymbolID, double& PadSymbolPosX, double& PadSymbolPosY, double& PadSymbolAngle, int& Mirror);
    vSDK_PadSymbol_GetPadSymbolData vSDK_function= reinterpret_cast<vSDK_PadSymbol_GetPadSymbolData>(G_PcbBaseDllLib->resolve("vSDK_PadSymbol_GetPadSymbolData"));
    if(vSDK_function)
    {
        result = vSDK_function(PadSymbol, LayerName, SymbolID, PadSymbolPosX, PadSymbolPosY, PadSymbolAngle, Mirror);
    }
    return result;
}

//Panel相关
 //设置Panel的PcbName(基板名称)
// VSDK_EXPORT int vSDK_Panel_SetPcbName(Panel _Panel, const char* PcbName);
int vSDK::vSDK_Panel_SetPcbName(void* Panel, const char* PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetPcbName)(void* Panel, const char* PcbName);
    vSDK_Panel_SetPcbName vSDK_function= reinterpret_cast<vSDK_Panel_SetPcbName>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetPcbName"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName);
    }
    return result;
}

 //获取Panel的PcbName(基板名称)
// VSDK_EXPORT int vSDK_Panel_GetPcbName(Panel _Panel, char* &PcbName);
int vSDK::vSDK_Panel_GetPcbName(void* Panel, char*& PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetPcbName)(void* Panel, char*& PcbName);
    vSDK_Panel_GetPcbName vSDK_function= reinterpret_cast<vSDK_Panel_GetPcbName>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetPcbName"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetStepPos(Panel _Panel, const double X, const double Y);
int vSDK::vSDK_Panel_SetStepPos(void* Panel, double X, double Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepPos)(void* Panel, double X, double Y);
    vSDK_Panel_SetStepPos vSDK_function= reinterpret_cast<vSDK_Panel_SetStepPos>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetStepPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, X, Y);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepPos(Panel _Panel, double &X, double &Y);
int vSDK::vSDK_Panel_GetStepPos(void* Panel, double& X, double& Y)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepPos)(void* Panel, double& X, double& Y);
    vSDK_Panel_GetStepPos vSDK_function= reinterpret_cast<vSDK_Panel_GetStepPos>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetStepPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, X, Y);
    }
    return result;
}

 //矩阵拼，每步X，Y偏移量
// VSDK_EXPORT int vSDK_Panel_SetStepOffset(Panel _Panel, const double DX, const double DY);
int vSDK::vSDK_Panel_SetStepOffset(void* Panel, double DX, double DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepOffset)(void* Panel, double DX, double DY);
    vSDK_Panel_SetStepOffset vSDK_function= reinterpret_cast<vSDK_Panel_SetStepOffset>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetStepOffset"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, DX, DY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepOffset(Panel _Panel, double &DX, double &DY);
int vSDK::vSDK_Panel_GetStepOffset(void* Panel, double& DX, double& DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepOffset)(void* Panel, double& DX, double& DY);
    vSDK_Panel_GetStepOffset vSDK_function= reinterpret_cast<vSDK_Panel_GetStepOffset>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetStepOffset"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, DX, DY);
    }
    return result;
}

 //矩阵拼X，Y板数量
// VSDK_EXPORT int vSDK_Panel_SetStepXYCount(Panel _Panel, const int CountX, const int CountY);
int vSDK::vSDK_Panel_SetStepXYCount(void* Panel, int CountX, int CountY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepXYCount)(void* Panel, int CountX, int CountY);
    vSDK_Panel_SetStepXYCount vSDK_function= reinterpret_cast<vSDK_Panel_SetStepXYCount>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetStepXYCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, CountX, CountY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepXYCount(Panel _Panel, int &CountX, int &CountY);
int vSDK::vSDK_Panel_GetStepXYCount(void* Panel, int& CountX, int& CountY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepXYCount)(void* Panel, int& CountX, int& CountY);
    vSDK_Panel_GetStepXYCount vSDK_function= reinterpret_cast<vSDK_Panel_GetStepXYCount>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetStepXYCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, CountX, CountY);
    }
    return result;
}

 //矩阵拼角度
// VSDK_EXPORT int vSDK_Panel_SetStepAngle(Panel _Panel, const double Angle);
int vSDK::vSDK_Panel_SetStepAngle(void* Panel, double Angle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepAngle)(void* Panel, double Angle);
    vSDK_Panel_SetStepAngle vSDK_function= reinterpret_cast<vSDK_Panel_SetStepAngle>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetStepAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Angle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepAngle(Panel _Panel, double &Angle);
int vSDK::vSDK_Panel_GetStepAngle(void* Panel, double& Angle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepAngle)(void* Panel, double& Angle);
    vSDK_Panel_GetStepAngle vSDK_function= reinterpret_cast<vSDK_Panel_GetStepAngle>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetStepAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Angle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetStepMirror(Panel _Panel, const int Mirror);
int vSDK::vSDK_Panel_SetStepMirror(void* Panel, int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetStepMirror)(void* Panel, int Mirror);
    vSDK_Panel_SetStepMirror vSDK_function= reinterpret_cast<vSDK_Panel_SetStepMirror>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetStepMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetStepMirror(Panel _Panel, int &Mirror);
int vSDK::vSDK_Panel_GetStepMirror(void* Panel, int& Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetStepMirror)(void* Panel, int& Mirror);
    vSDK_Panel_GetStepMirror vSDK_function= reinterpret_cast<vSDK_Panel_GetStepMirror>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetStepMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_SetPanelData(Panel _Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror);
int vSDK::vSDK_Panel_SetPanelData(void* Panel, const char* PcbName, double X, double Y, int CountX, int CountY, double DX, double DY, double Angle, int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_SetPanelData)(void* Panel, const char* PcbName, double X, double Y, int CountX, int CountY, double DX, double DY, double Angle, int Mirror);
    vSDK_Panel_SetPanelData vSDK_function= reinterpret_cast<vSDK_Panel_SetPanelData>(G_PcbBaseDllLib->resolve("vSDK_Panel_SetPanelData"));
    if(vSDK_function)
    {
        result = vSDK_function(Panel, PcbName, X, Y, CountX, CountY, DX, DY, Angle, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Panel_GetPanelData(Panel PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName);
int vSDK::vSDK_Panel_GetPanelData(void* PanelData, int& PanelId, double& X, double& Y, double& DX, double& DY, int& CountX, int& CountY, double& Angle, int& Flip, int& Mirror, char*& PcbName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Panel_GetPanelData)(void* PanelData, int& PanelId, double& X, double& Y, double& DX, double& DY, int& CountX, int& CountY, double& Angle, int& Flip, int& Mirror, char*& PcbName);
    vSDK_Panel_GetPanelData vSDK_function= reinterpret_cast<vSDK_Panel_GetPanelData>(G_PcbBaseDllLib->resolve("vSDK_Panel_GetPanelData"));
    if(vSDK_function)
    {
        result = vSDK_function(PanelData, PanelId, X, Y, DX, DY, CountX, CountY, Angle, Flip, Mirror, PcbName);
    }
    return result;
}

//Parameter相关
// VSDK_EXPORT int vSDK_Parameter_GetAllMachineCount(Board _Board, int &_iCount);
int vSDK::vSDK_Parameter_GetAllMachineCount(void* Board, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetAllMachineCount)(void* Board, int& ICount);
    vSDK_Parameter_GetAllMachineCount vSDK_function= reinterpret_cast<vSDK_Parameter_GetAllMachineCount>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetAllMachineCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ICount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetMachineByIndex(Board _Board, const int _Index, char* &_cMachineName);
int vSDK::vSDK_Parameter_GetMachineByIndex(void* Board, int Index, char*& CMachineName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetMachineByIndex)(void* Board, int Index, char*& CMachineName);
    vSDK_Parameter_GetMachineByIndex vSDK_function= reinterpret_cast<vSDK_Parameter_GetMachineByIndex>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetMachineByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, CMachineName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetAllKeyCount(Board _Board, int &_iCount);
int vSDK::vSDK_Parameter_GetAllKeyCount(void* Board, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetAllKeyCount)(void* Board, int& ICount);
    vSDK_Parameter_GetAllKeyCount vSDK_function= reinterpret_cast<vSDK_Parameter_GetAllKeyCount>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetAllKeyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, ICount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetKeyByIndex(Board _Board, const int _Index, char* &_cKey);
int vSDK::vSDK_Parameter_GetKeyByIndex(void* Board, int Index, char*& CKey)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetKeyByIndex)(void* Board, int Index, char*& CKey);
    vSDK_Parameter_GetKeyByIndex vSDK_function= reinterpret_cast<vSDK_Parameter_GetKeyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetKeyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, Index, CKey);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValueByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByBOMPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByBOMPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValueByBOMPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPackage)(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPackage>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByCADPart)(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByCADPart>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValueByPNAndPackage(void* Board, bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValueByPNAndPackage)(void* Board, bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValueByPNAndPackage vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValueByPNAndPackage>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValueByPNAndPackage"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, BIsInBOM, CPN, CPackageName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetParameterValue(Board _Board, const char* _cPartName, const bool _bIsBomPN, const char* _cPNName, const char* _cShapeName, const char* _cMachineName, const char* _cKey, char* &_cValue);
int vSDK::vSDK_Parameter_GetParameterValue(void* Board, const char* CPartName, bool BIsBomPN, const char* CPNName, const char* CShapeName, const char* CMachineName, const char* CKey, char*& CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetParameterValue)(void* Board, const char* CPartName, bool BIsBomPN, const char* CPNName, const char* CShapeName, const char* CMachineName, const char* CKey, char*& CValue);
    vSDK_Parameter_GetParameterValue vSDK_function= reinterpret_cast<vSDK_Parameter_GetParameterValue>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetParameterValue"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, BIsBomPN, CPNName, CShapeName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByCADPN)(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPN"));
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
    vSDK_Parameter_AddParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByBOMPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_AddParameterValueByBOMPN"));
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
    vSDK_Parameter_AddParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPackage>(G_PcbBaseDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPackage"));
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
    vSDK_Parameter_AddParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByCADPart>(G_PcbBaseDllLib->resolve("vSDK_Parameter_AddParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey, CValue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_AddParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, const char* _cValue);
int vSDK::vSDK_Parameter_AddParameterValueByPNAndPackage(void* Board, bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_AddParameterValueByPNAndPackage)(void* Board, bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue);
    vSDK_Parameter_AddParameterValueByPNAndPackage vSDK_function= reinterpret_cast<vSDK_Parameter_AddParameterValueByPNAndPackage>(G_PcbBaseDllLib->resolve("vSDK_Parameter_AddParameterValueByPNAndPackage"));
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
    vSDK_Parameter_DeleteParameterByCADPN vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterByCADPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_DeleteParameterByCADPN"));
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
    vSDK_Parameter_DeleteParameterValueByBOMPN vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByBOMPN>(G_PcbBaseDllLib->resolve("vSDK_Parameter_DeleteParameterValueByBOMPN"));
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
    vSDK_Parameter_DeleteParameterValueByCADPackage vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByCADPackage>(G_PcbBaseDllLib->resolve("vSDK_Parameter_DeleteParameterValueByCADPackage"));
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
    vSDK_Parameter_DeleteParameterValueByCADPart vSDK_function= reinterpret_cast<vSDK_Parameter_DeleteParameterValueByCADPart>(G_PcbBaseDllLib->resolve("vSDK_Parameter_DeleteParameterValueByCADPart"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, CKey);
    }
    return result;
}

 //获取图形操作类型及主指针int &_ModeType, void* &_EditShape
// VSDK_EXPORT int vSDK_Parameter_Part_GetEditShape(Board _Board, const char* _cPartName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_Part_GetEditShape(void* Board, const char* CPartName, const char* CMachineName, int& ModeType, void*& EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Part_GetEditShape)(void* Board, const char* CPartName, const char* CMachineName, int& ModeType, void*& EditShape);
    vSDK_Parameter_Part_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_Part_GetEditShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_Part_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPartName, CMachineName, ModeType, EditShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_PNAndPackage_GetEditShape(Board _Board, const char* _cPN, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_PNAndPackage_GetEditShape(void* Board, const char* CPN, bool BIsBomPN, const char* CPackageName, const char* CMachineName, int& ModeType, void*& EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_PNAndPackage_GetEditShape)(void* Board, const char* CPN, bool BIsBomPN, const char* CPackageName, const char* CMachineName, int& ModeType, void*& EditShape);
    vSDK_Parameter_PNAndPackage_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_PNAndPackage_GetEditShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_PNAndPackage_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPN, BIsBomPN, CPackageName, CMachineName, ModeType, EditShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_Package_GetEditShape(Board _Board, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
int vSDK::vSDK_Parameter_Package_GetEditShape(void* Board, const char* CPackageName, const char* CMachineName, int& ModeType, void*& EditShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_Package_GetEditShape)(void* Board, const char* CPackageName, const char* CMachineName, int& ModeType, void*& EditShape);
    vSDK_Parameter_Package_GetEditShape vSDK_function= reinterpret_cast<vSDK_Parameter_Package_GetEditShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_Package_GetEditShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, CPackageName, CMachineName, ModeType, EditShape);
    }
    return result;
}

 //注意Shape* &_Shape使用完要释放
// VSDK_EXPORT int vSDK_Parameter_SetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, Shape* _Shape);
int vSDK::vSDK_Parameter_SetEditShape_OutlineShape(void* Board, void* EditShape, int ModeType, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_SetEditShape_OutlineShape)(void* Board, void* EditShape, int ModeType, void* Shape);
    vSDK_Parameter_SetEditShape_OutlineShape vSDK_function= reinterpret_cast<vSDK_Parameter_SetEditShape_OutlineShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_SetEditShape_OutlineShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, Shape* &_Shape);
int vSDK::vSDK_Parameter_GetEditShape_OutlineShape(void* Board, void* EditShape, int ModeType, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetEditShape_OutlineShape)(void* Board, void* EditShape, int ModeType, void*& Shape);
    vSDK_Parameter_GetEditShape_OutlineShape vSDK_function= reinterpret_cast<vSDK_Parameter_GetEditShape_OutlineShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetEditShape_OutlineShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_SetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, Shape* _Shape);
int vSDK::vSDK_Parameter_SetEditShape_PolarityShape(void* Board, void* EditShape, int ModeType, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_SetEditShape_PolarityShape)(void* Board, void* EditShape, int ModeType, void* Shape);
    vSDK_Parameter_SetEditShape_PolarityShape vSDK_function= reinterpret_cast<vSDK_Parameter_SetEditShape_PolarityShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_SetEditShape_PolarityShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Parameter_GetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, Shape* &_Shape);
int vSDK::vSDK_Parameter_GetEditShape_PolarityShape(void* Board, void* EditShape, int ModeType, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Parameter_GetEditShape_PolarityShape)(void* Board, void* EditShape, int ModeType, void*& Shape);
    vSDK_Parameter_GetEditShape_PolarityShape vSDK_function= reinterpret_cast<vSDK_Parameter_GetEditShape_PolarityShape>(G_PcbBaseDllLib->resolve("vSDK_Parameter_GetEditShape_PolarityShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, Shape);
    }
    return result;
}

 //PinOffset
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(void* Board, void* EditShape, int ModeType, int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount)(void* Board, void* EditShape, int ModeType, int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(void* Board, void* EditShape, int ModeType, int& IPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount)(void* Board, void* EditShape, int ModeType, int& IPinCount);
    vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape);
    vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

 //SENSOR
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(void* Board, void* EditShape, int ModeType, int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount)(void* Board, void* EditShape, int ModeType, int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(void* Board, void* EditShape, int ModeType, int& IPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount)(void* Board, void* EditShape, int ModeType, int& IPinCount);
    vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape);
    vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

 //INSPECTION
// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
int vSDK::vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, int ModeType, int IPinMaxID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount)(void* Board, void* EditShape, int ModeType, int IPinMaxID);
    vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinMaxID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
int vSDK::vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, int ModeType, int& IPinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount)(void* Board, void* EditShape, int ModeType, int& IPinCount);
    vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* _Shape);
int vSDK::vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void* Shape);
    vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, Shape* &_Shape);
int vSDK::vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID)(void* Board, void* EditShape, int ModeType, int IPinID, void*& Shape);
    vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID vSDK_function= reinterpret_cast<vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID>(G_PcbBaseDllLib->resolve("vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, EditShape, ModeType, IPinID, Shape);
    }
    return result;
}

//Part相关
 //设置Part的PartName
// VSDK_EXPORT int vSDK_Part_SetPartName(Part _Part, const char* _PartName);
int vSDK::vSDK_Part_SetPartName(void* Part, const char* PartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartName)(void* Part, const char* PartName);
    vSDK_Part_SetPartName vSDK_function= reinterpret_cast<vSDK_Part_SetPartName>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartName);
    }
    return result;
}

 //获取Part的PartName
// VSDK_EXPORT int vSDK_Part_GetPartName(Part _Part, char* &_PartName);
int vSDK::vSDK_Part_GetPartName(void* Part, char*& PartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartName)(void* Part, char*& PartName);
    vSDK_Part_GetPartName vSDK_function= reinterpret_cast<vSDK_Part_GetPartName>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartID(Part _Part, const int _PartID);
int vSDK::vSDK_Part_SetPartID(void* Part, int PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartID)(void* Part, int PartID);
    vSDK_Part_SetPartID vSDK_function= reinterpret_cast<vSDK_Part_SetPartID>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartID(Part _Part, int &_PartID);
int vSDK::vSDK_Part_GetPartID(void* Part, int& PartID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartID)(void* Part, int& PartID);
    vSDK_Part_GetPartID vSDK_function= reinterpret_cast<vSDK_Part_GetPartID>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPartID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartPos(Part _Part, const double _PartPosX, const double _PartPosY);
int vSDK::vSDK_Part_SetPartPos(void* Part, double PartPosX, double PartPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartPos)(void* Part, double PartPosX, double PartPosY);
    vSDK_Part_SetPartPos vSDK_function= reinterpret_cast<vSDK_Part_SetPartPos>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPartPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartPosX, PartPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartPos(Part _Part, double &_PartPosX, double &_PartPosY);
int vSDK::vSDK_Part_GetPartPos(void* Part, double& PartPosX, double& PartPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartPos)(void* Part, double& PartPosX, double& PartPosY);
    vSDK_Part_GetPartPos vSDK_function= reinterpret_cast<vSDK_Part_GetPartPos>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPartPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartPosX, PartPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPartAngle(Part _Part, const double _PartAngle);
int vSDK::vSDK_Part_SetPartAngle(void* Part, double PartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPartAngle)(void* Part, double PartAngle);
    vSDK_Part_SetPartAngle vSDK_function= reinterpret_cast<vSDK_Part_SetPartAngle>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPartAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartAngle(Part _Part, double &_PartAngle);
int vSDK::vSDK_Part_GetPartAngle(void* Part, double& PartAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartAngle)(void* Part, double& PartAngle);
    vSDK_Part_GetPartAngle vSDK_function= reinterpret_cast<vSDK_Part_GetPartAngle>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPartAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetMirror(Part _Part, const int _Mirror);
int vSDK::vSDK_Part_SetMirror(void* Part, int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetMirror)(void* Part, int Mirror);
    vSDK_Part_SetMirror vSDK_function= reinterpret_cast<vSDK_Part_SetMirror>(G_PcbBaseDllLib->resolve("vSDK_Part_SetMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetMirror(Part _Part, int &_Mirror);
int vSDK::vSDK_Part_GetMirror(void* Part, int& Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetMirror)(void* Part, int& Mirror);
    vSDK_Part_GetMirror vSDK_function= reinterpret_cast<vSDK_Part_GetMirror>(G_PcbBaseDllLib->resolve("vSDK_Part_GetMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPinCount(Part _Part, const int _PinCount);
int vSDK::vSDK_Part_SetPinCount(void* Part, int PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPinCount)(void* Part, int PinCount);
    vSDK_Part_SetPinCount vSDK_function= reinterpret_cast<vSDK_Part_SetPinCount>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPinCount(Part _Part, int &_PinCount);
int vSDK::vSDK_Part_GetPinCount(void* Part, int& PinCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPinCount)(void* Part, int& PinCount);
    vSDK_Part_GetPinCount vSDK_function= reinterpret_cast<vSDK_Part_GetPinCount>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPinCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PinCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPackageID(Part _Part, const int _PackageID);
int vSDK::vSDK_Part_SetPackageID(void* Part, int PackageID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPackageID)(void* Part, int PackageID);
    vSDK_Part_SetPackageID vSDK_function= reinterpret_cast<vSDK_Part_SetPackageID>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackageID(Part _Part, int &_PackageID);
int vSDK::vSDK_Part_GetPackageID(void* Part, int& PackageID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackageID)(void* Part, int& PackageID);
    vSDK_Part_GetPackageID vSDK_function= reinterpret_cast<vSDK_Part_GetPackageID>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPackageID"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackage(Part _Part, Package &_Package);
int vSDK::vSDK_Part_GetPackage(void* Part, void*& Package)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackage)(void* Part, void*& Package);
    vSDK_Part_GetPackage vSDK_function= reinterpret_cast<vSDK_Part_GetPackage>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPackage"));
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
    vSDK_Part_SetPackageName vSDK_function= reinterpret_cast<vSDK_Part_SetPackageName>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPackageName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PackageName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPackageName(Part _Part, char* &_PackageName);
int vSDK::vSDK_Part_GetPackageName(void* Part, char*& PackageName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPackageName)(void* Part, char*& PackageName);
    vSDK_Part_GetPackageName vSDK_function= reinterpret_cast<vSDK_Part_GetPackageName>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPackageName"));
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
    vSDK_Part_SetPkgType vSDK_function= reinterpret_cast<vSDK_Part_SetPkgType>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPkgType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PkgType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPkgType(Part _Part, char* &_PkgType);
int vSDK::vSDK_Part_GetPkgType(void* Part, char*& PkgType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPkgType)(void* Part, char*& PkgType);
    vSDK_Part_GetPkgType vSDK_function= reinterpret_cast<vSDK_Part_GetPkgType>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPkgType"));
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
    vSDK_Part_SetLayerName vSDK_function= reinterpret_cast<vSDK_Part_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Part_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetLayerName(Part _Part, char* &_LayerName);
int vSDK::vSDK_Part_GetLayerName(void* Part, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetLayerName)(void* Part, char*& LayerName);
    vSDK_Part_GetLayerName vSDK_function= reinterpret_cast<vSDK_Part_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_Part_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetLayerSide(Part _Part, const int _LayerSide);
int vSDK::vSDK_Part_SetLayerSide(void* Part, int LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetLayerSide)(void* Part, int LayerSide);
    vSDK_Part_SetLayerSide vSDK_function= reinterpret_cast<vSDK_Part_SetLayerSide>(G_PcbBaseDllLib->resolve("vSDK_Part_SetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetLayerSide(Part _Part, int &_LayerSide);
int vSDK::vSDK_Part_GetLayerSide(void* Part, int& LayerSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetLayerSide)(void* Part, int& LayerSide);
    vSDK_Part_GetLayerSide vSDK_function= reinterpret_cast<vSDK_Part_GetLayerSide>(G_PcbBaseDllLib->resolve("vSDK_Part_GetLayerSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, LayerSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetInBomStatus(Part _Part, const int _InBom);
int vSDK::vSDK_Part_SetInBomStatus(void* Part, int InBom)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetInBomStatus)(void* Part, int InBom);
    vSDK_Part_SetInBomStatus vSDK_function= reinterpret_cast<vSDK_Part_SetInBomStatus>(G_PcbBaseDllLib->resolve("vSDK_Part_SetInBomStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, InBom);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetInBomStatus(Part _Part, int &_InBom);
int vSDK::vSDK_Part_GetInBomStatus(void* Part, int& InBom)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetInBomStatus)(void* Part, int& InBom);
    vSDK_Part_GetInBomStatus vSDK_function= reinterpret_cast<vSDK_Part_GetInBomStatus>(G_PcbBaseDllLib->resolve("vSDK_Part_GetInBomStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, InBom);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetPlaceMode(Part _Part, const int _PlaceMode);
int vSDK::vSDK_Part_SetPlaceMode(void* Part, int PlaceMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetPlaceMode)(void* Part, int PlaceMode);
    vSDK_Part_SetPlaceMode vSDK_function= reinterpret_cast<vSDK_Part_SetPlaceMode>(G_PcbBaseDllLib->resolve("vSDK_Part_SetPlaceMode"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PlaceMode);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPlaceMode(Part _Part, int &_PlaceMode);
int vSDK::vSDK_Part_GetPlaceMode(void* Part, int& PlaceMode)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPlaceMode)(void* Part, int& PlaceMode);
    vSDK_Part_GetPlaceMode vSDK_function= reinterpret_cast<vSDK_Part_GetPlaceMode>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPlaceMode"));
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
    vSDK_Part_SetCadShapeName vSDK_function= reinterpret_cast<vSDK_Part_SetCadShapeName>(G_PcbBaseDllLib->resolve("vSDK_Part_SetCadShapeName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadShapeName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetCadShapeName(Part _Part, char* &_CadShapeName);
int vSDK::vSDK_Part_GetCadShapeName(void* Part, char*& CadShapeName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetCadShapeName)(void* Part, char*& CadShapeName);
    vSDK_Part_GetCadShapeName vSDK_function= reinterpret_cast<vSDK_Part_GetCadShapeName>(G_PcbBaseDllLib->resolve("vSDK_Part_GetCadShapeName"));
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
    vSDK_Part_SetCadPN vSDK_function= reinterpret_cast<vSDK_Part_SetCadPN>(G_PcbBaseDllLib->resolve("vSDK_Part_SetCadPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CadPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetCadPN(Part _Part, char* &_CadPN);
int vSDK::vSDK_Part_GetCadPN(void* Part, char*& CadPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetCadPN)(void* Part, char*& CadPN);
    vSDK_Part_GetCadPN vSDK_function= reinterpret_cast<vSDK_Part_GetCadPN>(G_PcbBaseDllLib->resolve("vSDK_Part_GetCadPN"));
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
    vSDK_Part_SetBomPN vSDK_function= reinterpret_cast<vSDK_Part_SetBomPN>(G_PcbBaseDllLib->resolve("vSDK_Part_SetBomPN"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPN);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomPN(Part _Part, char* &_BomPN);
int vSDK::vSDK_Part_GetBomPN(void* Part, char*& BomPN)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomPN)(void* Part, char*& BomPN);
    vSDK_Part_GetBomPN vSDK_function= reinterpret_cast<vSDK_Part_GetBomPN>(G_PcbBaseDllLib->resolve("vSDK_Part_GetBomPN"));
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
    vSDK_Part_SetBomPartName vSDK_function= reinterpret_cast<vSDK_Part_SetBomPartName>(G_PcbBaseDllLib->resolve("vSDK_Part_SetBomPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomPartName(Part _Part, char* &_BomPartName);
int vSDK::vSDK_Part_GetBomPartName(void* Part, char*& BomPartName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomPartName)(void* Part, char*& BomPartName);
    vSDK_Part_GetBomPartName vSDK_function= reinterpret_cast<vSDK_Part_GetBomPartName>(G_PcbBaseDllLib->resolve("vSDK_Part_GetBomPartName"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, BomPartName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomCheckType(Part _Part, const int _CheckType);
int vSDK::vSDK_Part_SetBomCheckType(void* Part, int CheckType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomCheckType)(void* Part, int CheckType);
    vSDK_Part_SetBomCheckType vSDK_function= reinterpret_cast<vSDK_Part_SetBomCheckType>(G_PcbBaseDllLib->resolve("vSDK_Part_SetBomCheckType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CheckType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomCheckType(Part _Part, int &_CheckType);
int vSDK::vSDK_Part_GetBomCheckType(void* Part, int& CheckType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomCheckType)(void* Part, int& CheckType);
    vSDK_Part_GetBomCheckType vSDK_function= reinterpret_cast<vSDK_Part_GetBomCheckType>(G_PcbBaseDllLib->resolve("vSDK_Part_GetBomCheckType"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, CheckType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_SetBomMainPNIndex(Part _Part, const int _MainPNIndex);
int vSDK::vSDK_Part_SetBomMainPNIndex(void* Part, int MainPNIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_SetBomMainPNIndex)(void* Part, int MainPNIndex);
    vSDK_Part_SetBomMainPNIndex vSDK_function= reinterpret_cast<vSDK_Part_SetBomMainPNIndex>(G_PcbBaseDllLib->resolve("vSDK_Part_SetBomMainPNIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, MainPNIndex);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetBomMainPNIndex(Part _Part, int &_MainPNIndex);
int vSDK::vSDK_Part_GetBomMainPNIndex(void* Part, int& MainPNIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetBomMainPNIndex)(void* Part, int& MainPNIndex);
    vSDK_Part_GetBomMainPNIndex vSDK_function= reinterpret_cast<vSDK_Part_GetBomMainPNIndex>(G_PcbBaseDllLib->resolve("vSDK_Part_GetBomMainPNIndex"));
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
    vSDK_Part_AddProperty vSDK_function= reinterpret_cast<vSDK_Part_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Part_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_FindPropertyVal(Part _Part, const char* ckey, char* &cvalue);
int vSDK::vSDK_Part_FindPropertyVal(void* Part, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_FindPropertyVal)(void* Part, const char* Ckey, char*& Cvalue);
    vSDK_Part_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Part_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Part_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPropertyCount(Part _Part, int &_PropertyCount);
int vSDK::vSDK_Part_GetPropertyCount(void* Part, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPropertyCount)(void* Part, int& PropertyCount);
    vSDK_Part_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Part_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPropertyByIndex(Part _Part, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Part_GetPropertyByIndex(void* Part, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPropertyByIndex)(void* Part, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Part_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Part_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, Index, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Part_GetPartData(Part _Part, int &_PartID, char* &_PartName, double &_PartPosX, double &_PartPosY, double &_PartAngle, int &_Mirror, int &_PinCount, int &_PackageID, char* &_PackageName, char* &_PkgType, char* &_LayerName, int &_LayerSide, char* &_CadPN, char* &_BomPN, int &_InBom, int &_PlaceMode, char* &_CadShapeName, char* &_BomPartName, int &_BomCheckType, int &_BomMainPnIndex);
int vSDK::vSDK_Part_GetPartData(void* Part, int& PartID, char*& PartName, double& PartPosX, double& PartPosY, double& PartAngle, int& Mirror, int& PinCount, int& PackageID, char*& PackageName, char*& PkgType, char*& LayerName, int& LayerSide, char*& CadPN, char*& BomPN, int& InBom, int& PlaceMode, char*& CadShapeName, char*& BomPartName, int& BomCheckType, int& BomMainPnIndex)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Part_GetPartData)(void* Part, int& PartID, char*& PartName, double& PartPosX, double& PartPosY, double& PartAngle, int& Mirror, int& PinCount, int& PackageID, char*& PackageName, char*& PkgType, char*& LayerName, int& LayerSide, char*& CadPN, char*& BomPN, int& InBom, int& PlaceMode, char*& CadShapeName, char*& BomPartName, int& BomCheckType, int& BomMainPnIndex);
    vSDK_Part_GetPartData vSDK_function= reinterpret_cast<vSDK_Part_GetPartData>(G_PcbBaseDllLib->resolve("vSDK_Part_GetPartData"));
    if(vSDK_function)
    {
        result = vSDK_function(Part, PartID, PartName, PartPosX, PartPosY, PartAngle, Mirror, PinCount, PackageID, PackageName, PkgType, LayerName, LayerSide, CadPN, BomPN, InBom, PlaceMode, CadShapeName, BomPartName, BomCheckType, BomMainPnIndex);
    }
    return result;
}

//Pin相关
 //设置Pin的PinName
// VSDK_EXPORT int vSDK_Pin_SetPinName(Pin _Pin, const char* _PinName);
int vSDK::vSDK_Pin_SetPinName(void* Pin, const char* PinName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinName)(void* Pin, const char* PinName);
    vSDK_Pin_SetPinName vSDK_function= reinterpret_cast<vSDK_Pin_SetPinName>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinName);
    }
    return result;
}

 //获取Pin的PinName
// VSDK_EXPORT int vSDK_Pin_GetPinName(Pin _Pin, char* &_PinName);
int vSDK::vSDK_Pin_GetPinName(void* Pin, char*& PinName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinName)(void* Pin, char*& PinName);
    vSDK_Pin_GetPinName vSDK_function= reinterpret_cast<vSDK_Pin_GetPinName>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinName"));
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
    vSDK_Pin_SetPinNumber vSDK_function= reinterpret_cast<vSDK_Pin_SetPinNumber>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinNumber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinNumber);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinNumber(Pin _Pin, char* &_PinNumber);
int vSDK::vSDK_Pin_GetPinNumber(void* Pin, char*& PinNumber)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinNumber)(void* Pin, char*& PinNumber);
    vSDK_Pin_GetPinNumber vSDK_function= reinterpret_cast<vSDK_Pin_GetPinNumber>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinNumber"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinNumber);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinID(Pin _Pin, const int _PinID);
int vSDK::vSDK_Pin_SetPinID(void* Pin, int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinID)(void* Pin, int PinID);
    vSDK_Pin_SetPinID vSDK_function= reinterpret_cast<vSDK_Pin_SetPinID>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinID(Pin _Pin, int &_PinID);
int vSDK::vSDK_Pin_GetPinID(void* Pin, int& PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinID)(void* Pin, int& PinID);
    vSDK_Pin_GetPinID vSDK_function= reinterpret_cast<vSDK_Pin_GetPinID>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinPos(Pin _Pin, const double _PinPosX, const double _PinPosY);
int vSDK::vSDK_Pin_SetPinPos(void* Pin, double PinPosX, double PinPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinPos)(void* Pin, double PinPosX, double PinPosY);
    vSDK_Pin_SetPinPos vSDK_function= reinterpret_cast<vSDK_Pin_SetPinPos>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinPosX, PinPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinPos(Pin _Pin, double &_PinPosX, double &_PinPosY);
int vSDK::vSDK_Pin_GetPinPos(void* Pin, double& PinPosX, double& PinPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinPos)(void* Pin, double& PinPosX, double& PinPosY);
    vSDK_Pin_GetPinPos vSDK_function= reinterpret_cast<vSDK_Pin_GetPinPos>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinPosX, PinPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinSide(Pin _Pin, const int _PinSide);
int vSDK::vSDK_Pin_SetPinSide(void* Pin, int PinSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinSide)(void* Pin, int PinSide);
    vSDK_Pin_SetPinSide vSDK_function= reinterpret_cast<vSDK_Pin_SetPinSide>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinSide(Pin _Pin, int &_PinSide);
int vSDK::vSDK_Pin_GetPinSide(void* Pin, int& PinSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinSide)(void* Pin, int& PinSide);
    vSDK_Pin_GetPinSide vSDK_function= reinterpret_cast<vSDK_Pin_GetPinSide>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPinAngle(Pin _Pin, const double _PinAngle);
int vSDK::vSDK_Pin_SetPinAngle(void* Pin, double PinAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPinAngle)(void* Pin, double PinAngle);
    vSDK_Pin_SetPinAngle vSDK_function= reinterpret_cast<vSDK_Pin_SetPinAngle>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPinAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinAngle(Pin _Pin, double &_PinAngle);
int vSDK::vSDK_Pin_GetPinAngle(void* Pin, double& PinAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinAngle)(void* Pin, double& PinAngle);
    vSDK_Pin_GetPinAngle vSDK_function= reinterpret_cast<vSDK_Pin_GetPinAngle>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinAngle"));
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
    vSDK_Pin_SetPadName vSDK_function= reinterpret_cast<vSDK_Pin_SetPadName>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPadName(Pin _Pin, char* &PadName);
int vSDK::vSDK_Pin_GetPadName(void* Pin, char*& PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPadName)(void* Pin, char*& PadName);
    vSDK_Pin_GetPadName vSDK_function= reinterpret_cast<vSDK_Pin_GetPadName>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_SetPadGroupID(Pin _Pin, const int PadGroupID);
int vSDK::vSDK_Pin_SetPadGroupID(void* Pin, int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_SetPadGroupID)(void* Pin, int PadGroupID);
    vSDK_Pin_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_Pin_SetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_Pin_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPadGroupID(Pin _Pin, int &PadGroupID);
int vSDK::vSDK_Pin_GetPadGroupID(void* Pin, int& PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPadGroupID)(void* Pin, int& PadGroupID);
    vSDK_Pin_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_Pin_GetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPadGroupID"));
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
    vSDK_Pin_AddProperty vSDK_function= reinterpret_cast<vSDK_Pin_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Pin_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_FindPropertyVal(Pin _Pin, const char* ckey, char* &cvalue);
int vSDK::vSDK_Pin_FindPropertyVal(void* Pin, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_FindPropertyVal)(void* Pin, const char* Ckey, char*& Cvalue);
    vSDK_Pin_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Pin_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Pin_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPropertyCount(Pin _Pin, int &_PropertyCount);
int vSDK::vSDK_Pin_GetPropertyCount(void* Pin, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPropertyCount)(void* Pin, int& PropertyCount);
    vSDK_Pin_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Pin_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPropertyByIndex(Pin _Pin, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Pin_GetPropertyByIndex(void* Pin, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPropertyByIndex)(void* Pin, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Pin_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Pin_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, Index, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Pin_GetPinData(Pin _Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName);
int vSDK::vSDK_Pin_GetPinData(void* Pin, int& PinID, int& PinSide, int& SymbMaxId, int& PadGroupId, char*& PinNumber, char*& PinName, double& PinPosX, double& PinPosY, double& PinAngle, char*& PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Pin_GetPinData)(void* Pin, int& PinID, int& PinSide, int& SymbMaxId, int& PadGroupId, char*& PinNumber, char*& PinName, double& PinPosX, double& PinPosY, double& PinAngle, char*& PadName);
    vSDK_Pin_GetPinData vSDK_function= reinterpret_cast<vSDK_Pin_GetPinData>(G_PcbBaseDllLib->resolve("vSDK_Pin_GetPinData"));
    if(vSDK_function)
    {
        result = vSDK_function(Pin, PinID, PinSide, SymbMaxId, PadGroupId, PinNumber, PinName, PinPosX, PinPosY, PinAngle, PadName);
    }
    return result;
}

//PinLayerShape相关相关
//PinLayerShape来自于函数vSDK_Package_GetPackagePinLayerShapeByIndex
// VSDK_EXPORT int vSDK_PinLayerShape_SetPinID(PinLayerShape _PinLayerShape, const int PinID);
int vSDK::vSDK_PinLayerShape_SetPinID(void* PinLayerShape, int PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_SetPinID)(void* PinLayerShape, int PinID);
    vSDK_PinLayerShape_SetPinID vSDK_function= reinterpret_cast<vSDK_PinLayerShape_SetPinID>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_SetPinID"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, PinID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetPinID(PinLayerShape _PinLayerShape, int &PinID);
int vSDK::vSDK_PinLayerShape_GetPinID(void* PinLayerShape, int& PinID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetPinID)(void* PinLayerShape, int& PinID);
    vSDK_PinLayerShape_GetPinID vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetPinID>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_GetPinID"));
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
    vSDK_PinLayerShape_SetLayerName vSDK_function= reinterpret_cast<vSDK_PinLayerShape_SetLayerName>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_SetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetLayerName(PinLayerShape _PinLayerShape, char* &LayerName);
int vSDK::vSDK_PinLayerShape_GetLayerName(void* PinLayerShape, char*& LayerName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetLayerName)(void* PinLayerShape, char*& LayerName);
    vSDK_PinLayerShape_GetLayerName vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetLayerName>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_GetLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetLayerShape(PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
int vSDK::vSDK_PinLayerShape_GetLayerShape(void* PinLayerShape, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetLayerShape)(void* PinLayerShape, void*& LayerShape);
    vSDK_PinLayerShape_GetLayerShape vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetLayerShape>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_GetLayerShape"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, LayerShape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_PinLayerShape_GetPinLayerShapeData(PinLayerShape _PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, LayerShape &_LayerShape);
int vSDK::vSDK_PinLayerShape_GetPinLayerShapeData(void* PinLayerShape, int& PinID, char*& LayerName, int& OffsetX, int& OffsetY, void*& LayerShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_PinLayerShape_GetPinLayerShapeData)(void* PinLayerShape, int& PinID, char*& LayerName, int& OffsetX, int& OffsetY, void*& LayerShape);
    vSDK_PinLayerShape_GetPinLayerShapeData vSDK_function= reinterpret_cast<vSDK_PinLayerShape_GetPinLayerShapeData>(G_PcbBaseDllLib->resolve("vSDK_PinLayerShape_GetPinLayerShapeData"));
    if(vSDK_function)
    {
        result = vSDK_function(PinLayerShape, PinID, LayerName, OffsetX, OffsetY, LayerShape);
    }
    return result;
}

//获取封装元件引脚图形数据
//const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
// VSDK_EXPORT int vSDK_Board_GetPackagePinShapeCount(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_Board_GetPackagePinShapeCount(void* Board, int IPackageID, int IPinID, int ITopBotDrill, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackagePinShapeCount)(void* Board, int IPackageID, int IPinID, int ITopBotDrill, int& ShapeCount);
    vSDK_Board_GetPackagePinShapeCount vSDK_function= reinterpret_cast<vSDK_Board_GetPackagePinShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackagePinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPackageID, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPackagePinShapeByIndex(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, Shape* &_Shape);
int vSDK::vSDK_Board_GetPackagePinShapeByIndex(void* Board, int IPackageID, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPackagePinShapeByIndex)(void* Board, int IPackageID, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape);
    vSDK_Board_GetPackagePinShapeByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPackagePinShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPackagePinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPackageID, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeCount(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
int vSDK::vSDK_Board_GetPartPinShapeCount(void* Board, int IPartID, int IPinID, int ITopBotDrill, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeCount)(void* Board, int IPartID, int IPinID, int ITopBotDrill, int& ShapeCount);
    vSDK_Board_GetPartPinShapeCount vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartPinShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, Shape* &_Shape);
int vSDK::vSDK_Board_GetPartPinShapeByIndex(void* Board, int IPartID, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeByIndex)(void* Board, int IPartID, int IPinID, int ITopBotDrill, int IShapeIndex, void*& Shape);
    vSDK_Board_GetPartPinShapeByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartPinShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, IShapeIndex, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Board_GetPartPinShapeBoxByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
int vSDK::vSDK_Board_GetPartPinShapeBoxByIndex(void* Board, int IPartID, int IPinID, int ITopBotDrill, int IShapeIndex, double& MinX, double& MinY, double& MaxX, double& MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Board_GetPartPinShapeBoxByIndex)(void* Board, int IPartID, int IPinID, int ITopBotDrill, int IShapeIndex, double& MinX, double& MinY, double& MaxX, double& MaxY);
    vSDK_Board_GetPartPinShapeBoxByIndex vSDK_function= reinterpret_cast<vSDK_Board_GetPartPinShapeBoxByIndex>(G_PcbBaseDllLib->resolve("vSDK_Board_GetPartPinShapeBoxByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Board, IPartID, IPinID, ITopBotDrill, IShapeIndex, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

 //设置Symbol的SymbolName
// VSDK_EXPORT int vSDK_Symbol_SetSymbolName(Symbol _Symbol, const char* _SymbolName);
int vSDK::vSDK_Symbol_SetSymbolName(void* Symbol, const char* SymbolName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_SetSymbolName)(void* Symbol, const char* SymbolName);
    vSDK_Symbol_SetSymbolName vSDK_function= reinterpret_cast<vSDK_Symbol_SetSymbolName>(G_PcbBaseDllLib->resolve("vSDK_Symbol_SetSymbolName"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolName);
    }
    return result;
}

 //获取Symbol的SymbolName
// VSDK_EXPORT int vSDK_Symbol_GetSymbolName(Symbol _Symbol, char* &_SymbolName);
int vSDK::vSDK_Symbol_GetSymbolName(void* Symbol, char*& SymbolName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetSymbolName)(void* Symbol, char*& SymbolName);
    vSDK_Symbol_GetSymbolName vSDK_function= reinterpret_cast<vSDK_Symbol_GetSymbolName>(G_PcbBaseDllLib->resolve("vSDK_Symbol_GetSymbolName"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_SetSymbolID(Symbol _Symbol, const int _SymbolID);
int vSDK::vSDK_Symbol_SetSymbolID(void* Symbol, int SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_SetSymbolID)(void* Symbol, int SymbolID);
    vSDK_Symbol_SetSymbolID vSDK_function= reinterpret_cast<vSDK_Symbol_SetSymbolID>(G_PcbBaseDllLib->resolve("vSDK_Symbol_SetSymbolID"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, SymbolID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetSymbolID(Symbol _Symbol, int &_SymbolID);
int vSDK::vSDK_Symbol_GetSymbolID(void* Symbol, int& SymbolID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetSymbolID)(void* Symbol, int& SymbolID);
    vSDK_Symbol_GetSymbolID vSDK_function= reinterpret_cast<vSDK_Symbol_GetSymbolID>(G_PcbBaseDllLib->resolve("vSDK_Symbol_GetSymbolID"));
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
    vSDK_Symbol_AddProperty vSDK_function= reinterpret_cast<vSDK_Symbol_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Symbol_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_FindPropertyVal(Symbol _Symbol, const char* ckey, char* &cvalue);
int vSDK::vSDK_Symbol_FindPropertyVal(void* Symbol, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_FindPropertyVal)(void* Symbol, const char* Ckey, char*& Cvalue);
    vSDK_Symbol_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Symbol_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Symbol_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_AddShape(Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, Symbol &_Symbol);
int vSDK::vSDK_Symbol_AddShape(void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset, void*& Symbol)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_AddShape)(void* Shape, double XOrigin, double YOrigin, int Mirror, double Angle, double XOffset, double YOffset, void*& Symbol);
    vSDK_Symbol_AddShape vSDK_function= reinterpret_cast<vSDK_Symbol_AddShape>(G_PcbBaseDllLib->resolve("vSDK_Symbol_AddShape"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Symbol);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetShapeCount(Symbol _Symbol, int &_ShapeCount);
int vSDK::vSDK_Symbol_GetShapeCount(void* Symbol, int& ShapeCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetShapeCount)(void* Symbol, int& ShapeCount);
    vSDK_Symbol_GetShapeCount vSDK_function= reinterpret_cast<vSDK_Symbol_GetShapeCount>(G_PcbBaseDllLib->resolve("vSDK_Symbol_GetShapeCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, ShapeCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Symbol_GetShapeByIndex(Symbol _Symbol, const int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, Shape* &_Shape);
int vSDK::vSDK_Symbol_GetShapeByIndex(void* Symbol, int Index, double& XOrigin, double& YOrigin, int& Mirror, double& Angle, double& XOffset, double& YOffset, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Symbol_GetShapeByIndex)(void* Symbol, int Index, double& XOrigin, double& YOrigin, int& Mirror, double& Angle, double& XOffset, double& YOffset, void*& Shape);
    vSDK_Symbol_GetShapeByIndex vSDK_function= reinterpret_cast<vSDK_Symbol_GetShapeByIndex>(G_PcbBaseDllLib->resolve("vSDK_Symbol_GetShapeByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Symbol, Index, XOrigin, YOrigin, Mirror, Angle, XOffset, YOffset, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Text_GetLineFromBGI(char* ch,char* fontname,double fonthight,double x0,double y0,double angle_deg,double xk,double yk,double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromBGI(const char* Ch, const char* Fontname, double Fonthight, double X0, double Y0, double Angledeg, double Xk, double Yk, void*& Ps, int& Pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromBGI)(const char* Ch, const char* Fontname, double Fonthight, double X0, double Y0, double Angledeg, double Xk, double Yk, void*& Ps, int& Pointcount);
    vSDK_Text_GetLineFromBGI vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromBGI>(G_PcbBaseDllLib->resolve("vSDK_Text_GetLineFromBGI"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, Fontname, Fonthight, X0, Y0, Angledeg, Xk, Yk, Ps, Pointcount);
    }
    return result;
}

 //Cadence使用，double xk,double yk为x,y镜像
// VSDK_EXPORT int vSDK_Text_GetLineFromVFPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double fontWidth,double fontSpace, double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromVFPS(const char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double FontWidth, double FontSpace, void*& Ps, int& Pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromVFPS)(const char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double FontWidth, double FontSpace, void*& Ps, int& Pointcount);
    vSDK_Text_GetLineFromVFPS vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromVFPS>(G_PcbBaseDllLib->resolve("vSDK_Text_GetLineFromVFPS"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, X0, Y0, Angledeg, Align, Xk, Yk, FontHeight, FontWidth, FontSpace, Ps, Pointcount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Text_GetLineFromADPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double* &ps,int &pointcount);
int vSDK::vSDK_Text_GetLineFromADPS(const char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, void*& Ps, int& Pointcount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Text_GetLineFromADPS)(const char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, void*& Ps, int& Pointcount);
    vSDK_Text_GetLineFromADPS vSDK_function= reinterpret_cast<vSDK_Text_GetLineFromADPS>(G_PcbBaseDllLib->resolve("vSDK_Text_GetLineFromADPS"));
    if(vSDK_function)
    {
        result = vSDK_function(Ch, X0, Y0, Angledeg, Align, Xk, Yk, FontHeight, Ps, Pointcount);
    }
    return result;
}

//Via相关
// VSDK_EXPORT int vSDK_Via_SetNetID(Via _Via, const int _NetID);
int vSDK::vSDK_Via_SetNetID(void* Via, int NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetNetID)(void* Via, int NetID);
    vSDK_Via_SetNetID vSDK_function= reinterpret_cast<vSDK_Via_SetNetID>(G_PcbBaseDllLib->resolve("vSDK_Via_SetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetNetID(Via _Via, int &_NetID);
int vSDK::vSDK_Via_GetNetID(void* Via, int& NetID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetNetID)(void* Via, int& NetID);
    vSDK_Via_GetNetID vSDK_function= reinterpret_cast<vSDK_Via_GetNetID>(G_PcbBaseDllLib->resolve("vSDK_Via_GetNetID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaPos(Via _Via, const double _ViaPosX, const double _ViaPosY);
int vSDK::vSDK_Via_SetViaPos(void* Via, double ViaPosX, double ViaPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaPos)(void* Via, double ViaPosX, double ViaPosY);
    vSDK_Via_SetViaPos vSDK_function= reinterpret_cast<vSDK_Via_SetViaPos>(G_PcbBaseDllLib->resolve("vSDK_Via_SetViaPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaPosX, ViaPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaPos(Via _Via, double &_ViaPosX, double &_ViaPosY);
int vSDK::vSDK_Via_GetViaPos(void* Via, double& ViaPosX, double& ViaPosY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaPos)(void* Via, double& ViaPosX, double& ViaPosY);
    vSDK_Via_GetViaPos vSDK_function= reinterpret_cast<vSDK_Via_GetViaPos>(G_PcbBaseDllLib->resolve("vSDK_Via_GetViaPos"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaPosX, ViaPosY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaMirror(Via _Via, const int _Mirror);
int vSDK::vSDK_Via_SetViaMirror(void* Via, int Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaMirror)(void* Via, int Mirror);
    vSDK_Via_SetViaMirror vSDK_function= reinterpret_cast<vSDK_Via_SetViaMirror>(G_PcbBaseDllLib->resolve("vSDK_Via_SetViaMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaMirror(Via _Via, int &_Mirror);
int vSDK::vSDK_Via_GetViaMirror(void* Via, int& Mirror)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaMirror)(void* Via, int& Mirror);
    vSDK_Via_GetViaMirror vSDK_function= reinterpret_cast<vSDK_Via_GetViaMirror>(G_PcbBaseDllLib->resolve("vSDK_Via_GetViaMirror"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Mirror);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaSide(Via _Via, const int _ViaSide);
int vSDK::vSDK_Via_SetViaSide(void* Via, int ViaSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaSide)(void* Via, int ViaSide);
    vSDK_Via_SetViaSide vSDK_function= reinterpret_cast<vSDK_Via_SetViaSide>(G_PcbBaseDllLib->resolve("vSDK_Via_SetViaSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaSide(Via _Via, int &_ViaSide);
int vSDK::vSDK_Via_GetViaSide(void* Via, int& ViaSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaSide)(void* Via, int& ViaSide);
    vSDK_Via_GetViaSide vSDK_function= reinterpret_cast<vSDK_Via_GetViaSide>(G_PcbBaseDllLib->resolve("vSDK_Via_GetViaSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetViaAngle(Via _Via, const double _ViaAngle);
int vSDK::vSDK_Via_SetViaAngle(void* Via, double ViaAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetViaAngle)(void* Via, double ViaAngle);
    vSDK_Via_SetViaAngle vSDK_function= reinterpret_cast<vSDK_Via_SetViaAngle>(G_PcbBaseDllLib->resolve("vSDK_Via_SetViaAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaAngle(Via _Via, double &_ViaAngle);
int vSDK::vSDK_Via_GetViaAngle(void* Via, double& ViaAngle)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaAngle)(void* Via, double& ViaAngle);
    vSDK_Via_GetViaAngle vSDK_function= reinterpret_cast<vSDK_Via_GetViaAngle>(G_PcbBaseDllLib->resolve("vSDK_Via_GetViaAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, ViaAngle);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetTestPointSide(Via _Via, const int _TestPointSide);
int vSDK::vSDK_Via_SetTestPointSide(void* Via, int TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetTestPointSide)(void* Via, int TestPointSide);
    vSDK_Via_SetTestPointSide vSDK_function= reinterpret_cast<vSDK_Via_SetTestPointSide>(G_PcbBaseDllLib->resolve("vSDK_Via_SetTestPointSide"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, TestPointSide);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetTestPointSide(Via _Via, int &_TestPointSide);
int vSDK::vSDK_Via_GetTestPointSide(void* Via, int& TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetTestPointSide)(void* Via, int& TestPointSide);
    vSDK_Via_GetTestPointSide vSDK_function= reinterpret_cast<vSDK_Via_GetTestPointSide>(G_PcbBaseDllLib->resolve("vSDK_Via_GetTestPointSide"));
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
    vSDK_Via_SetPadName vSDK_function= reinterpret_cast<vSDK_Via_SetPadName>(G_PcbBaseDllLib->resolve("vSDK_Via_SetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPadName(Via _Via, char* &PadName);
int vSDK::vSDK_Via_GetPadName(void* Via, char*& PadName)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPadName)(void* Via, char*& PadName);
    vSDK_Via_GetPadName vSDK_function= reinterpret_cast<vSDK_Via_GetPadName>(G_PcbBaseDllLib->resolve("vSDK_Via_GetPadName"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadName);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_SetPadGroupID(Via _Via, const int PadGroupID);
int vSDK::vSDK_Via_SetPadGroupID(void* Via, int PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_SetPadGroupID)(void* Via, int PadGroupID);
    vSDK_Via_SetPadGroupID vSDK_function= reinterpret_cast<vSDK_Via_SetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_Via_SetPadGroupID"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PadGroupID);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPadGroupID(Via _Via, int &PadGroupID);
int vSDK::vSDK_Via_GetPadGroupID(void* Via, int& PadGroupID)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPadGroupID)(void* Via, int& PadGroupID);
    vSDK_Via_GetPadGroupID vSDK_function= reinterpret_cast<vSDK_Via_GetPadGroupID>(G_PcbBaseDllLib->resolve("vSDK_Via_GetPadGroupID"));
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
    vSDK_Via_AddProperty vSDK_function= reinterpret_cast<vSDK_Via_AddProperty>(G_PcbBaseDllLib->resolve("vSDK_Via_AddProperty"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_FindPropertyVal(Via _Via, const char* ckey, char* &cvalue);
int vSDK::vSDK_Via_FindPropertyVal(void* Via, const char* Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_FindPropertyVal)(void* Via, const char* Ckey, char*& Cvalue);
    vSDK_Via_FindPropertyVal vSDK_function= reinterpret_cast<vSDK_Via_FindPropertyVal>(G_PcbBaseDllLib->resolve("vSDK_Via_FindPropertyVal"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPropertyCount(Via _Via, int &_PropertyCount);
int vSDK::vSDK_Via_GetPropertyCount(void* Via, int& PropertyCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPropertyCount)(void* Via, int& PropertyCount);
    vSDK_Via_GetPropertyCount vSDK_function= reinterpret_cast<vSDK_Via_GetPropertyCount>(G_PcbBaseDllLib->resolve("vSDK_Via_GetPropertyCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, PropertyCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetPropertyByIndex(Via _Via, int Index, char* &ckey, char* &cvalue);
int vSDK::vSDK_Via_GetPropertyByIndex(void* Via, int Index, char*& Ckey, char*& Cvalue)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetPropertyByIndex)(void* Via, int Index, char*& Ckey, char*& Cvalue);
    vSDK_Via_GetPropertyByIndex vSDK_function= reinterpret_cast<vSDK_Via_GetPropertyByIndex>(G_PcbBaseDllLib->resolve("vSDK_Via_GetPropertyByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, Index, Ckey, Cvalue);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Via_GetViaData(Via _Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide);
int vSDK::vSDK_Via_GetViaData(void* Via, int& NetID, int& PadGroupID, char*& PadName, double& ViaPosX, double& ViaPosY, double& ViaAngle, int& Mirror, int& ViaSide, int& TestPointSide)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Via_GetViaData)(void* Via, int& NetID, int& PadGroupID, char*& PadName, double& ViaPosX, double& ViaPosY, double& ViaAngle, int& Mirror, int& ViaSide, int& TestPointSide);
    vSDK_Via_GetViaData vSDK_function= reinterpret_cast<vSDK_Via_GetViaData>(G_PcbBaseDllLib->resolve("vSDK_Via_GetViaData"));
    if(vSDK_function)
    {
        result = vSDK_function(Via, NetID, PadGroupID, PadName, ViaPosX, ViaPosY, ViaAngle, Mirror, ViaSide, TestPointSide);
    }
    return result;
}

//所有的基础单位都是mm
//注意_ArcOrPoints与_ArcOrPoint是不同的
// VSDK_EXPORT int vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByCircle)(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByCircle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByCircle>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(X, Y, Diameter, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByRectangle)(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByRectangle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByRectangle>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Length, Width, PositiveNegative, Filled, Shape);
    }
    return result;
}

 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
// VSDK_EXPORT int vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByLine)(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByLine vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByLine>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByArc)(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByArc vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByArc>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByArcThreeDrop)(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByArcThreeDrop>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_Shape_CreateArcOrPoints(void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateArcOrPoints)(void*& ArcOrPoints);
    vSDK_Shape_CreateArcOrPoints vSDK_function= reinterpret_cast<vSDK_Shape_CreateArcOrPoints>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateArcOrPoints"));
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
    vSDK_Shape_DestroyArcOrPoints vSDK_function= reinterpret_cast<vSDK_Shape_DestroyArcOrPoints>(G_PcbBaseDllLib->resolve("vSDK_Shape_DestroyArcOrPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArc(ArcOrPoints* _ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);
int vSDK::vSDK_Shape_AddArcOrPointByArc(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPointByArc)(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int& Count);
    vSDK_Shape_AddArcOrPointByArc vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPointByArc>(G_PcbBaseDllLib->resolve("vSDK_Shape_AddArcOrPointByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, CenterX, CenterY, Radius, StartAngle, AngleRotate, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArcThreeDrop(ArcOrPoints* _ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count);
int vSDK::vSDK_Shape_AddArcOrPointByArcThreeDrop(void* ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPointByArcThreeDrop)(void* ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int& Count);
    vSDK_Shape_AddArcOrPointByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPointByArcThreeDrop>(G_PcbBaseDllLib->resolve("vSDK_Shape_AddArcOrPointByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_AddArcOrPoint(ArcOrPoints* _ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count);
int vSDK::vSDK_Shape_AddArcOrPoint(void* ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_AddArcOrPoint)(void* ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int& Count);
    vSDK_Shape_AddArcOrPoint vSDK_function= reinterpret_cast<vSDK_Shape_AddArcOrPoint>(G_PcbBaseDllLib->resolve("vSDK_Shape_AddArcOrPoint"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, ArcOrPointX, ArcOrPointY, ArcRadius, ArcStartAngle, ArcAngleRotate, Count);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetArcOrPointCount(ArcOrPoints* _ArcOrPoints, int &Count);
int vSDK::vSDK_Shape_GetArcOrPointCount(void* ArcOrPoints, int& Count)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointCount)(void* ArcOrPoints, int& Count);
    vSDK_Shape_GetArcOrPointCount vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointCount>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetArcOrPointCount"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, int Index, ArcOrPoint &_ArcOrPoint);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, const int _Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
int vSDK::vSDK_Shape_GetArcOrPointByIndex(void* ArcOrPoints, int Index, double& ArcOrPointX, double& ArcOrPointY, double& ArcOrPointRadius, double& ArcOrPointStartAngle, double& ArcOrPointAngleRotate, int& ArcOrPointType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointByIndex)(void* ArcOrPoints, int Index, double& ArcOrPointX, double& ArcOrPointY, double& ArcOrPointRadius, double& ArcOrPointStartAngle, double& ArcOrPointAngleRotate, int& ArcOrPointType);
    vSDK_Shape_GetArcOrPointByIndex vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointByIndex>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetArcOrPointByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Index, ArcOrPointX, ArcOrPointY, ArcOrPointRadius, ArcOrPointStartAngle, ArcOrPointAngleRotate, ArcOrPointType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByPolygon(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByPolygon)(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByPolygon vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByPolygon>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByPolygon"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, Count, PositiveNegative, Filled, Shape);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CreateShapeByContinuousLine(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double _Width, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByContinuousLine(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, double Width, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByContinuousLine)(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, double Width, void*& Shape);
    vSDK_Shape_CreateShapeByContinuousLine vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByContinuousLine>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByContinuousLine"));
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
int vSDK::vSDK_Shape_CreateShapeByTriangle(void* Points, int Count, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByTriangle)(void* Points, int Count, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByTriangle vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByTriangle>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByTriangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, Count, PositiveNegative, Filled, Shape);
    }
    return result;
}

 //十字线,现仅仅用于参数设置，极性标志图形
// VSDK_EXPORT int vSDK_Shape_CreateShapeByCross(double _dx, double _dy, double _dSize, double _dLinewidth, bool PositiveNegative, bool Filled, Shape* &_Shape);
int vSDK::vSDK_Shape_CreateShapeByCross(double Dx, double Dy, double DSize, double DLinewidth, bool PositiveNegative, bool Filled, void*& Shape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreateShapeByCross)(double Dx, double Dy, double DSize, double DLinewidth, bool PositiveNegative, bool Filled, void*& Shape);
    vSDK_Shape_CreateShapeByCross vSDK_function= reinterpret_cast<vSDK_Shape_CreateShapeByCross>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreateShapeByCross"));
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
    vSDK_Shape_DestroyShape vSDK_function= reinterpret_cast<vSDK_Shape_DestroyShape>(G_PcbBaseDllLib->resolve("vSDK_Shape_DestroyShape"));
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
int vSDK::vSDK_GetArcOrPointsByDiamond(double DWidth, double DHeight, void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByDiamond)(double DWidth, double DHeight, void*& ArcOrPoints);
    vSDK_GetArcOrPointsByDiamond vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByDiamond>(G_PcbBaseDllLib->resolve("vSDK_GetArcOrPointsByDiamond"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, ArcOrPoints);
    }
    return result;
}

 //切角矩形
// VSDK_EXPORT int vSDK_GetArcOrPointsByRectCham(double _dWidth, double _dHeight, double _dChamfer, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByRectCham(double DWidth, double DHeight, double DChamfer, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByRectCham)(double DWidth, double DHeight, double DChamfer, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void*& ArcOrPoints);
    vSDK_GetArcOrPointsByRectCham vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByRectCham>(G_PcbBaseDllLib->resolve("vSDK_GetArcOrPointsByRectCham"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, DChamfer, UpperRight, UpperLeft, LowerLeft, LowerRight, ArcOrPoints);
    }
    return result;
}

 //圆角矩形
// VSDK_EXPORT int vSDK_GetArcOrPointsByRectRound(double _dWidth, double _dHeight, double _dRadius, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByRectRound(double DWidth, double DHeight, double DRadius, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByRectRound)(double DWidth, double DHeight, double DRadius, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void*& ArcOrPoints);
    vSDK_GetArcOrPointsByRectRound vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByRectRound>(G_PcbBaseDllLib->resolve("vSDK_GetArcOrPointsByRectRound"));
    if(vSDK_function)
    {
        result = vSDK_function(DWidth, DHeight, DRadius, UpperRight, UpperLeft, LowerLeft, LowerRight, ArcOrPoints);
    }
    return result;
}

 //六边形
// VSDK_EXPORT int vSDK_GetArcOrPointsByHexagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByHexagon(double DLength, void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByHexagon)(double DLength, void*& ArcOrPoints);
    vSDK_GetArcOrPointsByHexagon vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByHexagon>(G_PcbBaseDllLib->resolve("vSDK_GetArcOrPointsByHexagon"));
    if(vSDK_function)
    {
        result = vSDK_function(DLength, ArcOrPoints);
    }
    return result;
}

 //八边形
// VSDK_EXPORT int vSDK_GetArcOrPointsByOctagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
int vSDK::vSDK_GetArcOrPointsByOctagon(double DLength, void*& ArcOrPoints)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_GetArcOrPointsByOctagon)(double DLength, void*& ArcOrPoints);
    vSDK_GetArcOrPointsByOctagon vSDK_function= reinterpret_cast<vSDK_GetArcOrPointsByOctagon>(G_PcbBaseDllLib->resolve("vSDK_GetArcOrPointsByOctagon"));
    if(vSDK_function)
    {
        result = vSDK_function(DLength, ArcOrPoints);
    }
    return result;
}

 //----------------------------------------------------------
 //"Circle","Rectangle","Line","ContinuousLine","Arc","Polygon"
// VSDK_EXPORT int vSDK_Shape_GetShapeType(Shape* _Shape, char* &_ShapeType);
int vSDK::vSDK_Shape_GetShapeType(void* Shape, char*& ShapeType)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeType)(void* Shape, char*& ShapeType);
    vSDK_Shape_GetShapeType vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeType>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeType"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, ShapeType);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByCircle(Shape* _Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByCircle(void* Shape, double& X, double& Y, double& Diameter, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByCircle)(void* Shape, double& X, double& Y, double& Diameter, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByCircle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByCircle>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByCircle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, X, Y, Diameter, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByRectangle(Shape* _Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByRectangle(void* Shape, double& CenterX, double& CenterY, double& Length, double& Width, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByRectangle)(void* Shape, double& CenterX, double& CenterY, double& Length, double& Width, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByRectangle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByRectangle>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByRectangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, CenterX, CenterY, Length, Width, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByLine(Shape* _Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByLine(void* Shape, double& StartX, double& StartY, double& EndX, double& EndY, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByLine)(void* Shape, double& StartX, double& StartY, double& EndX, double& EndY, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByLine vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByLine>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByContinuousLine(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByContinuousLine(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetArcOrPointsByContinuousLine(void* Shape, void*& ArcOrPoints, int& Count, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointsByContinuousLine)(void* Shape, void*& ArcOrPoints, int& Count, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetArcOrPointsByContinuousLine vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointsByContinuousLine>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetArcOrPointsByContinuousLine"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, ArcOrPoints, Count, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //圆弧起始弧度：StartAngle,起始角度除以180.0乘以PI
 //圆弧旋转弧度：AngleRotate,旋转角度除以180.0乘以PI，正值代表逆时针，负值代表顺时针
// VSDK_EXPORT int vSDK_Shape_GetShapeDataByArc(Shape* _Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByArc(void* Shape, double& CenterX, double& CenterY, double& Radius, double& StartAngle, double& AngleRotate, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByArc)(void* Shape, double& CenterX, double& CenterY, double& Radius, double& StartAngle, double& AngleRotate, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByArc vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByArc>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByArc"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByArcThreeDrop(Shape* _Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByArcThreeDrop(void* Shape, double& StartX, double& StartY, double& ArcPointX, double& ArcPointY, double& EndX, double& EndY, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByArcThreeDrop)(void* Shape, double& StartX, double& StartY, double& ArcPointX, double& ArcPointY, double& EndX, double& EndY, double& LineLength, double& LineWidth, bool& IsRectangle, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByArcThreeDrop vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByArcThreeDrop>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByArcThreeDrop"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, StartX, StartY, ArcPointX, ArcPointY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
    }
    return result;
}

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByPolygon(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, bool &PositiveNegative, bool &Filled);
// VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByPolygon(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetArcOrPointsByPolygon(void* Shape, void*& ArcOrPoints, int& Count, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetArcOrPointsByPolygon)(void* Shape, void*& ArcOrPoints, int& Count, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetArcOrPointsByPolygon vSDK_function= reinterpret_cast<vSDK_Shape_GetArcOrPointsByPolygon>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetArcOrPointsByPolygon"));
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
int vSDK::vSDK_Shape_GetShapeDataByTriangle(void* Shape, void*& Points, int& Count, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByTriangle)(void* Shape, void*& Points, int& Count, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByTriangle vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByTriangle>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByTriangle"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, Points, Count, PositiveNegative, Filled);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetShapeDataByCross(Shape* _Shape, double &_dX, double &_dY, double &_dSize, double &LineWidth, bool &PositiveNegative, bool &Filled);
int vSDK::vSDK_Shape_GetShapeDataByCross(void* Shape, double& DX, double& DY, double& DSize, double& LineWidth, bool& PositiveNegative, bool& Filled)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeDataByCross)(void* Shape, double& DX, double& DY, double& DSize, double& LineWidth, bool& PositiveNegative, bool& Filled);
    vSDK_Shape_GetShapeDataByCross vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeDataByCross>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeDataByCross"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, DX, DY, DSize, LineWidth, PositiveNegative, Filled);
    }
    return result;
}

 //创建线段点集合
// VSDK_EXPORT int vSDK_Shape_CreatePoints(void* &_Points);
int vSDK::vSDK_Shape_CreatePoints(void*& Points)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CreatePoints)(void*& Points);
    vSDK_Shape_CreatePoints vSDK_function= reinterpret_cast<vSDK_Shape_CreatePoints>(G_PcbBaseDllLib->resolve("vSDK_Shape_CreatePoints"));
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
    vSDK_Shape_DestroyPoints vSDK_function= reinterpret_cast<vSDK_Shape_DestroyPoints>(G_PcbBaseDllLib->resolve("vSDK_Shape_DestroyPoints"));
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
    vSDK_Shape_SetPointsData vSDK_function= reinterpret_cast<vSDK_Shape_SetPointsData>(G_PcbBaseDllLib->resolve("vSDK_Shape_SetPointsData"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, DX, DY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetPointsCount(void* _Points, int &_PointsCount);
int vSDK::vSDK_Shape_GetPointsCount(void* Points, int& PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetPointsCount)(void* Points, int& PointsCount);
    vSDK_Shape_GetPointsCount vSDK_function= reinterpret_cast<vSDK_Shape_GetPointsCount>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetPointsCount"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, PointsCount);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_GetPointByIndex(void* _Points, const int _iIndex, double &_dX, double &_dY);
int vSDK::vSDK_Shape_GetPointByIndex(void* Points, int IIndex, double& DX, double& DY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetPointByIndex)(void* Points, int IIndex, double& DX, double& DY);
    vSDK_Shape_GetPointByIndex vSDK_function= reinterpret_cast<vSDK_Shape_GetPointByIndex>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetPointByIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, IIndex, DX, DY);
    }
    return result;
}

 //连续线（含圆弧），多边形（含圆弧）转线段
// VSDK_EXPORT int vSDK_ContinuousLineOrPolygon_To_Points(Shape* _Shape, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
int vSDK::vSDK_ContinuousLineOrPolygon_To_Points(void* Shape, double Degreeofaccuracy, void* Points, int& PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ContinuousLineOrPolygon_To_Points)(void* Shape, double Degreeofaccuracy, void* Points, int& PointsCount);
    vSDK_ContinuousLineOrPolygon_To_Points vSDK_function= reinterpret_cast<vSDK_ContinuousLineOrPolygon_To_Points>(G_PcbBaseDllLib->resolve("vSDK_ContinuousLineOrPolygon_To_Points"));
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
int vSDK::vSDK_ArcOrPoints_To_Points(void* ArcOrPoints, int ICount, double Degreeofaccuracy, void* Points, int& PointsCount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcOrPoints_To_Points)(void* ArcOrPoints, int ICount, double Degreeofaccuracy, void* Points, int& PointsCount);
    vSDK_ArcOrPoints_To_Points vSDK_function= reinterpret_cast<vSDK_ArcOrPoints_To_Points>(G_PcbBaseDllLib->resolve("vSDK_ArcOrPoints_To_Points"));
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
int vSDK::vSDK_Shape_GetShapeBox(void* Shape, double& MinX, double& MinY, double& MaxX, double& MaxY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeBox)(void* Shape, double& MinX, double& MinY, double& MaxX, double& MaxY);
    vSDK_Shape_GetShapeBox vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeBox>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeBox"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, MinX, MinY, MaxX, MaxY);
    }
    return result;
}

 //获取Shape的面积
// VSDK_EXPORT int vSDK_Shape_GetShapeArea(Shape* _Shape, double &_Area);
int vSDK::vSDK_Shape_GetShapeArea(void* Shape, double& Area)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_GetShapeArea)(void* Shape, double& Area);
    vSDK_Shape_GetShapeArea vSDK_function= reinterpret_cast<vSDK_Shape_GetShapeArea>(G_PcbBaseDllLib->resolve("vSDK_Shape_GetShapeArea"));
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
int vSDK::vSDK_Shape_Transform(void* Shape, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, void*& TfShape)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_Transform)(void* Shape, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, void*& TfShape);
    vSDK_Shape_Transform vSDK_function= reinterpret_cast<vSDK_Shape_Transform>(G_PcbBaseDllLib->resolve("vSDK_Shape_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, IMirror, DAngleRot, DOffsetX, DOffsetY, TfShape);
    }
    return result;
}

 //单点变换,double &_dX, double &_dY：需变换的坐标值，变换后的坐标值
// VSDK_EXPORT int vSDK_Point_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double &_dNewX, double &_dNewY);
int vSDK::vSDK_Point_Transform(int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double& DNewX, double& DNewY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Point_Transform)(int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double& DNewX, double& DNewY);
    vSDK_Point_Transform vSDK_function= reinterpret_cast<vSDK_Point_Transform>(G_PcbBaseDllLib->resolve("vSDK_Point_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(IMirror, DAngleRot, DOffsetX, DOffsetY, DX, DY, DNewX, DNewY);
    }
    return result;
}

 //double _dX, double _dY //圆弧中心坐标
 //double _angle_start; //圆弧结点起始弧度;
 //double _angle_Rot; //圆弧旋转弧度（正值：逆时针;负值：顺时针）;
 //double _radius; //圆弧半径
// VSDK_EXPORT int vSDK_ArcPoint_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double _angle_start, double _angle_Rot, double _radius, double &_dNewX, double &_dNewY, double &_New_angle_start, double &_New_angle_Rot);
int vSDK::vSDK_ArcPoint_Transform(int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double Anglestart, double AngleRot, double Radius, double& DNewX, double& DNewY, double& Newanglestart, double& NewangleRot)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcPoint_Transform)(int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double Anglestart, double AngleRot, double Radius, double& DNewX, double& DNewY, double& Newanglestart, double& NewangleRot);
    vSDK_ArcPoint_Transform vSDK_function= reinterpret_cast<vSDK_ArcPoint_Transform>(G_PcbBaseDllLib->resolve("vSDK_ArcPoint_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(IMirror, DAngleRot, DOffsetX, DOffsetY, DX, DY, Anglestart, AngleRot, Radius, DNewX, DNewY, Newanglestart, NewangleRot);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Points_Transform(void* _Points, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
int vSDK::vSDK_Points_Transform(void* Points, int ICount, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Points_Transform)(void* Points, int ICount, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);
    vSDK_Points_Transform vSDK_function= reinterpret_cast<vSDK_Points_Transform>(G_PcbBaseDllLib->resolve("vSDK_Points_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, ICount, IMirror, DAngleRot, DOffsetX, DOffsetY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_ArcPoints_Transform(ArcOrPoints* _ArcOrPoints, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
int vSDK::vSDK_ArcPoints_Transform(void* ArcOrPoints, int ICount, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_ArcPoints_Transform)(void* ArcOrPoints, int ICount, int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);
    vSDK_ArcPoints_Transform vSDK_function= reinterpret_cast<vSDK_ArcPoints_Transform>(G_PcbBaseDllLib->resolve("vSDK_ArcPoints_Transform"));
    if(vSDK_function)
    {
        result = vSDK_function(ArcOrPoints, ICount, IMirror, DAngleRot, DOffsetX, DOffsetY);
    }
    return result;
}

// VSDK_EXPORT int vSDK_CheckPointsIsRect(void* _Points, const int _iCount, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
int vSDK::vSDK_CheckPointsIsRect(void* Points, int ICount, bool& IsRect, double& Cx, double& Cy, double& Length, double& Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_CheckPointsIsRect)(void* Points, int ICount, bool& IsRect, double& Cx, double& Cy, double& Length, double& Width);
    vSDK_CheckPointsIsRect vSDK_function= reinterpret_cast<vSDK_CheckPointsIsRect>(G_PcbBaseDllLib->resolve("vSDK_CheckPointsIsRect"));
    if(vSDK_function)
    {
        result = vSDK_function(Points, ICount, IsRect, Cx, Cy, Length, Width);
    }
    return result;
}

// VSDK_EXPORT int vSDK_Shape_CheckShapeIsRect(Shape* _Shape, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
int vSDK::vSDK_Shape_CheckShapeIsRect(void* Shape, bool& IsRect, double& Cx, double& Cy, double& Length, double& Width)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Shape_CheckShapeIsRect)(void* Shape, bool& IsRect, double& Cx, double& Cy, double& Length, double& Width);
    vSDK_Shape_CheckShapeIsRect vSDK_function= reinterpret_cast<vSDK_Shape_CheckShapeIsRect>(G_PcbBaseDllLib->resolve("vSDK_Shape_CheckShapeIsRect"));
    if(vSDK_function)
    {
        result = vSDK_function(Shape, IsRect, Cx, Cy, Length, Width);
    }
    return result;
}

 //线转连续的轮廓化点
 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
// VSDK_EXPORT int vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, void* _Points, int &_iCount);
int vSDK::vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, void* Points, int& ICount)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_LineToContinuousPoints)(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, void* Points, int& ICount);
    vSDK_LineToContinuousPoints vSDK_function= reinterpret_cast<vSDK_LineToContinuousPoints>(G_PcbBaseDllLib->resolve("vSDK_LineToContinuousPoints"));
    if(vSDK_function)
    {
        result = vSDK_function(StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, Points, ICount);
    }
    return result;
}

    //设置获取显示对象回调函数
//VSDK_EXPORT int vSDK_Display_DisplayObjectCallBack(void *pDisplayObjectCallBack);
int vSDK::vSDK_Display_DisplayObjectCallBack(void* PDisplayObjectCallBack)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_DisplayObjectCallBack)(void* PDisplayObjectCallBack);
    vSDK_Display_DisplayObjectCallBack vSDK_function= reinterpret_cast<vSDK_Display_DisplayObjectCallBack>(G_PcbBaseDllLib->resolve("vSDK_Display_DisplayObjectCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(PDisplayObjectCallBack);
    }
    return result;
}

    //设置起点显示状态
//VSDK_EXPORT int vSDK_Display_SetOrign(bool bIsDisplayIn);
int vSDK::vSDK_Display_SetOrign(bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetOrign)(bool BIsDisplayIn);
    vSDK_Display_SetOrign vSDK_function= reinterpret_cast<vSDK_Display_SetOrign>(G_PcbBaseDllLib->resolve("vSDK_Display_SetOrign"));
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
    vSDK_Display_GetOrign vSDK_function= reinterpret_cast<vSDK_Display_GetOrign>(G_PcbBaseDllLib->resolve("vSDK_Display_GetOrign"));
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
    vSDK_Display_SetOriginSize vSDK_function= reinterpret_cast<vSDK_Display_SetOriginSize>(G_PcbBaseDllLib->resolve("vSDK_Display_SetOriginSize"));
    if(vSDK_function)
    {
        result = vSDK_function(NValueIn);
    }
    return result;
}

    //获取起点大小
//VSDK_EXPORT int vSDK_Display_GetOriginSize(int *pnValueIn);
int vSDK::vSDK_Display_GetOriginSize(int *PnValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetOriginSize)(int *PnValueIn);
    vSDK_Display_GetOriginSize vSDK_function= reinterpret_cast<vSDK_Display_GetOriginSize>(G_PcbBaseDllLib->resolve("vSDK_Display_GetOriginSize"));
    if(vSDK_function)
    {
        result = vSDK_function(PnValueIn);
    }
    return result;
}

    //设置起点颜色
//VSDK_EXPORT int vSDK_Display_SetOriginColor(TAG_COLOR tagColorIn);
int vSDK::vSDK_Display_SetOriginColor(TAG_COLOR TagColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetOriginColor)(TAG_COLOR TagColorIn);
    vSDK_Display_SetOriginColor vSDK_function= reinterpret_cast<vSDK_Display_SetOriginColor>(G_PcbBaseDllLib->resolve("vSDK_Display_SetOriginColor"));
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
    vSDK_Display_GetOriginColor vSDK_function= reinterpret_cast<vSDK_Display_GetOriginColor>(G_PcbBaseDllLib->resolve("vSDK_Display_GetOriginColor"));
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
    vSDK_Display_SetCurrorSize vSDK_function= reinterpret_cast<vSDK_Display_SetCurrorSize>(G_PcbBaseDllLib->resolve("vSDK_Display_SetCurrorSize"));
    if(vSDK_function)
    {
        result = vSDK_function(NValueIn);
    }
    return result;
}

    //获取光标大小
//VSDK_EXPORT int vSDK_Display_GetCurrorSize(int *pnValueIn);
int vSDK::vSDK_Display_GetCurrorSize(int *PnValueIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetCurrorSize)(int *PnValueIn);
    vSDK_Display_GetCurrorSize vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorSize>(G_PcbBaseDllLib->resolve("vSDK_Display_GetCurrorSize"));
    if(vSDK_function)
    {
        result = vSDK_function(PnValueIn);
    }
    return result;
}

    //设置光标颜色
//VSDK_EXPORT int vSDK_Display_SetCurrorColor(TAG_COLOR tagColorIn);
int vSDK::vSDK_Display_SetCurrorColor(TAG_COLOR TagColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetCurrorColor)(TAG_COLOR TagColorIn);
    vSDK_Display_SetCurrorColor vSDK_function= reinterpret_cast<vSDK_Display_SetCurrorColor>(G_PcbBaseDllLib->resolve("vSDK_Display_SetCurrorColor"));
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
    vSDK_Display_GetCurrorColor vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorColor>(G_PcbBaseDllLib->resolve("vSDK_Display_GetCurrorColor"));
    if(vSDK_function)
    {
        result = vSDK_function(PtagColorOut);
    }
    return result;
}

    //0# 元件ID 元件引脚数量， 元件引脚ID 1# 主体颜色，和显示状态 2# 外框颜色，和显示状态 3# 元件名称颜色，和显示状态 4# 极性颜色，和显示状态 5# 引脚颜色，和显示状态 6# 引脚名称颜色，和显示状态 7# 第一脚颜色，和显示状态 8# 引脚孔，和显示状态
//VSDK_EXPORT int vSDK_Display_Highlight2Parts(int nPartCountIn, int *aryPartIdsIn, TAG_COLOR tagBodyColorIn, bool bIsBodyDisplayIn, TAG_COLOR tagOutlineColorIn, bool bIsOutlineDisplayIn, TAG_COLOR tagPartTextColorIn, bool bIsPartTextDisplayIn, TAG_COLOR tagPolarityColor, bool bIsPolarityDisplayIn, TAG_COLOR tagPinColorIn, bool bIsPinDisplay, TAG_COLOR tagPinTextColorIn, bool bIsTextDisplayIn, TAG_COLOR tagFirstPinColorIn, bool bIsFirstPinDisplayIn, TAG_COLOR tagPinDrillColorIn, bool bIsPinDrillDisplayIn);
int vSDK::vSDK_Display_Highlight2Parts(int NPartCountIn, int *AryPartIdsIn, TAG_COLOR TagBodyColorIn, bool BIsBodyDisplayIn, TAG_COLOR TagOutlineColorIn, bool BIsOutlineDisplayIn, TAG_COLOR TagPartTextColorIn, bool BIsPartTextDisplayIn, TAG_COLOR TagPolarityColor, bool BIsPolarityDisplayIn, TAG_COLOR TagPinColorIn, bool BIsPinDisplay, TAG_COLOR TagPinTextColorIn, bool BIsTextDisplayIn, TAG_COLOR TagFirstPinColorIn, bool BIsFirstPinDisplayIn, TAG_COLOR TagPinDrillColorIn, bool BIsPinDrillDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Parts)(int NPartCountIn, int *AryPartIdsIn, TAG_COLOR TagBodyColorIn, bool BIsBodyDisplayIn, TAG_COLOR TagOutlineColorIn, bool BIsOutlineDisplayIn, TAG_COLOR TagPartTextColorIn, bool BIsPartTextDisplayIn, TAG_COLOR TagPolarityColor, bool BIsPolarityDisplayIn, TAG_COLOR TagPinColorIn, bool BIsPinDisplay, TAG_COLOR TagPinTextColorIn, bool BIsTextDisplayIn, TAG_COLOR TagFirstPinColorIn, bool BIsFirstPinDisplayIn, TAG_COLOR TagPinDrillColorIn, bool BIsPinDrillDisplayIn);
    vSDK_Display_Highlight2Parts vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Parts>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2Parts"));
    if(vSDK_function)
    {
        result = vSDK_function(NPartCountIn, AryPartIdsIn, TagBodyColorIn, BIsBodyDisplayIn, TagOutlineColorIn, BIsOutlineDisplayIn, TagPartTextColorIn, BIsPartTextDisplayIn, TagPolarityColor, BIsPolarityDisplayIn, TagPinColorIn, BIsPinDisplay, TagPinTextColorIn, BIsTextDisplayIn, TagFirstPinColorIn, BIsFirstPinDisplayIn, TagPinDrillColorIn, BIsPinDrillDisplayIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Parts();
int vSDK::vSDK_Display_UnHighlight2Parts()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Parts)();
    vSDK_Display_UnHighlight2Parts vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Parts>(G_PcbBaseDllLib->resolve("vSDK_Display_UnHighlight2Parts"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 1# 通过拼接信息查询到元件 元件.引脚
//VSDK_EXPORT int vSDK_Display_Highlight2PinsByFind(int nLayerIdIn, char *pcPartPinIdIn,TAG_COLOR tagPinColorIn);
int vSDK::vSDK_Display_Highlight2PinsByFind(int NLayerIdIn, const char* PcPartPinIdIn, TAG_COLOR TagPinColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2PinsByFind)(int NLayerIdIn, const char* PcPartPinIdIn, TAG_COLOR TagPinColorIn);
    vSDK_Display_Highlight2PinsByFind vSDK_function= reinterpret_cast<vSDK_Display_Highlight2PinsByFind>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2PinsByFind"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, PcPartPinIdIn, TagPinColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_Highlight2Pins(int nLayerIdIn, int nPartIdIn, int nHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR tagPartPinColorIn);
int vSDK::vSDK_Display_Highlight2Pins(int NLayerIdIn, int NPartIdIn, int NHightPartPinIdCountIn, int *AryPartPinIdsIn, TAG_COLOR TagPartPinColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Pins)(int NLayerIdIn, int NPartIdIn, int NHightPartPinIdCountIn, int *AryPartPinIdsIn, TAG_COLOR TagPartPinColorIn);
    vSDK_Display_Highlight2Pins vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Pins>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2Pins"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NPartIdIn, NHightPartPinIdCountIn, AryPartPinIdsIn, TagPartPinColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Pins();
int vSDK::vSDK_Display_UnHighlight2Pins()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Pins)();
    vSDK_Display_UnHighlight2Pins vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Pins>(G_PcbBaseDllLib->resolve("vSDK_Display_UnHighlight2Pins"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 1# 高亮网络数量，信号网络ID 2# 高亮颜色
//VSDK_EXPORT int vSDK_Display_Highlight2Signals(int nLayerIdIn, int nNetIdCountIn, int *aryNetIds, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2Signals(int NLayerIdIn, int NNetIdCountIn, int *AryNetIds, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2Signals)(int NLayerIdIn, int NNetIdCountIn, int *AryNetIds, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2Signals vSDK_function= reinterpret_cast<vSDK_Display_Highlight2Signals>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2Signals"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NNetIdCountIn, AryNetIds, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Signals();
int vSDK::vSDK_Display_UnHighlight2Signals()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Signals)();
    vSDK_Display_UnHighlight2Signals vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Signals>(G_PcbBaseDllLib->resolve("vSDK_Display_UnHighlight2Signals"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# 层ID 1# 高亮特征数量 2# 3# 高亮特征下标，和颜色
//VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectIndex(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2FeaturesByObjectIndex(int NLayerIdIn, int NFeatureIndexCountIn, int *AryFeatureIndexs, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2FeaturesByObjectIndex)(int NLayerIdIn, int NFeatureIndexCountIn, int *AryFeatureIndexs, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2FeaturesByObjectIndex vSDK_function= reinterpret_cast<vSDK_Display_Highlight2FeaturesByObjectIndex>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2FeaturesByObjectIndex"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NFeatureIndexCountIn, AryFeatureIndexs, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectId(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
int vSDK::vSDK_Display_Highlight2FeaturesByObjectId(int NLayerIdIn, int NFeatureIndexCountIn, int *AryFeatureIndexs, TAG_COLOR TagNetColorIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Highlight2FeaturesByObjectId)(int NLayerIdIn, int NFeatureIndexCountIn, int *AryFeatureIndexs, TAG_COLOR TagNetColorIn);
    vSDK_Display_Highlight2FeaturesByObjectId vSDK_function= reinterpret_cast<vSDK_Display_Highlight2FeaturesByObjectId>(G_PcbBaseDllLib->resolve("vSDK_Display_Highlight2FeaturesByObjectId"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerIdIn, NFeatureIndexCountIn, AryFeatureIndexs, TagNetColorIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_UnHighlight2Features();
int vSDK::vSDK_Display_UnHighlight2Features()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_UnHighlight2Features)();
    vSDK_Display_UnHighlight2Features vSDK_function= reinterpret_cast<vSDK_Display_UnHighlight2Features>(G_PcbBaseDllLib->resolve("vSDK_Display_UnHighlight2Features"));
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
    vSDK_Display_Goto vSDK_function= reinterpret_cast<vSDK_Display_Goto>(G_PcbBaseDllLib->resolve("vSDK_Display_Goto"));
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
    vSDK_Display_Refresh vSDK_function= reinterpret_cast<vSDK_Display_Refresh>(G_PcbBaseDllLib->resolve("vSDK_Display_Refresh"));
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
    vSDK_Display_SetLayer vSDK_function= reinterpret_cast<vSDK_Display_SetLayer>(G_PcbBaseDllLib->resolve("vSDK_Display_SetLayer"));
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
    vSDK_Display_ReloadLayer vSDK_function= reinterpret_cast<vSDK_Display_ReloadLayer>(G_PcbBaseDllLib->resolve("vSDK_Display_ReloadLayer"));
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
    vSDK_Display_GetLayer vSDK_function= reinterpret_cast<vSDK_Display_GetLayer>(G_PcbBaseDllLib->resolve("vSDK_Display_GetLayer"));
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
    vSDK_Display_SetLayerColor vSDK_function= reinterpret_cast<vSDK_Display_SetLayerColor>(G_PcbBaseDllLib->resolve("vSDK_Display_SetLayerColor"));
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
    vSDK_Display_GetLayerColor vSDK_function= reinterpret_cast<vSDK_Display_GetLayerColor>(G_PcbBaseDllLib->resolve("vSDK_Display_GetLayerColor"));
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
    vSDK_Display_SetUnit vSDK_function= reinterpret_cast<vSDK_Display_SetUnit>(G_PcbBaseDllLib->resolve("vSDK_Display_SetUnit"));
    if(vSDK_function)
    {
        result = vSDK_function(NUnitTypeIn);
    }
    return result;
}

    //获取单位类型 1mm 2mil 3inch
//VSDK_EXPORT int vSDK_Display_GetUnit(int *pnUnitTypeOut);
int vSDK::vSDK_Display_GetUnit(int *PnUnitTypeOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetUnit)(int *PnUnitTypeOut);
    vSDK_Display_GetUnit vSDK_function= reinterpret_cast<vSDK_Display_GetUnit>(G_PcbBaseDllLib->resolve("vSDK_Display_GetUnit"));
    if(vSDK_function)
    {
        result = vSDK_function(PnUnitTypeOut);
    }
    return result;
}

    //放大
//VSDK_EXPORT int vSDK_Display_ZoomIn();
int vSDK::vSDK_Display_ZoomIn()
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ZoomIn)();
    vSDK_Display_ZoomIn vSDK_function= reinterpret_cast<vSDK_Display_ZoomIn>(G_PcbBaseDllLib->resolve("vSDK_Display_ZoomIn"));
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
    vSDK_Display_ZoomOut vSDK_function= reinterpret_cast<vSDK_Display_ZoomOut>(G_PcbBaseDllLib->resolve("vSDK_Display_ZoomOut"));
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
    vSDK_Display_ZoomWindows vSDK_function= reinterpret_cast<vSDK_Display_ZoomWindows>(G_PcbBaseDllLib->resolve("vSDK_Display_ZoomWindows"));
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
    vSDK_Display_ZoomHome vSDK_function= reinterpret_cast<vSDK_Display_ZoomHome>(G_PcbBaseDllLib->resolve("vSDK_Display_ZoomHome"));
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
    vSDK_Display_SetAngle vSDK_function= reinterpret_cast<vSDK_Display_SetAngle>(G_PcbBaseDllLib->resolve("vSDK_Display_SetAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(NAngleTypeIn);
    }
    return result;
}

    //获取角度 1:0 2:90 3:180 4:270
//VSDK_EXPORT int vSDK_Display_GetAngle(int *pnAngleTypeOut);
int vSDK::vSDK_Display_GetAngle(int *PnAngleTypeOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetAngle)(int *PnAngleTypeOut);
    vSDK_Display_GetAngle vSDK_function= reinterpret_cast<vSDK_Display_GetAngle>(G_PcbBaseDllLib->resolve("vSDK_Display_GetAngle"));
    if(vSDK_function)
    {
        result = vSDK_function(PnAngleTypeOut);
    }
    return result;
}

    //设置正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
//VSDK_EXPORT int vSDK_Display_SetSide(int nSideIn);
int vSDK::vSDK_Display_SetSide(int NSideIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSide)(int NSideIn);
    vSDK_Display_SetSide vSDK_function= reinterpret_cast<vSDK_Display_SetSide>(G_PcbBaseDllLib->resolve("vSDK_Display_SetSide"));
    if(vSDK_function)
    {
        result = vSDK_function(NSideIn);
    }
    return result;
}

    //获取正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
//VSDK_EXPORT int vSDK_Display_GetSide(int *pnSideout);
int vSDK::vSDK_Display_GetSide(int *PnSideout)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSide)(int *PnSideout);
    vSDK_Display_GetSide vSDK_function= reinterpret_cast<vSDK_Display_GetSide>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSide"));
    if(vSDK_function)
    {
        result = vSDK_function(PnSideout);
    }
    return result;
}

    //设置元件显示状态 false:不显示 true:显示
//VSDK_EXPORT int vSDK_Display_SetPartDisplay(bool bIsDisplayIn);
int vSDK::vSDK_Display_SetPartDisplay(bool BIsDisplayIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPartDisplay)(bool BIsDisplayIn);
    vSDK_Display_SetPartDisplay vSDK_function= reinterpret_cast<vSDK_Display_SetPartDisplay>(G_PcbBaseDllLib->resolve("vSDK_Display_SetPartDisplay"));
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
    vSDK_Display_GetPartDisplay vSDK_function= reinterpret_cast<vSDK_Display_GetPartDisplay>(G_PcbBaseDllLib->resolve("vSDK_Display_GetPartDisplay"));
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
    vSDK_Display_Measure vSDK_function= reinterpret_cast<vSDK_Display_Measure>(G_PcbBaseDllLib->resolve("vSDK_Display_Measure"));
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
    vSDK_Display_SetObjectMode vSDK_function= reinterpret_cast<vSDK_Display_SetObjectMode>(G_PcbBaseDllLib->resolve("vSDK_Display_SetObjectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(NObjectModeIn);
    }
    return result;
}

    //获取绘制模式
//VSDK_EXPORT int vSDK_Display_GetObjectMode(int *pnObjectModeIn);
int vSDK::vSDK_Display_GetObjectMode(int *PnObjectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetObjectMode)(int *PnObjectModeIn);
    vSDK_Display_GetObjectMode vSDK_function= reinterpret_cast<vSDK_Display_GetObjectMode>(G_PcbBaseDllLib->resolve("vSDK_Display_GetObjectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(PnObjectModeIn);
    }
    return result;
}

    //设置选择模式
//VSDK_EXPORT int vSDK_Display_SetSelectMode(int nSelectModeIn);
int vSDK::vSDK_Display_SetSelectMode(int NSelectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSelectMode)(int NSelectModeIn);
    vSDK_Display_SetSelectMode vSDK_function= reinterpret_cast<vSDK_Display_SetSelectMode>(G_PcbBaseDllLib->resolve("vSDK_Display_SetSelectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(NSelectModeIn);
    }
    return result;
}

    //获取绘制模式
//VSDK_EXPORT int vSDK_Display_GetSelectMode(int *pnSelectModeIn);
int vSDK::vSDK_Display_GetSelectMode(int *PnSelectModeIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetSelectMode)(int *PnSelectModeIn);
    vSDK_Display_GetSelectMode vSDK_function= reinterpret_cast<vSDK_Display_GetSelectMode>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSelectMode"));
    if(vSDK_function)
    {
        result = vSDK_function(PnSelectModeIn);
    }
    return result;
}

//VSDK_EXPORT int vSKD_Display_GetDisplayObject(void **pDisplayObjectOut);
int vSDK::vSKD_Display_GetDisplayObject(void** PDisplayObjectOut)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSKD_Display_GetDisplayObject)(void** PDisplayObjectOut);
    vSKD_Display_GetDisplayObject vSDK_function= reinterpret_cast<vSKD_Display_GetDisplayObject>(G_PcbBaseDllLib->resolve("vSKD_Display_GetDisplayObject"));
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
    vSDK_Display_GetSelectPartObject vSDK_function= reinterpret_cast<vSDK_Display_GetSelectPartObject>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSelectPartObject"));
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
    vSDK_Display_GetSelectPartPinsObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectPartPinsObjects>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSelectPartPinsObjects"));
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
    vSDK_Display_GetSelectSignalsObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectSignalsObjects>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSelectSignalsObjects"));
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
    vSDK_Display_GetSelectFeatureObjects vSDK_function= reinterpret_cast<vSDK_Display_GetSelectFeatureObjects>(G_PcbBaseDllLib->resolve("vSDK_Display_GetSelectFeatureObjects"));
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
    vSDK_Display_SelectedPcbListBoardByIndex vSDK_function= reinterpret_cast<vSDK_Display_SelectedPcbListBoardByIndex>(G_PcbBaseDllLib->resolve("vSDK_Display_SelectedPcbListBoardByIndex"));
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
    vSDK_Display_SetMulipleShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetMulipleShapeButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetMulipleShapeButtonStatus"));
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
    vSDK_Display_SetPolygonShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetPolygonShapeButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetPolygonShapeButtonStatus"));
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
    vSDK_Display_SetPadShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetPadShapeButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetPadShapeButtonStatus"));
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
    vSDK_Display_SetLineShapeButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetLineShapeButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetLineShapeButtonStatus"));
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
    vSDK_Display_SetFlashButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetFlashButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetFlashButtonStatus"));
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
    vSDK_Display_SetMeasureButtonStatus vSDK_function= reinterpret_cast<vSDK_Display_SetMeasureButtonStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetMeasureButtonStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(NMeasureButtonStatusIn);
    }
    return result;
}

    //pvblist切换board 下标从0开始
//VSDK_EXPORT int vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn,bool bIsShowIn);
int vSDK::vSDK_Display_AutoDisplayLayerByLayerName(const char* PlayerNameIn, bool BIsShowIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_AutoDisplayLayerByLayerName)(const char* PlayerNameIn, bool BIsShowIn);
    vSDK_Display_AutoDisplayLayerByLayerName vSDK_function= reinterpret_cast<vSDK_Display_AutoDisplayLayerByLayerName>(G_PcbBaseDllLib->resolve("vSDK_Display_AutoDisplayLayerByLayerName"));
    if(vSDK_function)
    {
        result = vSDK_function(PlayerNameIn, BIsShowIn);
    }
    return result;
}

    //设置元件配置
//VSDK_EXPORT int vSDK_Display_PartSetting(PTAG_PART_SETTING pPartSettingIn);
int vSDK::vSDK_Display_PartSetting(void* PPartSettingIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_PartSetting)(void* PPartSettingIn);
    vSDK_Display_PartSetting vSDK_function= reinterpret_cast<vSDK_Display_PartSetting>(G_PcbBaseDllLib->resolve("vSDK_Display_PartSetting"));
    if(vSDK_function)
    {
        result = vSDK_function(PPartSettingIn);
    }
    return result;
}

    //设置回调：鼠标选择操作后通知设置的该回调函数
//VSDK_EXPORT int vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn);
int vSDK::vSDK_Display_SetSelectedCallBack(void* PCallbackBySelectedIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetSelectedCallBack)(void* PCallbackBySelectedIn);
    vSDK_Display_SetSelectedCallBack vSDK_function= reinterpret_cast<vSDK_Display_SetSelectedCallBack>(G_PcbBaseDllLib->resolve("vSDK_Display_SetSelectedCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(PCallbackBySelectedIn);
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
    vSDK_Display_StopCustomPainter vSDK_function= reinterpret_cast<vSDK_Display_StopCustomPainter>(G_PcbBaseDllLib->resolve("vSDK_Display_StopCustomPainter"));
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
    vSDK_Display_StartCustomPainter vSDK_function= reinterpret_cast<vSDK_Display_StartCustomPainter>(G_PcbBaseDllLib->resolve("vSDK_Display_StartCustomPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# std::vector<TAG_PREVIEWSHAPE_DATA> * 1# std::vector<PartDrawText> * 2# std::map<int, TAG_COLOR> int:DShapeGroup.pad_trace_polygon字段指定颜色类型 3# std::map<int, TAG_COLOR> int:PartDrawText.type字段指定颜色类型
//VSDK_EXPORT int vSDK_Display_SetCustomPaintedDatas(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn);
int vSDK::vSDK_Display_SetCustomPaintedDatas(void* PVPaintedDatasIn, void* PMapPaintedDatasConfigIn, void* PVTextDatasIn, void* PMapTextDatasConfigIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetCustomPaintedDatas)(void* PVPaintedDatasIn, void* PMapPaintedDatasConfigIn, void* PVTextDatasIn, void* PMapTextDatasConfigIn);
    vSDK_Display_SetCustomPaintedDatas vSDK_function= reinterpret_cast<vSDK_Display_SetCustomPaintedDatas>(G_PcbBaseDllLib->resolve("vSDK_Display_SetCustomPaintedDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PVPaintedDatasIn, PMapPaintedDatasConfigIn, PVTextDatasIn, PMapTextDatasConfigIn);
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
    vSDK_Display_StopPreviewPainter vSDK_function= reinterpret_cast<vSDK_Display_StopPreviewPainter>(G_PcbBaseDllLib->resolve("vSDK_Display_StopPreviewPainter"));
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
    vSDK_Display_StartPreviewPainter vSDK_function= reinterpret_cast<vSDK_Display_StartPreviewPainter>(G_PcbBaseDllLib->resolve("vSDK_Display_StartPreviewPainter"));
    if(vSDK_function)
    {
        result = vSDK_function();
    }
    return result;
}

    //0# std::vector<DShapeGroup> *pvCustomPaintedShapeDatasIn 1# 绘制图形颜色 2# std::vector<PartDrawText> *pvCustomPaintedTextDatasIn 3# 绘制字体颜色 4# 5# 设置预览图形/图形配置/文字/文字配置 dblMouseflowPositionXIn、dblMouseflowPositionYIn 鼠标跟随的图形x、y坐标
//VSDK_EXPORT int vSDK_Display_SetPreviewPaintedDatas(void *pVShpaePaintedDatasIn, TAG_COLOR tagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR tagTextPaintedColorIn, double dblMouseflowPositionXIn, double dblMouseflowPositionYIn);
int vSDK::vSDK_Display_SetPreviewPaintedDatas(void* PVShpaePaintedDatasIn, TAG_COLOR TagShapePaintedColorIn, void* PVTextDatasIn, TAG_COLOR TagTextPaintedColorIn, double DblMouseflowPositionXIn, double DblMouseflowPositionYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPreviewPaintedDatas)(void* PVShpaePaintedDatasIn, TAG_COLOR TagShapePaintedColorIn, void* PVTextDatasIn, TAG_COLOR TagTextPaintedColorIn, double DblMouseflowPositionXIn, double DblMouseflowPositionYIn);
    vSDK_Display_SetPreviewPaintedDatas vSDK_function= reinterpret_cast<vSDK_Display_SetPreviewPaintedDatas>(G_PcbBaseDllLib->resolve("vSDK_Display_SetPreviewPaintedDatas"));
    if(vSDK_function)
    {
        result = vSDK_function(PVShpaePaintedDatasIn, TagShapePaintedColorIn, PVTextDatasIn, TagTextPaintedColorIn, DblMouseflowPositionXIn, DblMouseflowPositionYIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_SetPreviewSelectedPositionCallBack(void *pFuncPreviewSelectedPositionCallBackIn); //设置预览图形放置点位回调typedef void __cdecl (* FUNC_CALLBACK_PreviewSelectedPositionCallBackIn)(double dblSelectedPositionXIn, double dblSelectedPositionYIn);
int vSDK::vSDK_Display_SetPreviewSelectedPositionCallBack(void* PFuncPreviewSelectedPositionCallBackIn)//设置预览图形放置点位回调typedef void cdecl )
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_SetPreviewSelectedPositionCallBack)(void* PFuncPreviewSelectedPositionCallBackIn); //设置预览图形放置点位回调typedef void cdecl );
    vSDK_Display_SetPreviewSelectedPositionCallBack vSDK_function= reinterpret_cast<vSDK_Display_SetPreviewSelectedPositionCallBack>(G_PcbBaseDllLib->resolve("vSDK_Display_SetPreviewSelectedPositionCallBack"));
    if(vSDK_function)
    {
        result = vSDK_function(PFuncPreviewSelectedPositionCallBackIn); //设置预览图形放置点位回调typedef void cdecl );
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
    vSDK_Display_GetCurrorPosition vSDK_function= reinterpret_cast<vSDK_Display_GetCurrorPosition>(G_PcbBaseDllLib->resolve("vSDK_Display_GetCurrorPosition"));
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
int vSDK::vSDK_Display_GetLayerTopAndBottomPainted(int NLayerCountIn, int *ParyLayerIdsIn, void* PFUNCResaveImageCallBackIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_GetLayerTopAndBottomPainted)(int NLayerCountIn, int *ParyLayerIdsIn, void* PFUNCResaveImageCallBackIn);
    vSDK_Display_GetLayerTopAndBottomPainted vSDK_function= reinterpret_cast<vSDK_Display_GetLayerTopAndBottomPainted>(G_PcbBaseDllLib->resolve("vSDK_Display_GetLayerTopAndBottomPainted"));
    if(vSDK_function)
    {
        result = vSDK_function(NLayerCountIn, ParyLayerIdsIn, PFUNCResaveImageCallBackIn);
    }
    return result;
}

    //0# 是否生效 fale清空绘制，true设置该次绘制 1# 测距 起始点，结束点 2#
//VSDK_EXPORT int vSDK_Display_Set2PositionMeasure(bool bIsExecute, double dblStartXIn, double dblStartYIn, double dblEndXIn, double dblEndYIn);
int vSDK::vSDK_Display_Set2PositionMeasure(bool BIsExecute, double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_Set2PositionMeasure)(bool BIsExecute, double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn);
    vSDK_Display_Set2PositionMeasure vSDK_function= reinterpret_cast<vSDK_Display_Set2PositionMeasure>(G_PcbBaseDllLib->resolve("vSDK_Display_Set2PositionMeasure"));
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
    vSDK_Display_SetLayersShowStatus vSDK_function= reinterpret_cast<vSDK_Display_SetLayersShowStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_SetLayersShowStatus"));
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
    vSDK_Display_GetDrawWindowInfo vSDK_function= reinterpret_cast<vSDK_Display_GetDrawWindowInfo>(G_PcbBaseDllLib->resolve("vSDK_Display_GetDrawWindowInfo"));
    if(vSDK_function)
    {
        result = vSDK_function(PTagDrawWindowInfoOut);
    }
    return result;
}

    //0# 输出层到PDF 1# 导出PDF数量 2# 导出PDF信息
//VSDK_EXPORT int vSDK_Display_OutPutBoardLayersToPDF(const char *pExportPathIn, int nPDFGroupsCountIn, PTAG_PDF_GOURPINFO pAryPDFGroupDatasIn);
int vSDK::vSDK_Display_OutPutBoardLayersToPDF(const char* PExportPathIn, int NPDFGroupsCountIn, void* PAryPDFGroupDatasIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_OutPutBoardLayersToPDF)(const char* PExportPathIn, int NPDFGroupsCountIn, void* PAryPDFGroupDatasIn);
    vSDK_Display_OutPutBoardLayersToPDF vSDK_function= reinterpret_cast<vSDK_Display_OutPutBoardLayersToPDF>(G_PcbBaseDllLib->resolve("vSDK_Display_OutPutBoardLayersToPDF"));
    if(vSDK_function)
    {
        result = vSDK_function(PExportPathIn, NPDFGroupsCountIn, PAryPDFGroupDatasIn);
    }
    return result;
}

//VSDK_EXPORT int vSDK_Display_MergePDFFiles(int nPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn);
int vSDK::vSDK_Display_MergePDFFiles(int NPDFFileCountsIn, const char*  pAryStrPDFFilePathsIn, const char* PstrMergePDFFilePathIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_MergePDFFiles)(int NPDFFileCountsIn, const char*  pAryStrPDFFilePathsIn, const char* PstrMergePDFFilePathIn);
    vSDK_Display_MergePDFFiles vSDK_function= reinterpret_cast<vSDK_Display_MergePDFFiles>(G_PcbBaseDllLib->resolve("vSDK_Display_MergePDFFiles"));
    if(vSDK_function)
    {
        result = vSDK_function(NPDFFileCountsIn,  pAryStrPDFFilePathsIn, PstrMergePDFFilePathIn);
    }
    return result;
}

    //板子和层信息
//VSDK_EXPORT int vSDK_Display_ReloadLayersAndSetStatus(PTAG_BOARD_LAYER_SHOWSTATUS pAryLayerShowStatusIn);
int vSDK::vSDK_Display_ReloadLayersAndSetStatus(void* PAryLayerShowStatusIn)
{
    int result=0;
    typedef int (/*_stdcall*/ *vSDK_Display_ReloadLayersAndSetStatus)(void* PAryLayerShowStatusIn);
    vSDK_Display_ReloadLayersAndSetStatus vSDK_function= reinterpret_cast<vSDK_Display_ReloadLayersAndSetStatus>(G_PcbBaseDllLib->resolve("vSDK_Display_ReloadLayersAndSetStatus"));
    if(vSDK_function)
    {
        result = vSDK_function(PAryLayerShowStatusIn);
    }
    return result;
}

