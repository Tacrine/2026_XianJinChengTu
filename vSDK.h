#ifndef VSDK_H
#define VSDK_H

#include <QLibrary>
#include <QColor>
#include <QDebug>

class vSDK
{
public:
    QLibrary* m_vSdkDllLib = nullptr;
    //HINSTANCE hInst;
    vSDK();
    ~vSDK();
    //----------------------------------------
    #define def_PAD_Type_NetId       1
    #define def_PAD_Type_PinId       2
    #define def_PAD_Type_PartId      3
    #define def_PAD_Type_SMD         4
    #define def_PAD_Type_PLATED      5
    #define def_PAD_Type_USAGE       6
    #define def_PAD_Type_VIA_TYPE    7
    #define def_PAD_Type_CADNET      8
    #define def_PAD_Type_TESTPOINT   9
    #define def_PAD_Type_Fiducial    10
    #define def_PAD_Type_ViaID       11
    //----------------------------------------
    #define def_Type_SMD_NO          1
    #define def_Type_SMD_YES         2
    #define def_Type_SMD_NONE        4
    #define def_Type_PLATED_NO       1
    #define def_Type_PLATED_YES      2
    #define def_Type_PLATED_NONE     4
    #define def_Type_USAGE_PIN       1
    #define def_Type_USAGE_VIA       2
    #define def_Type_USAGE_NONE      4
    #define def_Type_TESTPOINT_NO    1
    #define def_Type_TESTPOINT_YES   2
    #define def_Type_FIDUCIAL_NO     1
    #define def_Type_FIDUCIAL_YES    2
    //---------------------------------------
    enum LayerSide { lsCOMMON = 0, lsTOP, lsTRANSPARENT, lsBOTTOM, lsOTHER, lsBOTH, lsALL, lsNOTAPPLICABLE ,ls_ext_new_Base = 100,
                     ls_ext_new_Other = lsOTHER ,ls_ext_new_Top = lsTOP, ls_ext_new_Inner = lsTRANSPARENT, ls_ext_new_Bottom = lsBOTTOM,ls_ext_new_MIXED = 200};
    enum LayerType { ltELECTRICAL = 0, ltDOCUMENTATION, ltDXF, ltBOARD_CUTOUT, ltMASKING, ltASSEMBLY, ltSILKSCREEN, ltSOLDERPASTE,
                     ltPCBBODYOUTLINE = 20, ltOTHER,
                     lt_extLEGEND = 200, //- (the silkscreen layer)
                     lt_extGLUE, lt_extSOLDERMASK, lt_extBOARDOUTLINE, lt_extCOATINGCOND, lt_extCOATINGNONCOND, lt_extCONDUCTOR, lt_extCOURTYARD, lt_extDIELBASE,
                     lt_extDIELCORE, lt_extDIELPREG, lt_extDIELADHV, lt_extSOLDERBUMP, lt_extPASTEMASK, lt_extHOLEFILL, lt_extPIN,
                     lt_extCOMPONENT, lt_extRESISTIVE, lt_extCAPACITIVE, lt_extPROBE, lt_extREWORK, lt_extFIXTURE, lt_extGRAPHIC,
                     lt_ext_new_Base = 1000,
                     lt_ext_new_Signal = ltELECTRICAL,
                     lt_ext_new_Soldermask = ltMASKING,
                     lt_ext_new_Solderpaste = ltSOLDERPASTE,
                     lt_ext_new_Silkscreen = ltSILKSCREEN,
                     lt_ext_new_Drill  = 1010,
                     lt_ext_new_Rout,
                     lt_ext_new_Profile = ltPCBBODYOUTLINE,
                     lt_ext_new_POrG  = 1020,
                     lt_ext_new_Keepout  = ltBOARD_CUTOUT,
                     lt_ext_new_Text  = 1030,
                     lt_ext_new_PANELPROFILE=1040,
                     lt_ext_new_Pads,
                     lt_ext_new_COMPONENT,
                     lt_ext_new_DFMANALYSISAREA,
                     lt_ext_new_DFMPANELAREA,
                     lt_ext_new_PANELCOMPONENT,
                     lt_ext_new_Stencil,
                     lt_ext_new_Stencil_Step,
                     lt_ext_new_CoolingPlate,
                     lt_ext_new_PANELDESIGN,
                     lt_ext_new_Other = 1999
    };

struct TNailInfo
{
    int mNailNumber;
    int mSide;//1-T,2-B;
    int mNet_ID;
    int mVirtual;
    int mPV_Type;
    char mType[8];//针点圆类型;
    char mGrid[16];
    char mNet_Name[256];
    char mPin_Via[256];
    double mX;
    double mY;
    double Dia;//针点圆直径;
};

typedef struct tagColor{
    int tag_nRed;
    int tag_nGreen;
    int tag_nBlue;
    int tag_nAlpha;
} *PTAG_COLOR, TAG_COLOR;

/**
 * 元件选择集*/
typedef struct tagSelectedParts{
    int   tag_nPartCount;                                                   //board元件数量
    int  *tag_pnPartIds;                                                    //元件选择集信息
    char *tag_strPanelId;                                                   //board拼版Id -1为当前基板
    tagSelectedParts(){
        tag_nPartCount = 0;
        tag_pnPartIds = nullptr;
        tag_strPanelId = nullptr;
    }
    void ReleasetagSelectedParts(){
        if (1 == tag_nPartCount){
            delete tag_pnPartIds;
        }else if (1 < tag_nPartCount){
            delete [] tag_pnPartIds;
        }
        if (nullptr != tag_strPanelId){
            delete tag_strPanelId;
        }
        tag_strPanelId = nullptr;
        tag_pnPartIds = nullptr;
    }
} *PTAG_SELECTED_PARTS, TAG_SELECTED_PARTS;

typedef struct tagSelectedBoardParts{
    int                          tag_nBoardCount;                           //board数量
    PTAG_SELECTED_PARTS          tag_pAryBoard;                             //board选择集数据
    tagSelectedBoardParts(){
        tag_nBoardCount = 0;
        tag_pAryBoard = nullptr;
    }
    void ReleasetagSelectedBoardParts(){
        if (1 == tag_nBoardCount){
            delete tag_pAryBoard;
        }else if(1 < tag_nBoardCount) {
            delete [] tag_pAryBoard;
        }
        tag_pAryBoard = nullptr;
        tag_nBoardCount = 0;
    }
} *PTAG_SELECTED_BOARD_PARTS, TAG_SELECTED_BOARD_PARTS;

typedef struct tagPartPins{
    int  tag_nPartId;
    int  tag_nPartPinsCount;
    int *tag_pAryPartPins;
    tagPartPins(){
        tag_nPartId = -1;
        tag_nPartPinsCount = 0;
        tag_pAryPartPins = nullptr;
    }
    void ReleasetagPartPins(){
        if (1 == tag_nPartPinsCount){
            delete tag_pAryPartPins;
        }else if (1 < tag_nPartPinsCount){
            delete [] tag_pAryPartPins;
        }
        tag_pAryPartPins = nullptr;
    }
} *PTAG_PART_PINS, TAG_PART_PINS;

/**
 * pin/via选择集*/
typedef struct tagSelectedPartPins{
    int            tag_nPartCount;                                  //board元件数量
    PTAG_PART_PINS tag_pAryPartIds;                                 //元件选择集信息
    char          *tag_strPanelId;                                  //board拼版Id -1为当前基板
    tagSelectedPartPins(){
        tag_nPartCount = 0;
        tag_pAryPartIds = nullptr;
        tag_strPanelId = nullptr;
    }
    void ReleasetagSelectedPartPins(){
        if (1 == tag_nPartCount){
            delete tag_pAryPartIds;
        }else if (1 < tag_nPartCount){
            delete [] tag_pAryPartIds;
        }
        if (nullptr != tag_strPanelId){
            delete tag_strPanelId;
        }
        tag_strPanelId = nullptr;
        tag_pAryPartIds = nullptr;
    }
}*PTAG_SELECTED_PART_PIN, TAG_SELECTED_PART_PIN;

typedef struct tagSelectedBoardPartPins{
    int                          tag_nBoardCount;                       //board数量
    PTAG_SELECTED_PART_PIN       tag_pAryBoard;                         //board选择集数据
    tagSelectedBoardPartPins(){
        tag_nBoardCount = 0;
        tag_pAryBoard = nullptr;
    }
    void ReleasetagSelectedBoardPartPins(){
        if (1 == tag_nBoardCount){
            delete tag_pAryBoard;
        }else if (1 == tag_nBoardCount){
            delete [] tag_pAryBoard;
        }
        tag_pAryBoard = nullptr;
        tag_nBoardCount = 0;
    }
}*PTAG_SELECTED_BOARD_PART_PIN, TAG_SELECTED_BOARD_PART_PIN;

/**
 * 信号选择集*/
typedef struct tagSelectedSignals{
    int   tag_nSignalCount;                                             //board信号数量
    int  *tag_pArySignals;                                              //信号选择集信息
    char *tag_strPanelId;                                               //board拼版Id -1为当前基板
    tagSelectedSignals(){
        tag_nSignalCount = 0;
        tag_pArySignals = nullptr;
        tag_strPanelId = nullptr;
    }
    void ReleasetagSelectedSignals(){
        if (1 == tag_nSignalCount){
            delete tag_pArySignals;
        }else if (1 < tag_nSignalCount){
            delete [] tag_pArySignals;
        }
        if (nullptr != tag_strPanelId){
            delete tag_strPanelId;
        }

        tag_pArySignals = nullptr;
    }
} *PTAG_SELECTED_SIGNALS, TAG_SELECTED_SIGNALS;

typedef struct tagSelectedBoardSignals{
    int                    tag_nBoardCount;                             //board数量
    PTAG_SELECTED_SIGNALS  tag_pAryBoard;                               //board选择集数据
    tagSelectedBoardSignals(){
        tag_nBoardCount = 0;
        tag_pAryBoard = nullptr;
    }
    void ReleasetagSelectedSignals(){
        if (1 == tag_nBoardCount){
            delete tag_pAryBoard;
        }else if (1 < tag_nBoardCount){
            delete [] tag_pAryBoard;
        }
        tag_pAryBoard = nullptr;
        tag_nBoardCount = 0;
    }
} *PTAG_SELECTED_BOARD_SIGNALS, TAG_SELECTED_BOARD_SIGNALS;

typedef struct tagSelectedLayerFeatures{
    int  tag_nLayerId;
    int  tag_nFeaturesCount;
    int *tag_pAryFeatures;
    tagSelectedLayerFeatures(){
        tag_nLayerId = -1;
        tag_nFeaturesCount = 0;
        tag_pAryFeatures = nullptr;
    }
    void ReleasetagSelectedLayerFeatures(){
        if (1 == tag_nFeaturesCount){
            delete tag_pAryFeatures;
        }else if (1 < tag_nFeaturesCount){
            delete [] tag_pAryFeatures;
        }
        tag_pAryFeatures = nullptr;
    }
} *PTAG_SELECTED_LAYER_FEATURES, TAG_SELECTED_LAYER_FEATURES;

/**
 * 特征选择集*/
typedef struct tagSelectedFeatures{
    char                        *tag_strPanelId;                        //board拼版Id -1为当前基板
    int                          tag_nLayerIdCount;                     //board层数量
    PTAG_SELECTED_LAYER_FEATURES tag_pAryLayerFeatures;                 //层选择集信息
    tagSelectedFeatures(){
        tag_strPanelId = nullptr;
        tag_nLayerIdCount = 0;
        tag_pAryLayerFeatures = nullptr;
    }
    void ReleasetagSelectedFeatures(){
        if (1 == tag_nLayerIdCount && nullptr != tag_pAryLayerFeatures){
            delete tag_pAryLayerFeatures;
        }else if (1 < tag_nLayerIdCount && nullptr != tag_pAryLayerFeatures){
            delete [] tag_pAryLayerFeatures;
        }
        if (nullptr != tag_strPanelId){
            delete tag_strPanelId;
        }
        tag_strPanelId = nullptr;
        tag_pAryLayerFeatures = nullptr;
    }
} *PTAG_SELECTED_FEATURES, TAG_SELECTED_FEATURES;

typedef struct tagSelectedBoardsFeatures{
    int                          tag_nBoardCount;                       //board数量
    PTAG_SELECTED_FEATURES       tag_pAryBoard;                         //board选择集数据
    tagSelectedBoardsFeatures(){
        tag_nBoardCount = 0;
        tag_pAryBoard = nullptr;
    }
    void ReleasetagSelectedBoardsFeatures(){
        if (1 == tag_nBoardCount){
            delete tag_pAryBoard;
        }else if (1 < tag_nBoardCount){
            delete [] tag_pAryBoard;
        }
        tag_pAryBoard = nullptr;
        tag_nBoardCount = 0;
    }
} *PTAG_SELECTED_BOARD_FEATURES, TAG_SELECTED_BOARD_FEATURES;

typedef struct tagPartSetting{
    bool        tag_bFlag;
    TAG_COLOR   tag_clrSelectColor;
    bool        tag_bShowMainBody;
    TAG_COLOR   tag_clrMainBodyColor;
    bool        tag_bShowOutLine;
    TAG_COLOR   tag_clrOutLine;
    bool        tag_bShowPartName;
    TAG_COLOR   tag_clrPartNameColor;
    bool        tag_bShowPolarityPoint;
    TAG_COLOR   tag_clrPolarityPointColr;

    bool        tag_bShowPin;
    bool        tag_bSelected;
    TAG_COLOR   tag_clrPinColir;
    bool        tag_bShowPinName;
    TAG_COLOR   tag_clrPinNameColor;
    TAG_COLOR   tag_clrFirstPinColor;
    TAG_COLOR   tag_PinPolarityColor;
    TAG_COLOR   tag_PinHoleColor;
    bool        tag_bIsContour;
} *PTAG_PART_SETTING, TAG_PART_SETTING;
enum ENM_OBJECTIVE_MODE{
    OBJECTIVE_MODE_FILL = 1,                                        //填充模式
    OBJECTIVE_MODE_TRANSPARENT = 2,                                 //透明度 ENM_OBJECTIVE_MODE为OBJECTIVE_MODE_TRANSPARENT时，该变量会被使用。
    OBJECTVE_MODE_MIX = 3,                                          //混合模式
    OBJECTIVE_MODE_LINE = 4                                         //轨迹模式
};

struct DArcPoint           //此处定义多边形点
{
    double x;
    double y;
    double angle_start;//弧度;
    double angle_Rot;//弧度;
    double radius;
    DArcPoint()
    {
        x = 0.0;
        y = 0.0;
        angle_start = 0.0;
        radius = 0.0;
        angle_Rot=0.0;
    }
};

struct DShapePoints     //此处定义多边形点
{
    bool bPositive;
    int nShapeId;
    int nShapeType;
    double width;
    std::vector<DArcPoint> vecPoints;
    DShapePoints()
    {
        bPositive = true;
        nShapeId = 0;
        nShapeType = 0;
        width = 0.0;
        vecPoints.clear();
    }
};

struct DShapeGroup     //图形组
{
    int netID;
    int pinID;
    int partID;
    int pad_trace_polygon;
    int _type;
    unsigned int unObjId;//层特征序号,数组下标
    int nShapeType;

    double min_x,min_y,max_x,max_y;
    bool bPositive;   //图形组正负片
    bool bHasNegative;  //图形组里子图形是否有负片
    std::vector<DShapePoints> vecShapes;
    DShapeGroup()
    {
        netID = 0;
        pinID = 0;
        partID = 0;
        pad_trace_polygon = 0;

        nShapeType = 0;

        min_x=1e20;
        min_y=1e20;
        max_x=-1e20;
        max_y=-1e20;

        bPositive = true;
        bHasNegative = false;
        vecShapes.clear();
    }
    bool operator == (const DShapeGroup &other) const{
        return unObjId == other.unObjId;}
};
typedef struct tagDPOINT
{
    double x;
    double y;
    tagDPOINT() {x=0.0;y=0.0;}
    tagDPOINT(double _dx, double _dy)
    {
        x = _dx;
        y = _dy;
    }
} DPoint;
struct PartDrawText
{
int  partID;//元件id
int  nPinId;
int  type;//5-pinText数据;6-partText数据;
double min_x,min_y,max_x,max_y;//包围盒，与DShapeGroup的类似
double partTextAngle;//part的角度
DPoint centerPoint;//文字中心
std::string objName;//引脚数据名，元件名
};

typedef struct tagPaintTextData{
std::string tag_strData;        //字体数据
std::string tag_strFont;        //字体家族
double tag_dblStartX;           //起始X
double tag_dblStartY;           //起始Y
double tag_dbllAngle;
int tag_nAlignment;             //对齐
int tag_nMirror;                //是否镜像
int tag_nTrend;                 //是否对齐
double tag_dblWidth;            //字体宽度
double tag_dblHeight;           //字体高度
double tag_dblFontSpc;          //字体间距
int tag_nFontType;              //字体类型
QColor tag_qclPaintColor;       //绘制颜色
QColor tag_qclPDFColor;
QString tag_strSUBLAYERNAME;
int tag_nObjectId;              //颜色字段
bool tag_bIsCustomColor;
bool tag_bIsPDFColor;
} *PTAG_PAINT_TEXT_DATA, TAG_PAINT_TEXT_DATA;

typedef struct tagPreviewShapeData{

    DShapeGroup         tag_shapData;
    ENM_OBJECTIVE_MODE  tag_enmObjectiveMode;

} *PTAG_PREVIEWSHAPE_DATA, TAG_PREVIEWSHAPE_DATA;

typedef struct tagPDFLayerInfo
{
    char  *tag_pstrLayerName;    //PCB Layer名称
    bool   tag_bIsPainted;       //是否绘制
    int    tag_nMirror;          //镜像 0 不镜像  1X轴镜像（旋转180度） 2Y轴镜像
    double tag_dblAngle;         //层旋转角度
    bool   tag_bIsCusColorInUse; //是否使用自定义颜色
    int    tag_nColorR;          //颜色Red值
    int    tag_nColorG;          //颜色Green值
    int    tag_nColorB;          //颜色Blue值
    int    tag_nColorA;          //颜色透明值
    char  *tag_pstrUnknown;      //预留：附加字段
    tagPDFLayerInfo() {
        tag_pstrLayerName = nullptr;
        tag_pstrUnknown = nullptr;
    }
    void CleartagPDFLayerInfo(){
        if (nullptr != tag_pstrLayerName){
            delete tag_pstrLayerName;
            tag_pstrLayerName = nullptr;
        }
        if (nullptr != tag_pstrUnknown){
            delete tag_pstrUnknown;
            tag_pstrUnknown = nullptr;
        }
    }
} *PTAG_PDF_LAYERINFO, TAG_PDF_LAYERINFO;

typedef struct tagPDFBoardLayerInfo
{
    char               *tag_pstrBoardName;          //PCB Layer名称
    int                 tag_nPDFLayersCount;        //层信息数量
    PTAG_PDF_LAYERINFO  tag_pAryPDFLayerInfoes;     //层信息数组
    tagPDFBoardLayerInfo(){
        tag_pstrBoardName = nullptr;
        tag_nPDFLayersCount = 0;
        tag_pAryPDFLayerInfoes = nullptr;
    }
    void CleartagPDFBoardLayerInfo(){
        if (nullptr != tag_pstrBoardName){
            delete tag_pstrBoardName;
            tag_pstrBoardName = nullptr;
        }
        tag_nPDFLayersCount = 0;
        if (nullptr != tag_pAryPDFLayerInfoes){
            delete tag_pAryPDFLayerInfoes;
            tag_pAryPDFLayerInfoes = nullptr;
        }
    }
} *PTAG_BOARD_PDF_LAYERINFO, TAG_BOARD_PDF_LAYERINFO;

typedef struct tagDrawWindowInfo{

    int    tag_nWindowWidth;        //屏幕绘制区域宽
    int    tag_nWindowHeight;       //屏幕绘制区域高
    double tag_dblScale;            //当前缩放比例
    double tag_dblCenterX;          //当前中心坐标X（物理）
    double tag_dblCenterY;          //当前中心坐标Y
} *PTAG_DRAW_WINDOWINFO, TAG_DRAW_WINDOWINFO;
enum ExportDirection{D_Landscape,D_Portrait};
typedef struct PdfSettings          //PDF导出选择的信息
{
    int PageSize;
    int leftMargin; // 左边距（单位：毫米）
    int topMargin;  // 上边距（单位：毫米）
    int rightMargin; // 右边距（单位：毫米）
    int bottomMargin; // 下边距（单位：毫米）
    bool CurrentView; //当前视图
    bool AdaptiveView;//自适应
    bool ScaleView;//缩放视图
    double ScaleValue;//缩放比例
    ExportDirection PageDirection;//导出方向
}PDF_SETTING;

typedef struct tagPDFGroupInfo{

    int                       tag_nPDFBoardsCount;        //层信息数量
    PTAG_BOARD_PDF_LAYERINFO  tag_pAryPDFBoardInfoes;     //层信息数组
    PDF_SETTING               tag_pdfSetting;             //PDF配置
    TAG_DRAW_WINDOWINFO       tag_drawWindowInfo;         //窗口绘制信息
    double                    tag_dblBoundStartX;         //包围盒起始坐标X （左下角）
    double                    tag_dblBoundStartY;         //包围盒起始坐标Y
    double                    tag_dblBoundEndX;           //包围盒结束坐标X  （右上角）
    double                    tag_dblBoundEndY;           //包围盒结束坐标U
    char                     *tag_pstrUnknown;            //预留：附加字段
    tagPDFGroupInfo(){
        tag_pstrUnknown = nullptr;
        tag_nPDFBoardsCount = 0;
        tag_pAryPDFBoardInfoes = nullptr;
    }

    void CleartagPDFGroupInfo(){
        if (nullptr == tag_pstrUnknown){
            delete tag_pstrUnknown;
            tag_pstrUnknown = nullptr;
        }

        tag_nPDFBoardsCount = 0;
        if (nullptr == tag_pAryPDFBoardInfoes){
            delete tag_pAryPDFBoardInfoes;
            tag_pAryPDFBoardInfoes = nullptr;
        }
    }
} *PTAG_PDF_GOURPINFO, TAG_PDF_GOURPINFO;

typedef struct tagLayerShowStatus{
    char *tag_pstrLayerName;
    bool  tag_bShowStatus;
    tagLayerShowStatus(){
        tag_pstrLayerName = nullptr;
    }
    void CleartagLayerShowStatus(){
        if (nullptr != tag_pstrLayerName){
            delete tag_pstrLayerName;
            tag_pstrLayerName = nullptr;
        }
    }
} *PTAG_LAYER_SHOWSTATUS, TAG_LAYER_SHOWSTATUS;

typedef struct tagBoardLayerShowStatus{
    char *tag_pstrBoardName;
    int   tag_nLayersCount;
    PTAG_LAYER_SHOWSTATUS pAryLayerShowStatusDtas;
    tagBoardLayerShowStatus(){
        tag_pstrBoardName = nullptr;
        tag_nLayersCount = 0;
        pAryLayerShowStatusDtas = nullptr;
    }

    void CleartagBoardLayerShowStatus(){
        if (nullptr != tag_pstrBoardName){
            delete tag_pstrBoardName;
            tag_pstrBoardName = nullptr;
        }

        tag_nLayersCount = 0;
        if (nullptr != pAryLayerShowStatusDtas){
            delete pAryLayerShowStatusDtas;
            pAryLayerShowStatusDtas = nullptr;
        }
    }
} *PTAG_BOARD_LAYER_SHOWSTATUS, TAG_BOARD_LAYER_SHOWSTATUS;

typedef struct tagHighLightFeature{
    int       tag_nFeatureCount;
    int      *tag_arynFeatureObjectIds;
    TAG_COLOR tag_clrFeature;
} *PTAG_HIGHLIGHT_FEATURE, TAG_HIGHLIGHT_FEATURE;

typedef struct tagHighLightFeatureGroup{
    int tag_nLayerId;
    int tag_nGroupCount;
    PTAG_HIGHLIGHT_FEATURE tag_aryHighLightFeatures;
} *PTAG_HIGHLIGHT_FEATURE_GROUP, TAG_HIGHLIGHT_FEATURE_GROUP;

typedef struct tagCalcCollisionData     //此处定义多边形点
{
    int nGroupIndex;                    //图形组下标
    int nGroupShapeIndex;               //图形组内下标
    int nShapeIndex;                    //图形下标
    int nShapeType;                     //图形类型 1圆 2矩形 14带宽度的弧 16多边形 24带宽度的线
    float width;                        //宽度（14带宽度的弧线 24带宽度的线 其他默认0.0）

    std::vector<DArcPoint> vecPoints;
    float fltMinX;                      //包围盒
    float fltMinY;
    float fltMaxX;
    float fltMaxY;
    tagCalcCollisionData()
    {
        nShapeType = 0;
        width = 0.0;
        vecPoints.clear();
        fltMinX = -1.0;
        fltMinY = -1.0;
        fltMaxX = -1.0;
        fltMaxY = -1.0;
        nGroupIndex = 0;
        nGroupShapeIndex = 0;
        nShapeIndex = 0;
    }
} *PTAG_CALC_COLLISION_DATA, TAG_CALC_COLLISION_DATA;

    // VSDK_EXPORT const char* vSDK_AES128Encryption(const char* val);
    const char* vSDK_AES128Encryption(const char* Val);

    // VSDK_EXPORT const char* vSDK_AES128Decryption(const char* val);
    const char* vSDK_AES128Decryption(const char* Val);

    // VSDK_EXPORT const char* vSDK_AES128Encryption3(const char* val,const char* key,const char* iv);
    const char* vSDK_AES128Encryption3(const char* Val, const char* Key, const char* Iv);

    // VSDK_EXPORT const char* vSDK_AES128Decryption3(const char* val,const char* key,const char* iv);
    const char* vSDK_AES128Decryption3(const char* Val, const char* Key, const char* Iv);

    // VSDK_EXPORT const char* vSDK_EncDecFunction_Base64Encode(const char* inputs);
    const char* vSDK_EncDecFunction_Base64Encode(const char* Inputs);

    // VSDK_EXPORT const char* vSDKEncDecFunction_Base64Decode(const char* inputs);
    const char* vSDKEncDecFunction_Base64Decode(const char* Inputs);

    int vSDK_Init(const char* Exepath);
//----original file----vsdk.h
 //非望友产品，其他应用程序使用时，需先调用vSDK_Init
 //const char* _exe_path,应用程序目录全路径
    // VSDK_EXPORT int vSDK_Init(const char* _exe_path);
    int vSDK_Init_removed(const char* Exepath);

 //const int _PID:主程序的进程号PID; const char* _exe_path,应用程序目录全路径
    // VSDK_EXPORT int vSDK_PID_Init(const int _PID, const char* _exe_path);
    int vSDK_PID_Init(const int PID, const char* Exepath);

 //非望友产品，其他应用程序使用时，打开工程调用vSDK_OpenJob，
 //const char* _JobPath,望友工程全路径（含.job）；返回值Job &_Job
    // VSDK_EXPORT int vSDK_OpenJob(const char* _JobPath, Job &_Job);
    int vSDK_OpenJob(const char* JobPath, void* &Job);

 //保存工程
    // VSDK_EXPORT int vSDK_SaveJob();
    int vSDK_SaveJob();

 //关闭工程,const bool _bSave(true:保存，false:不保存）
    // VSDK_EXPORT int vSDK_CloseJob(const bool _bSave);
    int vSDK_CloseJob(const bool BSave);

    // VSDK_EXPORT int vSDK_AddJob(Job &_Job);
    int vSDK_AddJob(void* &Job);

 //Auto读入Gerber数据时，使用
    // VSDK_EXPORT int vSDK_Get_CurrentJob(Job &_Job);
    int vSDK_Get_CurrentJob(void* &Job);

 //获取当前Job路径
    // VSDK_EXPORT int vSDK_Get_CurrentJobPath(char* &_cJobPath);
    int vSDK_Get_CurrentJobPath(char* &cJobPath);

 //return 0-importcad的·;1-openjob的,2-saveJob后的,5-追加导入的;
    int vSDK_GetCurrentProjectLoadType(int &_iLoadType);
 //--------
    // VSDK_EXPORT int vSDK_AutoImportCAD(Job &_Job, const char* _cCADFileName, const char* _cSaveJobPath);
    int vSDK_AutoImportCAD(void* &Job, const char* CCADFileName, const char* CSaveJobPath);

 //const int _iGerberOrDrill(1:Gerber(RS-274-X),2:Drill)
 //int _Drill_iUnit(1:MM,2:Inch)
 //int _Drill_iZerosMode(1:front,2:behind)
    // VSDK_EXPORT int vSDK_AutoImportGerberOrDrill(Pcb _Pcb, const char* _cExeFilePath, const char* _cGerberFileName, const int _iGerberOrDrill, int _Drill_iUnit, int _Drill_iZerosMode, int _Drill_iZerosFront_X, int _Drill_iZerosBehind_X, int _Drill_iZerosFront_Y, int _Drill_iZerosBehind_Y, int &_iLayerID);
    int vSDK_AutoImportGerberOrDrill(void* Pcb, const char* CExeFilePath, const char* CGerberFileName, const int IGerberOrDrill, int DrilliUnit, int DrilliZerosMode, int DrilliZerosFrontX, int DrilliZerosBehindX, int DrilliZerosFrontY, int DrilliZerosBehindY, int &iLayerID);

 //const double _Unit:变mm单位的值，const int _iMode (1:合并为一层)
    // VSDK_EXPORT int vSDK_ImportDxfFile(Pcb _Pcb, const char* _cExeFilePath, const char* _cDXFFileName, const double _Unit, const int _iMode);
    int vSDK_ImportDxfFile(void* Pcb, const char* CExeFilePath, const char* CDXFFileName, const double Unit, const int IMode);

    // VSDK_EXPORT int vSDK_AutoFinishJob(Job _Job, const char* _cjobPath, const char* _cjobname, const char* _cSaveJobPath);
    int vSDK_AutoFinishJob(void* Job, const char* CjobPath, const char* Cjobname, const char* CSaveJobPath);

 //--------
 //自动BOM读入
    // VSDK_EXPORT int vSDK_AutoImportBOM(Pcb _Pcb, const char* _cExeFilePath, const char* _cBOMTempFileName, const char* _cBomFile, const char* _cSheetName, void* para1, void* para2);
    int vSDK_AutoImportBOM(void* Pcb, const char* CExeFilePath, const char* CBOMTempFileName, const char* CBomFile, const char* CSheetName, void* Para1, void* Para2);

 //--------
 //根据PcbName获取Pcb
    // VSDK_EXPORT int vSDK_GetPcbByName(const char* _PcbName, Pcb &_Pcb);
    int vSDK_GetPcbByName(const char* PcbName, void* &Pcb);

 //在Job中增加Pcb
    // VSDK_EXPORT int vSDK_Job_AddPcb(Job _Job, const char* pcbName, Pcb &_Pcb);
    int vSDK_Job_AddPcb(void* Job, const char* PcbName, void* &Pcb);

 //Job中根据Pcb名删除Pcb
    // VSDK_EXPORT int vSDK_Job_DeletePcb(Job _Job, const char* pcbName);
    int vSDK_Job_DeletePcb(void* Job, const char* PcbName);

    // VSDK_EXPORT int vSDK_UpdateVayoAfterAddPcbs(Job _Job, void** _Pcbs, int _PcbNum);
    int vSDK_UpdateVayoAfterAddPcbs(void* Job, void** Pcbs, int PcbNum);

 //获取Job中Pcb数量
    // VSDK_EXPORT int vSDK_Job_GetPcbListCount(Job _Job, int &_PcbCount);
    int vSDK_Job_GetPcbListCount(void* Job, int &PcbCount);

 //根据序号（0~n），获取Job中序号对应的Pcb
    // VSDK_EXPORT int vSDK_Job_GetPcbByIndex(Job _Job, int _PcbIndex, Pcb &_Pcb);
    int vSDK_Job_GetPcbByIndex(void* Job, int PcbIndex, void* &Pcb);

 //切换Pcb时使用
 //VSDK_EXPORT int vSDK_SwitchPcbStart();
 //VSDK_EXPORT int vSDK_SwitchPcbEnd();
 //根据序号（0~n），切换Job中序号对应的Pcb，然后调用vSDK_Job_GetCurrentPcb，获取当前的Pcb
    // VSDK_EXPORT int vSDK_SwitchCurrentPcbByIndex(const int _Index);
    int vSDK_SwitchCurrentPcbByIndex(const int Index);

 //获取当前工程路径，工程保存完才能使用
    // VSDK_EXPORT int vSDK_Job_GetCurrentPcbPath(Job _Job, char* &_cPcbPath);
    int vSDK_Job_GetCurrentPcbPath(void* Job, char* &cPcbPath);

 //获取Job中BOM数量
    // VSDK_EXPORT int vSDK_Job_GetBOMCount(Job _Job, int &_BOMCount);
    int vSDK_Job_GetBOMCount(void* Job, int &BOMCount);

 //根据序号（0~n），获取Job中序号对应的BOM
    // VSDK_EXPORT int vSDK_Job_GetBOMByIndex(Job _Job, int _BOMIndex, BOM &_BOM);
    int vSDK_Job_GetBOMByIndex(void* Job, int BOMIndex, void* &BOM);

    // VSDK_EXPORT int vSDK_Job_DeleteBOM(Job _Job, BOM _BOM);
    int vSDK_Job_DeleteBOM(void* Job, void* BOM);

//-------------------------------------------------------------
 //vSDK_GetCurrentJob是我们exe打开时使用，Python等不可用
    // VSDK_EXPORT int vSDK_GetCurrentJob(Job &_Job);
    int vSDK_GetCurrentJob(void* &Job);

 //获取当前的Pcb
    // VSDK_EXPORT int vSDK_Job_GetCurrentPcb(Job _Job, Pcb &_Pcb);
    int vSDK_Job_GetCurrentPcb(void* Job, void* &Pcb);

 //获取PcbName
    // VSDK_EXPORT int vSDK_Pcb_GetPcbName(Pcb _Pcb, char* &PcbName);
    int vSDK_Pcb_GetPcbName(void* Pcb, char* &PcbName);

 //刷新元件信息
    // VSDK_EXPORT int vSDK_Job_RefreshPartInfoTable(Job _Job);
    int vSDK_Job_RefreshPartInfoTable(void* Job);

//Pcb相关
    // VSDK_EXPORT int vSDK_Pcb_GetBoard(Pcb _Pcb, Board &_Board);
    int vSDK_Pcb_GetBoard(void* Pcb, void* &Board);

    // VSDK_EXPORT int vSDK_Pcb_GetBOM(Pcb _Pcb, BOM &_BOM);
    int vSDK_Pcb_GetBOM(void* Pcb, void* &BOM);

    // VSDK_EXPORT int vSDK_Pcb_GetBomCheckStatus(Pcb _Pcb, bool &_bCheck);
    int vSDK_Pcb_GetBomCheckStatus(void* Pcb, bool &bCheck);

    // VSDK_EXPORT int vSDK_Pcb_SetBomCheckStatus(Pcb _Pcb, const bool _bCheck);
    int vSDK_Pcb_SetBomCheckStatus(void* Pcb, const bool BCheck);

    // VSDK_EXPORT int vSDK_Pcb_SetBomByName(Pcb _Pcb, const char* bomFullPathName);
    int vSDK_Pcb_SetBomByName(void* Pcb, const char* BomFullPathName);

    // VSDK_EXPORT int vSDK_Pcb_SetBomByBom(Pcb _Pcb, BOM _BOM);
    int vSDK_Pcb_SetBomByBom(void* Pcb, void* BOM);

 //PCB添加拼板
    // VSDK_EXPORT int vSDK_Pcb_AddPanel(Pcb _Pcb, Panel &_Panel);
    int vSDK_Pcb_AddPanel(void* Pcb, void* &Panel);

    // VSDK_EXPORT int vSDK_Pcb_AddPcbPanel(const char* pcbName, Pcb &_Pcb, Panel &_Panel);
    int vSDK_Pcb_AddPcbPanel(const char* PcbName, void* &Pcb, void* &Panel);

 //获取PCB拼板数量
    // VSDK_EXPORT int vSDK_Pcb_GetPanelListCount(Pcb _Pcb, int &_PanelCount);
    int vSDK_Pcb_GetPanelListCount(void* Pcb, int &PanelCount);

 //根据序号（0~n），获取PCB中序号对应的Panel
    // VSDK_EXPORT int vSDK_Pcb_GetPanelByIndex(Pcb _Pcb, int _PanelIndex, Panel &_Panel);
    int vSDK_Pcb_GetPanelByIndex(void* Pcb, int PanelIndex, void* &Panel);

    // VSDK_EXPORT int vSDK_Pcb_SetPcbThickness(Pcb _Pcb, const double _dThickness);
    int vSDK_Pcb_SetPcbThickness(void* Pcb, const double DThickness);

    // VSDK_EXPORT int vSDK_Pcb_GetPcbThickness(Pcb _Pcb, double &_dThickness);
    int vSDK_Pcb_GetPcbThickness(void* Pcb, double &dThickness);

    // VSDK_EXPORT int vSDK_Pcb_SetPcbSize(Pcb _Pcb, const double _MinX, const double _MinY, const double _MaxX, const double _MaxY);
    int vSDK_Pcb_SetPcbSize(void* Pcb, const double MinX, const double MinY, const double MaxX, const double MaxY);

    // VSDK_EXPORT int vSDK_Pcb_GetPcbSize(Pcb _Pcb, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
    int vSDK_Pcb_GetPcbSize(void* Pcb, double &MinX, double &MinY, double &MaxX, double &MaxY);

    // VSDK_EXPORT int vSDK_Pcb_AddProperty(Pcb _Pcb, const char* ckey, const char* cvalue);
    int vSDK_Pcb_AddProperty(void* Pcb, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Pcb_GetPropertyCount(Pcb _Pcb, int &_PropertyCount);
    int vSDK_Pcb_GetPropertyCount(void* Pcb, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Pcb_GetPropertyByIndex(Pcb _Pcb, int Index, char* &ckey, char* &cvalue);
    int vSDK_Pcb_GetPropertyByIndex(void* Pcb, int Index, char* &ckey, char* &cvalue);

 //获取显示的层的层ID
    // VSDK_EXPORT int vSDK_Pcb_GetLayerIDsIsShow(Pcb _Pcb, int** layerID, int* count);
    int vSDK_Pcb_GetLayerIDsIsShow(void* Pcb, int** LayerID, int* Count);

//-------------------------------------------------------------
//Board相关
    // VSDK_EXPORT int vSDK_Board_AddProperty(Board _Board, const char* ckey, const char* cvalue);
    int vSDK_Board_AddProperty(void* Board, const char* Ckey, const char* Cvalue);

 //VSDK_EXPORT int vSDK_Board_FindPropertyVal(Board _Board, const char* ckey, char* &cvalue);
    // VSDK_EXPORT int vSDK_Board_GetPropertyCount(Board _Board, int &_PropertyCount);
    int vSDK_Board_GetPropertyCount(void* Board, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Board_GetPropertyByIndex(Board _Board, int Index, char* &ckey, char* &cvalue);
    int vSDK_Board_GetPropertyByIndex(void* Board, int Index, char* &ckey, char* &cvalue);

 //Layer相关
 //Board中添加层, const char* _LayerName:层名称；返回Layer &_Layer
    // VSDK_EXPORT int vSDK_Board_AddLayer(Board _Board, const char* _LayerName, Layer &_Layer);
    int vSDK_Board_AddLayer(void* Board, const char* LayerName, void* &Layer);

 //获取Board中层Layer数量
    // VSDK_EXPORT int vSDK_Board_GetLayerListCount(Board _Board, int &_LayerCount);
    int vSDK_Board_GetLayerListCount(void* Board, int &LayerCount);

 //根据序号（0~n），获取Board中序号对应的层Layer
    // VSDK_EXPORT int vSDK_Board_GetLayerByIndex(Board _Board, int _LayerIndex, Layer &_Layer);
    int vSDK_Board_GetLayerByIndex(void* Board, int LayerIndex, void* &Layer);

 //根据层ID获取层Layer
    // VSDK_EXPORT int vSDK_Board_GetLayerByID(Board _Board, int _LayerID, Layer &_Layer);
    int vSDK_Board_GetLayerByID(void* Board, int LayerID, void* &Layer);

 //根据层名称获取层Layer
    // VSDK_EXPORT int vSDK_Board_GetLayerByName(Board _Board, const char* _LayerName, Layer &_Layer);
    int vSDK_Board_GetLayerByName(void* Board, const char* LayerName, void* &Layer);

 //刷新层
    // VSDK_EXPORT int vSDK_Board_UpdateLayerList(Pcb _Pcb);
    int vSDK_Board_UpdateLayerList(void* Pcb);

 //层修改ID或层名后需调用
    // VSDK_EXPORT int vSDK_Board_RefreshLayerList(Board _Board);
    int vSDK_Board_RefreshLayerList(void* Board);

 //根据层名称删除层
    // VSDK_EXPORT int vSDK_Board_DeleteLayer(Board _Board, const char* _LayerName);
    int vSDK_Board_DeleteLayer(void* Board, const char* LayerName);

 //根据层ID加载层数据
    // VSDK_EXPORT int vSDK_Board_Get_LayersDatas(Board _Board, void* &_LayersDatas);
    int vSDK_Board_Get_LayersDatas(void* Board, void* &LayersDatas);

    // VSDK_EXPORT int vSDK_Board_Get_ptr_vayo_pcb(Board _Board, void* &_ptr_vayo_pcb);
    int vSDK_Board_Get_ptr_vayo_pcb(void* Board, void* &ptrvayopcb);

    // VSDK_EXPORT int vSDK_Board_ReLoadLayer(Board _Board, const int _LayerID, int mode);
    int vSDK_Board_ReLoadLayer(void* Board, const int LayerID, int Mode);

 //根据层ID清空层
    // VSDK_EXPORT int vSDK_Board_ClearLayer(Board _Board, const int _LayerID);
    int vSDK_Board_ClearLayer(void* Board, const int LayerID);

 //根据层ID保存层
    // VSDK_EXPORT int vSDK_Board_SaveLayer(Board _Board, const int _LayerID);
    int vSDK_Board_SaveLayer(void* Board, const int LayerID);

 //根据层ID释放层
    // VSDK_EXPORT int vSDK_Board_FreeMemoryLayer(Board _Board, const int _LayerID, int mode);
    int vSDK_Board_FreeMemoryLayer(void* Board, const int LayerID, int Mode);

 //真实保存，不可回退保存
    // VSDK_EXPORT int vSDK_Board_UnrecoverableSaveLayer(Board _Board, const int _LayerID);
    int vSDK_Board_UnrecoverableSaveLayer(void* Board, const int LayerID);

 //更新层列表文件
    // VSDK_EXPORT int vSDK_Board_UpdateLayerConfigFile(Pcb _Pcb, bool beNewProj);
    int vSDK_Board_UpdateLayerConfigFile(void* Pcb, bool BeNewProj);

 //层输出Gerber文件
    // VSDK_EXPORT int vSDK_Layer_ExportGerber(Pcb _Pcb, int _LayerID, const char* _cExportGerberFileName, int mode);
    int vSDK_Layer_ExportGerber(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode);

 //const char* _cExportGerberFileName：输出的gerber文件全路径，double px, double py：膨胀系数
    // VSDK_EXPORT int vSDK_Layer_ExportGerber_Expansion(Pcb _Pcb, int _LayerID, const char* _cExportGerberFileName, int mode, double px, double py);
    int vSDK_Layer_ExportGerber_Expansion(void* Pcb, int LayerID, const char* CExportGerberFileName, int Mode, double Px, double Py);

 //不需要外部传入层名时,参数layerNames可赋值为nullptr,如果需要传入层名,字符串数组layerNames的个数须和ID数组个数一致
    // VSDK_EXPORT int vSDK_MultiLayer_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, double px, double py);
    int vSDK_MultiLayer_ExportGerber(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, double Px, double Py);

 //pxy(in):数量是iLayerID_count的两倍，对应每个层一对x,y坐标
    // VSDK_EXPORT int vSDK_MultiLayers_Expansion_ExportGerber(Pcb _Pcb, const int* _LayerIDs, int iLayerID_count, char** layerNames, const char* _cExportGerberFileName, int mode, const double* pxy);
    int vSDK_MultiLayers_Expansion_ExportGerber(void* Pcb, const int* LayerIDs, int ILayerIDcount, char** LayerNames, const char* CExportGerberFileName, int Mode, const double* Pxy);

//-------------------------------------------------------------
//D码表相关
 //获取D码表总数
    // VSDK_EXPORT int vSDK_Board_GetDcodeTableCount(Board _Board, int &_DcodeTableCount);
    int vSDK_Board_GetDcodeTableCount(void* Board, int &DcodeTableCount);

 //根据序号（0~n），获取Board中序号对应的层DcodeTable
    // VSDK_EXPORT int vSDK_Board_GetDCodeTableByIndex(Board _Board, const int _DCodeTableIndex, DcodeTable &_DcodeTable);
    int vSDK_Board_GetDCodeTableByIndex(void* Board, const int DCodeTableIndex, void* &DcodeTable);

//-------------------------------------------------------------
//Net相关
 //Board中添加Net
    // VSDK_EXPORT int vSDK_Board_AddNet(Board _Board, const int _NetID, const char* _NetName, Net &_Net);
    int vSDK_Board_AddNet(void* Board, const int NetID, const char* NetName, void* &Net);

 //获取Board中层Net数量
    // VSDK_EXPORT int vSDK_Board_GetNetListCount(Board _Board, int &_NetCount);
    int vSDK_Board_GetNetListCount(void* Board, int &NetCount);

 //根据序号（0~n），获取Board中序号对应的网络Net
    // VSDK_EXPORT int vSDK_Board_GetNetByIndex(Board _Board, int _NetIndex, Net &_Net);
    int vSDK_Board_GetNetByIndex(void* Board, int NetIndex, void* &Net);

 //根据网络ID获取网络Net
    // VSDK_EXPORT int vSDK_Board_GetNetByID(Board _Board, int _NetID, Net &_Net);
    int vSDK_Board_GetNetByID(void* Board, int NetID, void* &Net);

 //根据网络名称获取网络Net
    // VSDK_EXPORT int vSDK_Board_GetNetByName(Board _Board, const char* _NetName, Net &_Net);
    int vSDK_Board_GetNetByName(void* Board, const char* NetName, void* &Net);

 //根据网络ID检查网络是否存在并获取网络Net
    // VSDK_EXPORT int vSDK_Board_NetExistByNetId(Board _Board, int _NetID, bool &IfExist, Net &_Net);
    int vSDK_Board_NetExistByNetId(void* Board, int NetID, bool &IfExist, void* &Net);

 //根据网络名称检查网络是否存在并获取网络Net
    // VSDK_EXPORT int vSDK_Board_NetExistByNetName(Board _Board, const char* _NetName, bool &IfExist, Net &_Net);
    int vSDK_Board_NetExistByNetName(void* Board, const char* NetName, bool &IfExist, void* &Net);

 //根据元件ID和引脚ID获取网络ID
    // VSDK_EXPORT int vSDK_Board_NetIDByPartPinID(Board _Board, const int _iPartID, const int _iPinID, int &_NetID);
    int vSDK_Board_NetIDByPartPinID(void* Board, const int IPartID, const int IPinID, int &NetID);

//-------------------------------------------------------------
//Symbol相关
 //Board中添加Symbol
    // VSDK_EXPORT int vSDK_Board_AddSymbol(Board _Board, Symbol &_Symbol);
    int vSDK_Board_AddSymbol(void* Board, void* &Symbol);

 //获取Board中Symbol数量
    // VSDK_EXPORT int vSDK_Board_GetSymbolListCount(Board _Board, int &_SymbolCount);
    int vSDK_Board_GetSymbolListCount(void* Board, int &SymbolCount);

 //根据序号（0~n），获取Board中序号对应的Symbol
    // VSDK_EXPORT int vSDK_Board_GetSymbolByIndex(Board _Board, const int _SymbolIndex, Symbol &_Symbol);
    int vSDK_Board_GetSymbolByIndex(void* Board, const int SymbolIndex, void* &Symbol);

 //根据SymbolID获取Symbol
    // VSDK_EXPORT int vSDK_Board_GetSymbolByID(Board _Board, const int _SymbolID, Symbol &_Symbol);
    int vSDK_Board_GetSymbolByID(void* Board, const int SymbolID, void* &Symbol);

 //根据Symbol名称获取Symbol
    // VSDK_EXPORT int vSDK_Board_GetSymbolByName(Board _Board, const char* _SymbolName, Symbol &_Symbol);
    int vSDK_Board_GetSymbolByName(void* Board, const char* SymbolName, void* &Symbol);

//-------------------------------------------------------------
//PadGroup相关
 //Board中添加PadGroup
    // VSDK_EXPORT int vSDK_Board_AddPadGroup(Board _Board, const int _PadGroupID, const char* _PadGroupName, PadGroup &_PadGroup);
    int vSDK_Board_AddPadGroup(void* Board, const int PadGroupID, const char* PadGroupName, void* &PadGroup);

 //获取Board中PadGroup数量
    // VSDK_EXPORT int vSDK_Board_GetPadGroupListCount(Board _Board, int &_PadGroupCount);
    int vSDK_Board_GetPadGroupListCount(void* Board, int &PadGroupCount);

 //根据序号（0~n），获取Board中序号对应的PadGroup
    // VSDK_EXPORT int vSDK_Board_GetPadGroupByIndex(Board _Board, int _PadGroupIndex, PadGroup &_PadGroup);
    int vSDK_Board_GetPadGroupByIndex(void* Board, int PadGroupIndex, void* &PadGroup);

 //根据PadGroupID获取PadGroup
    // VSDK_EXPORT int vSDK_Board_GetPadGroupByID(Board _Board, int _PadGroupID, PadGroup &_PadGroup);
    int vSDK_Board_GetPadGroupByID(void* Board, int PadGroupID, void* &PadGroup);

//-------------------------------------------------------------
//Package相关
 //Board中添加封装
    // VSDK_EXPORT int vSDK_Board_AddPackage(Board _Board, Package &_Package);
    int vSDK_Board_AddPackage(void* Board, void* &Package);

 //获取Board中封装Package数量
    // VSDK_EXPORT int vSDK_Board_GetPackageListCount(Board _Board, int &_PackageCount);
    int vSDK_Board_GetPackageListCount(void* Board, int &PackageCount);

 //根据序号（0~n），获取Board中序号对应的封装Package
    // VSDK_EXPORT int vSDK_Board_GetPackageByIndex(Board _Board, int _PackageIndex, Package &_Package);
    int vSDK_Board_GetPackageByIndex(void* Board, int PackageIndex, void* &Package);

 //根据封装ID获取封装Package
    // VSDK_EXPORT int vSDK_Board_GetPackageByID(Board _Board, const int _PackageId, Package &_Package);
    int vSDK_Board_GetPackageByID(void* Board, const int PackageId, void* &Package);

 //根据封装名称获取封装Package
    // VSDK_EXPORT int vSDK_Board_GetPackageByName(Board _Board, const char* _PackageName, Package &_Package);
    int vSDK_Board_GetPackageByName(void* Board, const char* PackageName, void* &Package);

 //根据封装ID获取封装的图形数据PackageShapes
    // VSDK_EXPORT int vSDK_Board_Package_GetPackageShapesByID(Board _Board, const int _iPackageID, PackageShapes &_PackageShapes);
    int vSDK_Board_Package_GetPackageShapesByID(void* Board, const int IPackageID, void* &PackageShapes);

//-------------------------------------------------------------
//Part相关
 //Board中添加元件
    // VSDK_EXPORT int vSDK_Board_AddPart(Board _Board, Part &_Part);
    int vSDK_Board_AddPart(void* Board, void* &Part);

 //获取Board中元件Part数量
    // VSDK_EXPORT int vSDK_Board_GetPartListCount(Board _Board, int &_PartCount);
    int vSDK_Board_GetPartListCount(void* Board, int &PartCount);

 //根据序号（0~n），获取Board中序号对应的Part
    // VSDK_EXPORT int vSDK_Board_GetPartByIndex(Board _Board, int _PartIndex, Part &_Part);
    int vSDK_Board_GetPartByIndex(void* Board, int PartIndex, void* &Part);

 //根据元件ID获取元件Part
    // VSDK_EXPORT int vSDK_Board_GetPartByID(Board _Board, int _PartID, Part &_Part);
    int vSDK_Board_GetPartByID(void* Board, int PartID, void* &Part);

 //根据元件名称获取元件Part
    // VSDK_EXPORT int vSDK_Board_GetPartByName(Board _Board, const char* _PartName, Part &_Part);
    int vSDK_Board_GetPartByName(void* Board, const char* PartName, void* &Part);

 //根据元件ID,引脚ID获取元件引脚坐标
    // VSDK_EXPORT int vSDK_Board_PartPinPos(Board _Board, const int _iPartID, const int _iPinID, double &_dPosX, double &_dPosY);
    int vSDK_Board_PartPinPos(void* Board, const int IPartID, const int IPinID, double &dPosX, double &dPosY);

 //根据元件ID,引脚ID获取封装的PIN，元件引脚坐标和角度不能直接取用
    // VSDK_EXPORT int vSDK_Board_GetPartPin(Board _Board, const int _iPartID, const int _iPinID, Pin &_Pin);
    int vSDK_Board_GetPartPin(void* Board, const int IPartID, const int IPinID, void* &Pin);

 //根据元件ID获取元件的图形数据PackageShapes（经过元件的Offset变换过的）
    // VSDK_EXPORT int vSDK_Board_Part_GetPackageShapesByID(Board _Board, const int _iPartID, PackageShapes &_PackageShapes);
    int vSDK_Board_Part_GetPackageShapesByID(void* Board, const int IPartID, void* &PackageShapes);

//-------------------------------------------------------------
//Board中添加Via
    // VSDK_EXPORT int vSDK_Board_AddVia(Board _Board, const int NetID, const int _PadGroupID, const char* PadName, Via &_Via);
    int vSDK_Board_AddVia(void* Board, const int NetID, const int PadGroupID, const char* PadName, void* &Via);

 //获取Board中Via数量
    // VSDK_EXPORT int vSDK_Board_GetViaListCount(Board _Board, int &_ViaCount);
    int vSDK_Board_GetViaListCount(void* Board, int &ViaCount);

 //根据序号（0~n），获取Board中序号对应的Via
    // VSDK_EXPORT int vSDK_Board_GetViaByIndex(Board _Board, int _ViaIndex, Via &_Via);
    int vSDK_Board_GetViaByIndex(void* Board, int ViaIndex, void* &Via);

 //根据Via原始编号，获取Via
    // VSDK_EXPORT int vSDK_Board_GetViaByID(Board _Board, const int _iViaID, Via &_Via);
    int vSDK_Board_GetViaByID(void* Board, const int IViaID, void* &Via);

//-------------------------------------------------------------
 //Board中添加Mark
    // VSDK_EXPORT int vSDK_Board_AddMark(Board _Board, Mark &_Mark);
    int vSDK_Board_AddMark(void* Board, void* &Mark);

 //获取Board中Mark数量
    // VSDK_EXPORT int vSDK_Board_GetMarkListCount(Board _Board, int &_MarkCount);
    int vSDK_Board_GetMarkListCount(void* Board, int &MarkCount);

 //根据序号（0~n），获取Board中序号对应的Mark
    // VSDK_EXPORT int vSDK_Board_GetMarkByIndex(Board _Board, const int _MarkIndex, Mark &_Mark);
    int vSDK_Board_GetMarkByIndex(void* Board, const int MarkIndex, void* &Mark);

 //根据MarkID获取Mark
    // VSDK_EXPORT int vSDK_Board_GetMarkByID(Board _Board, const int _MarkID, Mark &_Mark);
    int vSDK_Board_GetMarkByID(void* Board, const int MarkID, void* &Mark);

 //根据Mark名称获取Mark
    // VSDK_EXPORT int vSDK_Board_GetMarkByName(Board _Board, const char* _MarkName, Mark &_Mark);
    int vSDK_Board_GetMarkByName(void* Board, const char* MarkName, void* &Mark);

 //根据MarkID删除Mark
    // VSDK_EXPORT int vSDK_Board_DeleteMarkByID(Board _Board, const int _MarkID);
    int vSDK_Board_DeleteMarkByID(void* Board, const int MarkID);

 //根据序号（0~n）删除Mark，如要删除多个，循环时需从后往前删（大序号-->小序号）
    // VSDK_EXPORT int vSDK_Board_DeleteMarkByIndex(Board _Board, const int _MarkIndex);
    int vSDK_Board_DeleteMarkByIndex(void* Board, const int MarkIndex);

 //刷新Mark,新增完Mark或删除完Mark后调用
    // VSDK_EXPORT int vSDK_Board_RefreshMarkList(Board _Board);
    int vSDK_Board_RefreshMarkList(void* Board);

 //创建模糊匹配指针
 //VSDK_EXPORT int vSDK_CreateRegex(void* &_regex);
 //执行判断字符串模糊匹配
 //VSDK_EXPORT int vSDK_Regex_RegexStr(void* _regex, const char* _str, const char* _expression_str, bool &_bValue);
    // VSDK_EXPORT int vSDK_Regex_RegexStr(const char* _str, const char* _expression_str, bool &_bValue);
    int vSDK_Regex_RegexStr(const char* Str, const char* Expressionstr, bool &bValue);

    //获取坐标系名称
    int vSDK_CurrentOriginName(void* pcb, int side, char *&_cOriginName);

    // VSDK_EXPORT int vSDK_OriginTransformation(const double _x, const double _y, const double _angle, const bool _top, double* out_x, double* out_y, double* out_angle, bool* out_top);
    int vSDK_OriginTransformation(const double X, const double Y, const double Angle, const bool Top, double* Outx, double* Outy, double* Outangle, bool* Outtop);

    // VSDK_EXPORT int vSDK_GetPartPosOriginTransformation(void* pcb, const char* panelID, const char* cOriginsName, int objMode, int mainObjID, int SubObjID, double* outx, double* outy, double* outangle, bool* outtop);
    int vSDK_GetPartPosOriginTransformation(void* Pcb, const char* PanelID, const char* COriginsName, int ObjMode, int MainObjID, int SubObjID, double* Outx, double* Outy, double* Outangle, bool* Outtop);

    /*
     * 描述：打开job后获取pcb数据来源类型
     * _iPcbDataSourceType ：1-cad,2-gerber,3-dxf，4-XYFile,-1-未知;
    */
    int vSDK_GetPcbDataSourceType(void* pcb, int &_iPcbDataSourceType);

    // VSDK_EXPORT int vSDK_GetPcbUserOriginParam(void* pcb,char** originName, double* outx, double* outy);
    int vSDK_GetPcbUserOriginParam(void* Pcb, char** OriginName, double* Outx, double* Outy);

    // VSDK_EXPORT int vSDK_GetPcbSelectedParts(void* pcb, void** _TF3Datas, int* count);
    int vSDK_GetPcbSelectedParts(void* Pcb, void** TF3Datas, int* Count);

    /*
     * 描述：根据网络名查询针点；
     * pcb(in):pcb对象指针;
     * nailfileName(in):针点文件名，（默认为空，为空时查询结果为当前显示的针点）
     * netName(in):网络名
     * nailList(out):返回的针点数据列表；
     * num(out):返回的针点数量；
     * return：返回-1,当前工程没有针点数据;
     *         返回0，按条件查询没有结果;
     *         返回1，返回成功;
    */
    //根据网络名查询针点
    int vSDK_FindNailsByNetName(void* _Board, const char* fileName, const char* netName, TNailInfo **nailList, int *num);
    //根据NetID查询针点
    int vSDK_FindNailsByNetID(void* _Board, const char* fileName, int netID, TNailInfo **nailList, int *num);
    //根据nailNumber 查询针点
    int vSDK_FindNailsByNailNumber(void* _Board, const char* fileName, int nailNumber, TNailInfo **nailList, int *num);
    //SMT里PD刷新
    int vSDK_MachinePD_PartData_Update(void* _Board, void **_MachinePD_PartData, int _iCount);
    //package重新设了图形之后，需要刷新一下绘图数据
    int vSDK_Job_UpdatePartDraw(void* _Job, void* _Pcb, const char *pkgName);
    //实物数据重新扩展
    int vSDK_Pcb_expandComponentData(void* _Pcb);
    //删除层对象后层的保存和重加载
    int vSDK_Pcb_SaveAndLoadLayerAfterDeleteObj(void* _Pcb, const char* layerName);

//----original file----vsdk_boms.h
//BOM相关
    // VSDK_EXPORT int vSDK_BOM_GetName(BOM _BOM, char* &_cBOMName);
    int vSDK_BOM_GetName(void* BOM, char* &cBOMName);

    // VSDK_EXPORT int vSDK_BOM_GetPath(BOM _BOM, char* &_cBOMPath);
    int vSDK_BOM_GetPath(void* BOM, char* &cBOMPath);

 //const int _Flag(主料或替代料标记；0-主料，1-替换料)
    // VSDK_EXPORT int vSDK_BOM_AddPN(BOM _BOM, const char* _PNName, const int _Flag, PN &_PN);
    int vSDK_BOM_AddPN(void* BOM, const char* PNName, const int Flag, void* &PN);

 //获取BOM中PN数量
    // VSDK_EXPORT int vSDK_BOM_GetPNListCount(BOM _BOM, int &_PNCount);
    int vSDK_BOM_GetPNListCount(void* BOM, int &PNCount);

 //根据序号（0~n），获取BOM中序号对应的PN
    // VSDK_EXPORT int vSDK_BOM_GetPNByIndex(BOM _BOM, int _Index, PN &_PN);
    int vSDK_BOM_GetPNByIndex(void* BOM, int Index, void* &PN);

 //获取BOM中主PN数量
    // VSDK_EXPORT int vSDK_BOM_GetMainPNListCount(BOM _BOM, int &_PNCount);
    int vSDK_BOM_GetMainPNListCount(void* BOM, int &PNCount);

 //根据主PN数量循环序号（0~n），获取BOM中序号对应的主PN
    // VSDK_EXPORT int vSDK_BOM_GetMainPNByIndex(BOM _BOM, int _Index, PN &_PN);
    int vSDK_BOM_GetMainPNByIndex(void* BOM, int Index, void* &PN);

 //获取PN的PNName
    // VSDK_EXPORT int vSDK_BOM_PN_GetPNName(PN _PN, char* &_PNName);
    int vSDK_BOM_PN_GetPNName(void* PN, char* &PNName);

 //获取主料，替代料标记；0-主料，1-替换料
    // VSDK_EXPORT int vSDK_BOM_PN_GetPNFlag(PN _PN, int &_Flag);
    int vSDK_BOM_PN_GetPNFlag(void* PN, int &Flag);

 //获取主料
    // VSDK_EXPORT int vSDK_BOM_PN_AddAltPN(PN _PN, const char* _cAltPN);
    int vSDK_BOM_PN_AddAltPN(void* PN, const char* CAltPN);

 //获取主料关联的替代料数量
    // VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsCount(PN _PN, int &_AltPNCount);
    int vSDK_BOM_PN_GetAltPNsCount(void* PN, int &AltPNCount);

 //根据序号（0~n），获取主料关联中序号对应的替代料
    // VSDK_EXPORT int vSDK_BOM_PN_GetAltPNsByIndex(PN _PN, const int _Index, char* &_cAltPN);
    int vSDK_BOM_PN_GetAltPNsByIndex(void* PN, const int Index, char* &cAltPN);

    // VSDK_EXPORT int vSDK_BOM_PN_AddPNParam(PN _PN, const char* _cKey, const char* _cValue);
    int vSDK_BOM_PN_AddPNParam(void* PN, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsCount(PN _PN, int &_ParamsCount);
    int vSDK_BOM_PN_GetPNParamsCount(void* PN, int &ParamsCount);

    // VSDK_EXPORT int vSDK_BOM_PN_GetPNParamsByIndex(PN _PN, const int _Index, char* &_cKey, char* &_cValue);
    int vSDK_BOM_PN_GetPNParamsByIndex(void* PN, const int Index, char* &cKey, char* &cValue);

    // VSDK_EXPORT int vSDK_BOM_PN_AddPartName(PN _PN, const char* _cPartName);
    int vSDK_BOM_PN_AddPartName(void* PN, const char* CPartName);

    // VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesCount(PN _PN, int &_PartNameCount);
    int vSDK_BOM_PN_GetPartNamesCount(void* PN, int &PartNameCount);

    // VSDK_EXPORT int vSDK_BOM_PN_GetPartNamesByIndex(PN _PN, const int _Index, char* &_cPartName);
    int vSDK_BOM_PN_GetPartNamesByIndex(void* PN, const int Index, char* &cPartName);

    // VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartNameCount(PN _PN, int &_PartNameCount);
    int vSDK_BOM_PN_GetCADLinkPartNameCount(void* PN, int &PartNameCount);

    // VSDK_EXPORT int vSDK_BOM_PN_GetCADLinkPartName(PN _PN, const int _Index, char* &_cPartName);
    int vSDK_BOM_PN_GetCADLinkPartName(void* PN, const int Index, char* &cPartName);

    // VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameCount(PN _PN, int &_PartNameCount);
    int vSDK_BOM_PN_GetNoInCADPartNameCount(void* PN, int &PartNameCount);

    // VSDK_EXPORT int vSDK_BOM_PN_GetNoInCADPartNameByIndex(PN _PN, const int _Index, char* &_cPartName);
    int vSDK_BOM_PN_GetNoInCADPartNameByIndex(void* PN, const int Index, char* &cPartName);

//----original file----vsdk_componentdata_unit.h
 //转stp
 //const char* fn：物料颜色配置文件
    // VSDK_EXPORT int vSDK_Component_InitMaterilList(const char* _cFilename);
    int vSDK_Component_InitMaterilList(const char* CFilename);

 //vayo Component转成stp文件，const char* fn: 输出stp的全路径
    // VSDK_EXPORT int vSDK_Component_ComponentToFile_STP(const char* _BodyData_Str,const char* _PinData_Str,const char* str_comptype,const char* _cFilename);
    int vSDK_Component_ComponentToFile_STP(const char* BodyDataStr, const char* PinDataStr, const char* Strcomptype, const char* CFilename);

 //构建Component结构
    // VSDK_EXPORT int vSDK_Create_VayoComponent(void* &_ComponentData);
    int vSDK_Create_VayoComponent(void* &ComponentData);

 //销毁Component结构
    // VSDK_EXPORT int vSDK_Destroy_VayoComponent(void* _ComponentData);
    int vSDK_Destroy_VayoComponent(void* ComponentData);

    // VSDK_EXPORT int vSDK_LoadDataFromString_Pins(void* _ComponentData, const char* _PinData_Str);
    int vSDK_LoadDataFromString_Pins(void* ComponentData, const char* PinDataStr);

    // VSDK_EXPORT int vSDK_LoadDataFromString_BodyPins(void* _ComponentData, const char* _BodyData_Str, const char* _PinData_Str);
    int vSDK_LoadDataFromString_BodyPins(void* ComponentData, const char* BodyDataStr, const char* PinDataStr);

 //Body
    // VSDK_EXPORT int vSDK_GetVayoComponent_BodyDatasCount(void* _ComponentData, int &_BodyPlanesCount);
    int vSDK_GetVayoComponent_BodyDatasCount(void* ComponentData, int &BodyPlanesCount);

 //根据Body序号_iIndex(0~n)获取PadSymbol的Shape
 //注意从实物中获取的void *&_Shape外部都不要释放,最终调用vSDK_Destroy_VayoComponent全释放
    // VSDK_EXPORT int vSDK_GetVayoComponent_BodyDataByIndex(void* _ComponentData, const int _iIndex, double &_h1, double &_h2, char* &_ext_string, void* &_Shape);
    int vSDK_GetVayoComponent_BodyDataByIndex(void* ComponentData, const int IIndex, double &h1, double &h2, char* &extstring, void* &Shape);

 //Pin
    // VSDK_EXPORT int vSDK_GetVayoComponent_PinCount(void* _ComponentData, int &_PinCount);
    int vSDK_GetVayoComponent_PinCount(void* ComponentData, int &PinCount);

    // VSDK_EXPORT int vSDK_GetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, int &_iPinID, int &_PadSymbol_Index, double &_x, double &_y, double &_angle_deg, double &_thinkness, int &_prop1);
    int vSDK_GetVayoComponent_PinDataByIndex(void* ComponentData, const int IIndex, int &iPinID, int &PadSymbolIndex, double &x, double &y, double &angledeg, double &thinkness, int &prop1);

    // VSDK_EXPORT int vSDK_GetVayoComponent_PinPropByIndex(void* _ComponentData, const int _iIndex, char* &_PinName, char* &_PinNumber, int &_Used, int &_EType, int &_MType, int &_Side, int &_prop1, int &_prop2, int &_prop3, int &_prop4, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
    int vSDK_GetVayoComponent_PinPropByIndex(void* ComponentData, const int IIndex, char* &PinName, char* &PinNumber, int &Used, int &EType, int &MType, int &Side, int &prop1, int &prop2, int &prop3, int &prop4, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring);

 //PadSymbol
    // VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolCount(void* _ComponentData, int &_PadSymbolCount);
    int vSDK_GetVayoComponent_PadSymbolCount(void* ComponentData, int &PadSymbolCount);

 //根据PadSymbol序号_iIndex(0~n)获取PadSymbol的Shape
    // VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* &_Shape);
    int vSDK_GetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, const int IIndex, void* &Shape);

    // VSDK_EXPORT int vSDK_GetVayoComponent_PadSymbolPropByIndex(void* _ComponentData, const int _iIndex, int &_LeadType, int &_Pin_Type, double &_Height, int &_EType, int &_MType, int &_Materil_ID, int &_Pin_3DType, char* &_cPINATTRIBUTE, char* &_cPINTYPE, char* &_ext_string);
    int vSDK_GetVayoComponent_PadSymbolPropByIndex(void* ComponentData, const int IIndex, int &LeadType, int &PinType, double &Height, int &EType, int &MType, int &MaterilID, int &Pin3DType, char* &cPINATTRIBUTE, char* &cPINTYPE, char* &extstring);

    // VSDK_EXPORT int vSDK_GetVayoComponent_PolarityInfo(void *_ComponentData, double &_dX, double &_dY, double &_dAngle, void *&_Shape, char *&_ext_string);
    int vSDK_GetVayoComponent_PolarityInfo(void *_ComponentData, double &_dX, double &_dY, double &_dAngle, void *&_Shape, char *&_ext_string);

 //--------
 //压入实物数据
    // VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolCount(void* _ComponentData, const int _PadSymbolCount);
    int vSDK_SetVayoComponent_PadSymbolCount(void* ComponentData, const int PadSymbolCount);

    // VSDK_EXPORT int vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* _ComponentData, const int _iIndex, void* _Shape);
    int vSDK_SetVayoComponent_PadSymbolShapeByIndex(void* ComponentData, const int IIndex, void* Shape);

    // VSDK_EXPORT int vSDK_SetVayoComponent_PinCount(void* _ComponentData, const int _PinCount);
    int vSDK_SetVayoComponent_PinCount(void* ComponentData, const int PinCount);

    // VSDK_EXPORT int vSDK_SetVayoComponent_PinDataByIndex(void* _ComponentData, const int _iIndex, const int _iPinID, const int _PadSymbol_Index, const double _x, const double _y, const double _angle_deg, const double _thinkness, const int _prop1);
    int vSDK_SetVayoComponent_PinDataByIndex(void* ComponentData, const int IIndex, const int IPinID, const int PadSymbolIndex, const double X, const double Y, const double Angledeg, const double Thinkness, const int Prop1);

 //实物图形转成实物字符串数据
    // VSDK_EXPORT int vSDK_TransformPinsDataToString(void* _ComponentData, char* &_PinData_Str);
    int vSDK_TransformPinsDataToString(void* ComponentData, char* &PinDataStr);

 //--------
 //两个引脚实物COMPTYPE_NAME为AXIAL，AUTOPITCH，按封装的Pitch重新生成实物
    // VSDK_EXPORT int vSDK_GetComponentResetPitch_AutoPitchComponent(const char* SUB_PKG_DATA_GRAPHICS_OUTLINE, const char* SUB_PKG_DATA_GRAPHICS_PINS, double dPitch, char* &out_SUB_PKG_DATA_GRAPHICS_OUTLINE, char* &out_SUB_PKG_DATA_GRAPHICS_PINS);
    int vSDK_GetComponentResetPitch_AutoPitchComponent(const char* SUBPKGDATAGRAPHICSOUTLINE, const char* SUBPKGDATAGRAPHICSPINS, double DPitch, char* &outSUBPKGDATAGRAPHICSOUTLINE, char* &outSUBPKGDATAGRAPHICSPINS);

//----original file----vsdk_dcodetable.h
//DcodeTable
 //获取DcodeTable上对象Dcode数量
    // VSDK_EXPORT int vSDK_DcodeTable_GetDcodeCount(DcodeTable _DcodeTable, int &_DcodeCount);
    int vSDK_DcodeTable_GetDcodeCount(void* DcodeTable, int &DcodeCount);

 //获取Dcode的基本信息根据序号
 //循环_DcodeCount，获取序号对应的Dcode形状数（Dcode有嵌套形状时，_iShapeCount > 1）
    // VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeCount(DcodeTable _DcodeTable, const int _DcodeIndex, int &_ShapeCount);
    int vSDK_DcodeTable_GetDcodeShapeCount(void* DcodeTable, const int DcodeIndex, int &ShapeCount);

 //循环_DcodeCount和二级循环_iShapeCount，获取序号对应的Dcode的第几个图形Shape
    // VSDK_EXPORT int vSDK_DcodeTable_GetDcodeShapeByIndex(DcodeTable _DcodeTable, const int _DcodeIndex, const int _iShapeIndex, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_DcodeTable_GetDcodeShapeByIndex(void* DcodeTable, const int DcodeIndex, const int IShapeIndex, void* &Shape);

 //根据圆形大小及中心点坐标，查找单独圆形Dcode，存在获取单独圆形Dcode的DcodeID
    // VSDK_EXPORT int vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
    int vSDK_DcodeTable_FindRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID);

 //根据矩形大小及中心点坐标，查找单独矩形Dcode，存在获取单独矩形Dcode的DcodeID
    // VSDK_EXPORT int vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable _DcodeTable, const double _CenterX, const double _CenterY, const double _Length, const double _Width, int &_DcodeID);
    int vSDK_DcodeTable_FindRectangleDcodeIDBySize(void* DcodeTable, const double CenterX, const double CenterY, const double Length, const double Width, int &DcodeID);

 //根据两点线段，查找单独两点线段Dcode，存在获取单独两点线段Dcode的DcodeID
    // VSDK_EXPORT int vSDK_DcodeTable_FindLineDcodeIDBySize(DcodeTable _DcodeTable, const double _dSX, const double _dSY, const double _dEX, const double _dEY, const double _Width, int &_DcodeID);
    int vSDK_DcodeTable_FindLineDcodeIDBySize(void* DcodeTable, const double DSX, const double DSY, const double DEX, const double DEY, const double Width, int &DcodeID);

 //根据多边形结点，查找单独多边形Dcode，存在获取多边形Dcode的DcodeID
    // VSDK_EXPORT int vSDK_DcodeTable_FindPolygonDcodeIDBySize(DcodeTable _DcodeTable, ArcOrPoints* &_ArcOrPoints, const int _iCount, int &_DcodeID);
    int vSDK_DcodeTable_FindPolygonDcodeIDBySize(void* DcodeTable, void* &ArcOrPoints, const int ICount, int &DcodeID);

 //Shape* _Shape为Line，Arc时，需先判断线宽的Dcode是否存在，如不存在需先创建线宽Dcode
    // VSDK_EXPORT int vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(DcodeTable _DcodeTable, double _CenterX, double _CenterY, double _Size, int &_DcodeID);
    int vSDK_DcodeTable_FindAndCreateRoundDcodeIDBySize(void* DcodeTable, double CenterX, double CenterY, double Size, int &DcodeID);

 //在D码表DcodeTable中创建新的Dcode
    // VSDK_EXPORT int vSDK_Dcode_CreateDcode(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
    int vSDK_Dcode_CreateDcode(void* DcodeTable, const char* DcodeName, const char* DcodeAliasName, void* &DCode);

 //VSDK_EXPORT int vSDK_Dcode_AddDcodeStart(DcodeTable _DcodeTable, const char* DcodeName, const char* DcodeAliasName, DCode &_DCode);
 //在新建的Dcode中加图形（Shape），支持加多个
    // VSDK_EXPORT int vSDK_Dcode_AddDcodeShape(DcodeTable _DcodeTable, DCode _DCode, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Dcode_AddDcodeShape(void* DcodeTable, void* DCode, void* Shape);

 //新建的Dcode图形加完后，获取Dcode的DcodeID
    // VSDK_EXPORT int vSDK_Dcode_AddDcodeEnd(DcodeTable _DcodeTable, DCode _DCode, int &_DcodeID);
    int vSDK_Dcode_AddDcodeEnd(void* DcodeTable, void* DCode, int &DcodeID);

//----original file----vsdk_dfmmath_conanalysis.h
//筛选objs所用扩展参数
    // VSDK_EXPORT int vSDK_GetLayers_ByCON(Board _Board, const char* _sUnit, const char* _cCONStr, int* &_LayerIDs, int &_LayersNum);
    int vSDK_GetLayers_ByCON(void* Board, const char* SUnit, const char* CCONStr, int* &LayerIDs, int &LayersNum);

    // VSDK_EXPORT int vSDK_GetPartIDs_ByCON(const char* _exefile_path, const char* _sJobPath, Board _Board, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_PartIDs, int &_PartIDsNum);
    int vSDK_GetPartIDs_ByCON(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &PartIDs, int &PartIDsNum);

    // VSDK_EXPORT int vSDK_GetLayerObjs_ByCON(const char* _exefile_path, const char* _sJobPath, Pcb _Pcb, Board _Board, const int _iLayerID, const char* _sUnit, const int _iCONID, const char* _cCONStr, const char* _cOUTStr, const char* _cExtStr, int* &_LayerObjs, int &_ObjsNum);
    int vSDK_GetLayerObjs_ByCON(const char* Exefilepath, const char* SJobPath, void* Pcb, void* Board, const int ILayerID, const char* SUnit, const int ICONID, const char* CCONStr, const char* COUTStr, const char* CExtStr, int* &LayerObjs, int &ObjsNum);

 //_iExcluded_Group(0,1:排除)
 //_OUT_CON(1:条件1, 2:条件2, 0:限制两个条件)
 //_iPartFilter(0:Part, 1:PARTNUMBER, 2:SHAPE)
    // VSDK_EXPORT int vSDK_GetPartIDs_ByOUT(const char* _exefile_path, const char* _sJobPath, Board _Board, const char* _sUnit, const char* _cOUTStr, int &_iExcluded_Group, int &_OUT_CON, int &_iPartFilter, int* &_PartIDs, int &_PartIDsNum);
    int vSDK_GetPartIDs_ByOUT(const char* Exefilepath, const char* SJobPath, void* Board, const char* SUnit, const char* COUTStr, int &iExcludedGroup, int &OUTCON, int &iPartFilter, int* &PartIDs, int &PartIDsNum);

    // VSDK_EXPORT int vSDK_Analysis_ColorValue(const char* _sUnit, const char* _cCOLStr, int &_VenderNum);
    int vSDK_Analysis_ColorValue(const char* SUnit, const char* CCOLStr, int &VenderNum);

    // VSDK_EXPORT int vSDK_GetColor_VenderRangeCountByIndex(const int _iIndex, char* &_cVender, int &_VenderRangeNum);
    int vSDK_GetColor_VenderRangeCountByIndex(const int IIndex, char* &cVender, int &VenderRangeNum);

 //_iRangeValue(1:True,-1:False)，其他时，用范围值
    // VSDK_EXPORT int vSDK_GetColor_VenderRangeMinMaxByIndex(const int _iIndex, const int _iVenderIndex, int &_iRangeValue, double &_RangeMin, double &_RangeMax);
    int vSDK_GetColor_VenderRangeMinMaxByIndex(const int IIndex, const int IVenderIndex, int &iRangeValue, double &RangeMin, double &RangeMax);

    // VSDK_EXPORT int vSDK_DFMRule_LoadLayerObjs(Board _Board, const int _checkType, const int _iLayerID);
    int vSDK_DFMRule_LoadLayerObjs(void* Board, const int CheckType, const int ILayerID);

    // VSDK_EXPORT int vSDK_DFMRule_ClearOneLayerObjs(Board _Board, const int _iLayerID);
    int vSDK_DFMRule_ClearOneLayerObjs(void* Board, const int ILayerID);

    // VSDK_EXPORT int vSDK_DFMRule_ClearLayersObjs(Board _Board);
    int vSDK_DFMRule_ClearLayersObjs(void* Board);

//----original file----vsdk_encdecfunction.h
//----original file----vsdk_layer.h
//Layer相关
    // VSDK_EXPORT int vSDK_Layer_SetLayerID(Layer _Layer, int _LayerID);
    int vSDK_Layer_SetLayerID(void* Layer, int LayerID);

    // VSDK_EXPORT int vSDK_Layer_GetLayerID(Layer _Layer, int &_LayerID);
    int vSDK_Layer_GetLayerID(void* Layer, int &LayerID);

    // VSDK_EXPORT int vSDK_Layer_SetLayerName(Layer _Layer, const char* _LayerName);
    int vSDK_Layer_SetLayerName(void* Layer, const char* LayerName);

    // VSDK_EXPORT int vSDK_Layer_GetLayerName(Layer _Layer, char* &_LayerName);
    int vSDK_Layer_GetLayerName(void* Layer, char* &LayerName);

    // VSDK_EXPORT int vSDK_Layer_SetLayerSide(Layer _Layer, int _LayerSide);
    int vSDK_Layer_SetLayerSide(void* Layer, int LayerSide);

    // VSDK_EXPORT int vSDK_Layer_GetLayerSide(Layer _Layer, int &_LayerSide);
    int vSDK_Layer_GetLayerSide(void* Layer, int &LayerSide);

    // VSDK_EXPORT int vSDK_Layer_SetLayerType(Layer _Layer, int _LayerType);
    int vSDK_Layer_SetLayerType(void* Layer, int LayerType);

    // VSDK_EXPORT int vSDK_Layer_GetLayerType(Layer _Layer, int &_LayerType);
    int vSDK_Layer_GetLayerType(void* Layer, int &LayerType);

    // VSDK_EXPORT int vSDK_Layer_SetLayerThickness(Layer _Layer, double _LayerThickness);
    int vSDK_Layer_SetLayerThickness(void* Layer, double LayerThickness);

    // VSDK_EXPORT int vSDK_Layer_GetLayerThickness(Layer _Layer, double &_LayerThickness);
    int vSDK_Layer_GetLayerThickness(void* Layer, double &LayerThickness);

    // VSDK_EXPORT int vSDK_Layer_SetReshThickness(Layer _Layer, double _LayerThickness);
    int vSDK_Layer_SetReshThickness(void* Layer, double LayerThickness);

    // VSDK_EXPORT int vSDK_Layer_GetReshThickness(Layer _Layer, double &_LayerThickness);
    int vSDK_Layer_GetReshThickness(void* Layer, double &LayerThickness);

    // VSDK_EXPORT int vSDK_Layer_SetPositive(Layer _Layer, bool _isPositive);
    int vSDK_Layer_SetPositive(void* Layer, bool IsPositive);

    // VSDK_EXPORT int vSDK_Layer_GetPositive(Layer _Layer, bool &_isPositive);
    int vSDK_Layer_GetPositive(void* Layer, bool &isPositive);

    // VSDK_EXPORT int vSDK_Layer_SetLayerSort(Layer _Layer, int _iLayerSort);
    int vSDK_Layer_SetLayerSort(void* Layer, int ILayerSort);

    // VSDK_EXPORT int vSDK_Layer_GetLayerSort(Layer _Layer, int &_iLayerSort);
    int vSDK_Layer_GetLayerSort(void* Layer, int &iLayerSort);

    // VSDK_EXPORT int vSDK_Layer_SetStartName(Layer _Layer, const char* _cStartName);
    int vSDK_Layer_SetStartName(void* Layer, const char* CStartName);

    // VSDK_EXPORT int vSDK_Layer_GetStartName(Layer _Layer, char* &_cStartName);
    int vSDK_Layer_GetStartName(void* Layer, char* &cStartName);

    // VSDK_EXPORT int vSDK_Layer_SetEndName(Layer _Layer, const char* _cEndName);
    int vSDK_Layer_SetEndName(void* Layer, const char* CEndName);

    // VSDK_EXPORT int vSDK_Layer_GetEndName(Layer _Layer, char* &_cEndName);
    int vSDK_Layer_GetEndName(void* Layer, char* &cEndName);

    //根据层ID判断层是否Gerber层
    //VSDK_EXPORT int vSDK_LayerIsGerberLayer(Board _Board, const int _iLayerID, bool &_bIsGerber);
    int vSDK_LayerIsGerberLayer(void* Board, const int _iLayerID, bool &_bIsGerber);
    //根据层ID判断层是否BackDrill层
    //VSDK_EXPORT int vSDK_LayerIsBackDrillLayer(Board _Board, int _iDrillLayerID, bool &_bIsBackDrill);
    int vSDK_LayerIsBackDrillLayer(void* _Board, int _iDrillLayerID, bool &_bIsBackDrill);

 //获取层附加属性的数量
    // VSDK_EXPORT int vSDK_Layer_GetPropertyCount(Layer _Layer, int &_PropertyCount);
    int vSDK_Layer_GetPropertyCount(void* Layer, int &PropertyCount);

 //根据序号（0~n），获取层附加属性对应的Key和值
    // VSDK_EXPORT int vSDK_Layer_GetPropertyByIndex(Layer _Layer, int _iIndex, char* &_ckey, char* &_cvalue);
    int vSDK_Layer_GetPropertyByIndex(void* Layer, int IIndex, char* &ckey, char* &cvalue);

 //给层添加附加属性Key和值
    // VSDK_EXPORT int vSDK_Layer_AddProperty(Layer _Layer, const char* _ckey, const char* _cvalue);
    int vSDK_Layer_AddProperty(void* Layer, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPropertyByKey(Layer _Layer, const char* _Key, char* &_cValue);
    int vSDK_Layer_GetLayerPropertyByKey(void* Layer, const char* Key, char* &cValue);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPropertyExist(Board _Board, const char* _LayerName, const char* _Key, bool &_IfExist);
    int vSDK_Layer_GetLayerPropertyExist(void* Board, const char* LayerName, const char* Key, bool &IfExist);

    // VSDK_EXPORT int vSDK_Layer_AddLayerProperty(Board _Board, char* _LayerName, char* _Key, char* _Value);
    int vSDK_Layer_AddLayerProperty(void* Board, char* LayerName, char* Key, char* Value);

    // VSDK_EXPORT int vSDK_Layer_DeleteLayerProperty(Board _Board, char* _LayerName, char* _Key);
    int vSDK_Layer_DeleteLayerProperty(void* Board, char* LayerName, char* Key);

 //获取孔层通过那些信号层
    // VSDK_EXPORT int vSDK_GetDrillLayer_ThroughSignalLayer(Board _Board, const int _Drill_LayerID, int* &_ThroughSignalLayerIDs, int &_ThroughSignalLayerIDs_Count);
    int vSDK_GetDrillLayer_ThroughSignalLayer(void* Board, const int DrillLayerID, int* &ThroughSignalLayerIDs, int &ThroughSignalLayerIDsCount);

    // VSDK_EXPORT int vSDK_Layer_GetLayerBound(Layer _Layer, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
    int vSDK_Layer_GetLayerBound(void* Layer, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist);

    // VSDK_EXPORT int vSDK_Layer_GetDCodeTableIndexByLayerId(Board _Board, const int _LayerID, int &_DCodeTableIndex);
    int vSDK_Layer_GetDCodeTableIndexByLayerId(void* Board, const int LayerID, int &DCodeTableIndex);

    // VSDK_EXPORT int vSDK_Layer_GetDcodeCountByLayerId(Board _Board, const int _LayerId, int &_DcodeCount, DcodeTable &_DcodeTable);
    int vSDK_Layer_GetDcodeCountByLayerId(void* Board, const int LayerId, int &DcodeCount, void* &DcodeTable);

 //只支持圆心为(0, 0)的圆形Dcode；用于圆头线获取线头DCode
    // VSDK_EXPORT int vSDK_Layer_ByCircleSize_GetDCodeID(Board _Board, const int _LayerId, double _Size, int &_DcodeID);
    int vSDK_Layer_ByCircleSize_GetDCodeID(void* Board, const int LayerId, double Size, int &DcodeID);

 //加载层，要获取层上object，已经加载了层
    // VSDK_EXPORT int vSDK_Layer_LoadLayerByLayerID(Board _Board, const int _LayerID);
    int vSDK_Layer_LoadLayerByLayerID(void* Board, const int LayerID);

 //获取层图形的范围，前提已经加载了层
    // VSDK_EXPORT int vSDK_Layer_GetLayerBoundByLayerID(Board _Board, int LayerId, double &_dMinX, double &_dMinY, double &_dMaxX, double &_dMaxY, bool &_bBoundExist);
    int vSDK_Layer_GetLayerBoundByLayerID(void* Board, int LayerId, double &dMinX, double &dMinY, double &dMaxX, double &dMaxY, bool &bBoundExist);

 //获取层上对象数量
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectCount(Board _Board, int _LayerID, int &_iObjectCount);
    int vSDK_Layer_GetLayerObjectCount(void* Board, int LayerID, int &iObjectCount);

 //循环_iObjectCount，获取序号对应的Object的Positive（true：正片，false：负片）
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectPositive(Board _Board, int _LayerID, int _iObjectIndex, bool &_Positive);
    int vSDK_Layer_GetLayerObjectPositive(void* Board, int LayerID, int IObjectIndex, bool &Positive);

 //循环_iObjectCount，获取序号对应的Object的图形类型；1：Pad，2：Line，3：ARC，4：Polygon或嵌套Polygons, 5:两点线段，11：文字，12：图片
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectType(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeType);
    int vSDK_Layer_GetLayerObjectType(void* Board, int LayerID, int IObjectIndex, int &iShapeType);
    //获取序号对应的Object的面积
    int vSDK_Layer_GetLayerObjectArea(void* _Board, int _LayerID, int _iObjectIndex, double &_dArea);


 //获取序号对应的Object的DCodeIndex
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectDCodeIndex(Board _Board, int _LayerID, int _iObjectIndex, int &_DCodeIndex);
    int vSDK_Layer_GetLayerObjectDCodeIndex(void* Board, int LayerID, int IObjectIndex, int &DCodeIndex);

 //获取序号对应的Object的基本参数信息
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfos(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum);
    int vSDK_Layer_GetLayerObjectInfos(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum);

    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectInfosEx(Board _Board, int _LayerID, int _iObjectIndex, int &iObjFeatureType, PADTYPE** Type, int* TypeNum, PADTYPESTRING** TypeStr, int* TypeStrNum, int* codeID, char* &SymbolName_Buffer, int buffer_size, double &Symbol_size_w, double &Symbol_size_h, double &Symbol_Angle, int* Symbol_Mir, int* positive_or_negativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CW_Or_CCW, double &DX, double &DY);
    int vSDK_Layer_GetLayerObjectInfosEx(void* Board, int LayerID, int IObjectIndex, int &iObjFeatureType, void** Type, int* TypeNum, void** TypeStr, int* TypeStrNum, int* CodeID, char* &SymbolNameBuffer, int Buffersize, double &Symbolsizew, double &Symbolsizeh, double &SymbolAngle, int* SymbolMir, int* Positiveornegativet, double &x, double &y, double &xs, double &ys, double &xe, double &ye, double &xc, double &yc, int* CWOrCCW, double &DX, double &DY);

 //循环_iObjectCount，获取序号对应的Object形状数（嵌套多边形和Dcode有嵌套形状时，_iShapeCount > 1）
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeCount(Board _Board, int _LayerID, int _iObjectIndex, int &_iShapeCount);
    int vSDK_Layer_GetLayerObjectShapeCount(void* Board, int LayerID, int IObjectIndex, int &iShapeCount);

 //循环_iObjectCount和二级循环_iShapeCount，获取序号对应的Object的第几个图形Shape
 //Shape* &_Shape使用完需vSDK_Shape_DestroyShape
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectShapeByIndex(Board _Board, int _LayerID, int _iObjectIndex, int _iShapeIndex, int &_Mirror, double &_Angle, int &_DcodeId, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Layer_GetLayerObjectShapeByIndex(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, int &Mirror, double &Angle, int &DcodeId, void* &Shape);
    int vSDK_Layer_GetLayerObjectNewShapeByIndex(void* Board, int LayerID, int IObjectIndex, int IShapeIndex, void* &Shape);
 //加Object，根据Dcode
    // VSDK_EXPORT int vSDK_Layer_AddShapeByDcode(Board _Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId);
    int vSDK_Layer_AddShapeByDcode(void* Board, int LayerId, int NetID, int Mirror, double Angle, int DcodeId, bool PositiveNegative, double X, double Y, int &LayerObjectId);

    // VSDK_EXPORT int vSDK_Layer_AddShapeByLine(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
    int vSDK_Layer_AddShapeByLine(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);

    // VSDK_EXPORT int vSDK_Layer_AddShapeByArc(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
    int vSDK_Layer_AddShapeByArc(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);

 //有嵌套多边形时，需调用Start，End
    // VSDK_EXPORT int vSDK_Layer_AddShapeGroupPolygonsStart(Board _Board, int LayerId, int NetID, bool PositiveNegative, void* &_GroupPolygons, int &LayerObjectId);
    int vSDK_Layer_AddShapeGroupPolygonsStart(void* Board, int LayerId, int NetID, bool PositiveNegative, void* &GroupPolygons, int &LayerObjectId);

    // VSDK_EXPORT int vSDK_Layer_AddShapeGroupPolygonsEnd(Board _Board, int LayerId, void* _GroupPolygons);
    int vSDK_Layer_AddShapeGroupPolygonsEnd(void* Board, int LayerId, void* GroupPolygons);

 //如无嵌套，void* _GroupPolygons传nullptr
    // VSDK_EXPORT int vSDK_Layer_AddShapeByPolygon(Board _Board, int LayerId, int NetID, void* _GroupPolygons, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
    int vSDK_Layer_AddShapeByPolygon(void* Board, int LayerId, int NetID, void* GroupPolygons, void* Shape, int &LayerObjectId);

    // VSDK_EXPORT int vSDK_Layer_AddShapeByContinuousLine(Board _Board, int LayerId, int NetID, VSDK_SHAPE_LIB::Shape* _Shape, int &LayerObjectId);
    int vSDK_Layer_AddShapeByContinuousLine(void* Board, int LayerId, int NetID, void* Shape, int &LayerObjectId);

 //加文字； iAlignment(对齐方式,9个); iMirror(镜像); iTrend(走向 即横排竖)
 //sFont(字体名称); dFontHeight(字体高度); dFontWidth(字体宽度); dFontGap(字间距);
 //iFontType(0:正常,1:粗体,2:斜体,3:下划线等标记)
    // VSDK_EXPORT int vSDK_Layer_AddText(Board _Board, int layerID, char* sText, double dX, double dY, int iAlignment, double dAngle, int iMirror, int iTrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, char* sFont, double dFontHeight, double dFontWidth, double dFontGap, int iFontType, int &LayerObjectId);
    int vSDK_Layer_AddText(void* Board, int LayerID, char* SText, double DX, double DY, int IAlignment, double DAngle, int IMirror, int ITrend, double TextWMin, double TextWMax, double TextHMin, double TextHMax, char* SFont, double DFontHeight, double DFontWidth, double DFontGap, int IFontType, int &LayerObjectId);

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
    // VSDK_EXPORT int vSDK_Layer_GetObject_Text(Board _Board, const int layerid, const int objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType);
    int vSDK_Layer_GetObject_Text(void* Board, const int Layerid, const int Objid, char* &sText, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, int &iTrend, double &TextWMin, double &TextWMax, double &TextHMin, double &TextHMax, char* &sFont, double &dFontHeight, double &dFontWidth, double &dFontGap, int &iFontType);

 //const char* _sImageName复制图片的新名称，添加之前需Copy原始图片文件到当前的PCB目录下
 //const char* _sImageOriginalFullPath原始图片文件的全路径，作为描述信息保存
 //double dImageWidth, //图片显示宽度
 //double dImageHeight, //图片显示高度
    // VSDK_EXPORT int vSDK_Layer_AddObjectImage(Board _Board, int layerID, const char* _sImageName, const char* _sImageOriginalFullPath, double dX, double dY,int iAlignment,double dAngle,int iMirror, double dImageWidth, double dImageHeight, int iImageType, int &LayerObjectId);
    int vSDK_Layer_AddObjectImage(void* Board, int LayerID, const char* SImageName, const char* SImageOriginalFullPath, double DX, double DY, int IAlignment, double DAngle, int IMirror, double DImageWidth, double DImageHeight, int IImageType, int &LayerObjectId);

 //vSDK_Layer_GetLayerObjectType返回的_iShapeType；11：文字，12：图片
    // VSDK_EXPORT int vSDK_Layer_GetObject_Image(Board _Board, const int layerid, const int objid, char* &_cImageName, char* &_cImageOriginalFullPath, double &dX, double &dY,int &iAlignment,double &dAngle,int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType);
    int vSDK_Layer_GetObject_Image(void* Board, const int Layerid, const int Objid, char* &cImageName, char* &cImageOriginalFullPath, double &dX, double &dY, int &iAlignment, double &dAngle, int &iMirror, double &dImageWidth, double &dImageHeight, int &iImageType);

 //----------------------------------------
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, const int _iValue);
    int vSDK_Layer_SetLayerObjectTypeValue(void* Board, const int LayerId, const int LayerObjectId, const int Type, const int IValue);

    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectTypeValue(Board _Board, const int LayerId, const int LayerObjectId, const int _Type, int &_iValue);
    int vSDK_Layer_GetLayerObjectTypeValue(void* Board, const int LayerId, const int LayerObjectId, const int Type, int &iValue);

    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeID(Board _Board, int LayerId, const int LayerObjectId, int &_DcodeID, bool &_DcodeExist);
    int vSDK_Layer_GetLayerObjectDcodeID(void* Board, int LayerId, const int LayerObjectId, int &DcodeID, bool &DcodeExist);

    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, const int NetID);
    int vSDK_Layer_SetLayerObjectNetID(void* Board, int LayerId, const int LayerObjectId, const int NetID);

    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectNetID(Board _Board, int LayerId, const int LayerObjectId, int &NetID);
    int vSDK_Layer_GetLayerObjectNetID(void* Board, int LayerId, const int LayerObjectId, int &NetID);

    // VSDK_EXPORT int vSDK_Layer_SetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, const int PartID);
    int vSDK_Layer_SetLayerPadPartID(void* Board, int LayerId, const int LayerObjectId, const int PartID);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadPartID(Board _Board, int LayerId, const int LayerObjectId, int &PartID);
    int vSDK_Layer_GetLayerPadPartID(void* Board, int LayerId, const int LayerObjectId, int &PartID);

    // VSDK_EXPORT int vSDK_Layer_SetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, const int PinID);
    int vSDK_Layer_SetLayerPadPinID(void* Board, int LayerId, const int LayerObjectId, const int PinID);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadPinID(Board _Board, int LayerId, const int LayerObjectId, int &PinID);
    int vSDK_Layer_GetLayerPadPinID(void* Board, int LayerId, const int LayerObjectId, int &PinID);

 //SMD 1:NO,2:YES,4:NONE
    // VSDK_EXPORT int vSDK_Layer_SetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, const int SMD);
    int vSDK_Layer_SetLayerPadSMD(void* Board, int LayerId, const int LayerObjectId, const int SMD);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadSMD(Board _Board, int LayerId, const int LayerObjectId, int &SMD);
    int vSDK_Layer_GetLayerPadSMD(void* Board, int LayerId, const int LayerObjectId, int &SMD);

 //PLATED 1:NO,2:YES,4:NONE
    // VSDK_EXPORT int vSDK_Layer_SetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, const int Plated);
    int vSDK_Layer_SetLayerPadPlated(void* Board, int LayerId, const int LayerObjectId, const int Plated);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadPlated(Board _Board, int LayerId, const int LayerObjectId, int &Plated);
    int vSDK_Layer_GetLayerPadPlated(void* Board, int LayerId, const int LayerObjectId, int &Plated);

 //USAGE 1:PIN,2:VIA,4:NONE
    // VSDK_EXPORT int vSDK_Layer_SetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, const int Usage);
    int vSDK_Layer_SetLayerPadUsage(void* Board, int LayerId, const int LayerObjectId, const int Usage);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadUsage(Board _Board, int LayerId, const int LayerObjectId, int &Usage);
    int vSDK_Layer_GetLayerPadUsage(void* Board, int LayerId, const int LayerObjectId, int &Usage);

 //Testpoint 1:NO,2:YES
    // VSDK_EXPORT int vSDK_Layer_SetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, const int Testpoint);
    int vSDK_Layer_SetLayerPadTestpoint(void* Board, int LayerId, const int LayerObjectId, const int Testpoint);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadTestpoint(Board _Board, int LayerId, const int LayerObjectId, int &Testpoint);
    int vSDK_Layer_GetLayerPadTestpoint(void* Board, int LayerId, const int LayerObjectId, int &Testpoint);

 //Fiducial 1:NO,2:YES
    // VSDK_EXPORT int vSDK_Layer_SetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, const int Fiducial);
    int vSDK_Layer_SetLayerPadFiducial(void* Board, int LayerId, const int LayerObjectId, const int Fiducial);

    // VSDK_EXPORT int vSDK_Layer_GetLayerPadFiducial(Board _Board, int LayerId, const int LayerObjectId, int &Fiducial);
    int vSDK_Layer_GetLayerPadFiducial(void* Board, int LayerId, const int LayerObjectId, int &Fiducial);

 //----------------------------------------
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, const char* _cValue);
    int vSDK_Layer_SetLayerObjectExtendedParameter(void* Board, int LayerId, const int LayerObjectId, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectExtendedParameter(Board _Board, int LayerId, const int LayerObjectId, const char* _cKey, char* &_cValue);
    int vSDK_Layer_GetLayerObjectExtendedParameter(void* Board, int LayerId, const int LayerObjectId, const char* CKey, char* &cValue);

 //Object的编辑
 //非焊盘Line修改坐标
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectLinePosition(Board _Board, int LayerID, int iObjectIndex, double StartX,double StartY,double EndX,double EndY);
    int vSDK_Layer_SetLayerObjectLinePosition(void* Board, int LayerID, int IObjectIndex, double StartX, double StartY, double EndX, double EndY);

 //非焊盘Line修改线宽
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectLineWidth(Board _Board, int LayerID, int iObjectIndex, double LineWidth);
    int vSDK_Layer_SetLayerObjectLineWidth(void* Board, int LayerID, int IObjectIndex, double LineWidth);

 //非焊盘ARC修改坐标
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcPosition(Board _Board, int LayerID, int iObjectIndex, double CenterX,double CenterY,double Radius,double StartAngle,double AngleRotate);
    int vSDK_Layer_SetLayerObjectArcPosition(void* Board, int LayerID, int IObjectIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate);

 //非焊盘ARC修改宽
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectArcWidth(Board _Board, int LayerID, int iObjectIndex, double Width);
    int vSDK_Layer_SetLayerObjectArcWidth(void* Board, int LayerID, int IObjectIndex, double Width);

 //非焊盘Polygon修改图形
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPolygon(Board _Board, int LayerID, int iObjectIndex, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Layer_SetLayerObjectPolygon(void* Board, int LayerID, int IObjectIndex, void* Shape);

 //VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodes(Board _Board, int LayerId, int iObjectIndex, int &_Num);//根据层对象Id获取对象Dcode List
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectDcodeShapeCount(Board _Board, int LayerId, int iObjectIndex, int &_iShapeCount);
    int vSDK_Layer_GetLayerObjectDcodeShapeCount(void* Board, int LayerId, int IObjectIndex, int &iShapeCount);

 //修改组合图形坐标
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPosition(Board _Board, int LayerID, int iObjectIndex, double _X, double _Y);
    int vSDK_Layer_SetLayerObjectPadPosition(void* Board, int LayerID, int IObjectIndex, double X, double Y);

 //Dcode list只有一个的时候可用，否则返回0失败，修改单个坐标
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadCircleRadius(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Radius);
    int vSDK_Layer_SetLayerObjectPadCircleRadius(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Radius);

 //修改矩形焊盘的长宽
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadRectangle(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Length,double Width);
    int vSDK_Layer_SetLayerObjectPadRectangle(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Length, double Width);

 //修改Line焊盘的起点和终点
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadLinePosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double StartX,double StartY,double EndX,double EndY);
    int vSDK_Layer_SetLayerObjectPadLinePosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double EndX, double EndY);

 //修改Line焊盘的长宽
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadLineWidth(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Width);
    int vSDK_Layer_SetLayerObjectPadLineWidth(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width);

 //焊盘类型弧修改
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcPosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double CenterX,double CenterY,double Radius,double StartAngle,double AngleRotate);
    int vSDK_Layer_SetLayerObjectPadArcPosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate);

 //焊盘类型三点弧修改
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcThreeDropPosition(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double StartX,double StartY,double ArcPointX,double ArcPointY,double EndX,double EndY);
    int vSDK_Layer_SetLayerObjectPadArcThreeDropPosition(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY);

 //焊盘类型弧宽修改
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadArcWidth(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, double Width);
    int vSDK_Layer_SetLayerObjectPadArcWidth(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, double Width);

 //焊盘类型多边形修改
    // VSDK_EXPORT int vSDK_Layer_SetLayerObjectPadPolygon(Board _Board, int LayerID, int iObjectIndex, int DcodesIndex, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Layer_SetLayerObjectPadPolygon(void* Board, int LayerID, int IObjectIndex, int DcodesIndex, void* Shape);

 //删除,镜像旋转移动
    // VSDK_EXPORT int vSDK_Layer_Create_DeleteOrOffsetData(void* &_VYPCB_LayerObjs);
    int vSDK_Layer_Create_DeleteOrOffsetData(void* &VYPCBLayerObjs);

    // VSDK_EXPORT int vSDK_Layer_Destroy_DeleteOrOffsetData(void* _VYPCB_LayerObjs);
    int vSDK_Layer_Destroy_DeleteOrOffsetData(void* VYPCBLayerObjs);

    // VSDK_EXPORT int vSDK_Layer_SetDeleteOrOffsetData(void* _VYPCB_LayerObjs, const int _iLayerID, int* _objids, const int _obj_num);
    int vSDK_Layer_SetDeleteOrOffsetData(void* VYPCBLayerObjs, const int ILayerID, int* Objids, const int Objnum);

    // VSDK_EXPORT int vSDK_Layer_GetDeleteOrOffsetData_Count(void* _VYPCB_LayerObjs, int &_LayerObjs_num);
    int vSDK_Layer_GetDeleteOrOffsetData_Count(void* VYPCBLayerObjs, int &LayerObjsnum);

 //_iModeType:1(删除),2(镜像旋转移动)
 //_SelectLayersobjs,来自于vSDK_Layer_Create_DeleteOrOffsetData,vSDK_Layer_SetDeleteOrOffsetData
 //double ox, double oy:镜像旋转移动相对坐标
 //mirrorX:1(相对X轴镜像，上下镜像)mirrorY:1(相对Y轴镜像，左右镜像)
 //rotateAngle:旋转角度
 //double offsetX, double offsetY:移动坐标
    // VSDK_EXPORT int vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(Board* _Board, const int _iModeType, void* _SelectLayersobjs, int _iSelectLayersobjsNum, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
    int vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(void* Board, const int IModeType, void* SelectLayersobjs, int ISelectLayersobjsNum, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);

 //整层偏移
    // VSDK_EXPORT int vSDK_Layer_OffsetLayer(Board* _Board, const int _LayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
    int vSDK_Layer_OffsetLayer(void* Board, const int LayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);

 //--------------------------------------------------------------
 //创建多边形选择范围，用层上指定的object作为选择范围的存储仓库
    // VSDK_EXPORT int vSDK_Layer_CreatePolygonSelObjs(void* &_PolygonSelObjs);
    int vSDK_Layer_CreatePolygonSelObjs(void* &PolygonSelObjs);

    // VSDK_EXPORT int vSDK_Layer_DestroyPolygonSelObjs(void* _PolygonSelObjs);
    int vSDK_Layer_DestroyPolygonSelObjs(void* PolygonSelObjs);

 //向选择范围存储仓库中加入指定的object
    // VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_ObjData(void* _PolygonSelObjs, int _iLayerID, int _iObjID);
    int vSDK_Layer_SetPolygonSelObjs_ObjData(void* PolygonSelObjs, int ILayerID, int IObjID);

 //向选择范围存储仓库中加入圆
    // VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_RoundData(void* _PolygonSelObjs, double _dX, double _dY, double _dDia);
    int vSDK_Layer_SetPolygonSelObjs_RoundData(void* PolygonSelObjs, double DX, double DY, double DDia);

 //向选择范围存储仓库中加入多边形
    // VSDK_EXPORT int vSDK_Layer_SetPolygonSelObjs_PolygonData(void* _PolygonSelObjs, void* _Points, int _iCount);
    int vSDK_Layer_SetPolygonSelObjs_PolygonData(void* PolygonSelObjs, void* Points, int ICount);

 //选择范围存储仓库中数据数量
    // VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsCount(void* _PolygonSelObjs, int &_Count);
    int vSDK_Layer_GetPolygonSelObjsCount(void* PolygonSelObjs, int &Count);

 //根据序号获取对应的数据类型，1：Object；2：Round；3：Polygon
    // VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iType);
    int vSDK_Layer_GetPolygonSelObjsTypeByIndex(void* PolygonSelObjs, const int IIndex, int &iType);

    // VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* _PolygonSelObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
    int vSDK_Layer_GetPolygonSelObjs_ObjDataByIndex(void* PolygonSelObjs, const int IIndex, int &iLayerID, int &iObjID);

    // VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* _PolygonSelObjs, const int _iIndex, double &_dX, double &_dY, double &_dDia);
    int vSDK_Layer_GetPolygonSelObjs_RoundDataByIndex(void* PolygonSelObjs, const int IIndex, double &dX, double &dY, double &dDia);

    // VSDK_EXPORT int vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* _PolygonSelObjs, const int _iIndex, void* &_Points, int &_iCount);
    int vSDK_Layer_GetPolygonSelObjs_PolygonDataByIndex(void* PolygonSelObjs, const int IIndex, void* &Points, int &iCount);

 //创建选中层上的Object数据的存储仓库
    // VSDK_EXPORT int vSDK_Layer_CreateSelectObjs(void* &_SelectObjs);
    int vSDK_Layer_CreateSelectObjs(void* &SelectObjs);

    // VSDK_EXPORT int vSDK_Layer_DestroySelectObjs(void* _SelectObjs);
    int vSDK_Layer_DestroySelectObjs(void* SelectObjs);

    // VSDK_EXPORT int vSDK_Layer_SetSelectObjs(void* _SelectObjs, int _iLayerID, int _iObjID);
    int vSDK_Layer_SetSelectObjs(void* SelectObjs, int ILayerID, int IObjID);

    // VSDK_EXPORT int vSDK_Layer_GetSelectObjsCount(void* _SelectObjs, int &_Count);
    int vSDK_Layer_GetSelectObjsCount(void* SelectObjs, int &Count);

    // VSDK_EXPORT int vSDK_Layer_GetSelectObjByIndex(void* _SelectObjs, const int _iIndex, int &_iLayerID, int &_iObjID);
    int vSDK_Layer_GetSelectObjByIndex(void* SelectObjs, const int IIndex, int &iLayerID, int &iObjID);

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
    int vSDK_Layer_PointOrRect_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, int Type, double X, double Y, double RectMaxX, double RectMaxY, void* SelectObjs, int &SelectObjsCount, double &selRecCx, double &selRecCy, double &selRecW, double &selRecH);

 //基本运用，选中Profile层内的object
 //int selectType, //3: All; 其他：Pad
    // VSDK_EXPORT int vSDK_Layer_LayerRange_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, const int _LayerID, void* _SelectObjs, int &_SelectObjsCount);
    int vSDK_Layer_LayerRange_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, const int LayerID, void* SelectObjs, int &SelectObjsCount);

 //根据范围在指定的层上筛选
    // VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_SelectInLayers(Board _Board, void* _SelLayerIDs, int _SelLayerIDCount, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
    int vSDK_Layer_PolygonSelObjs_SelectInLayers(void* Board, void* SelLayerIDs, int SelLayerIDCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount);

 //在已知的object数据集合中再根据范围筛选
    // VSDK_EXPORT int vSDK_Layer_PolygonSelObjs_InSelectObjs(Board _Board, void* _Sel_Objs, int _Sel_Count, int selectType, void* _PolygonSelObjs, const int _PolygonSelObjsCount, void* _SelectObjs, int &_SelectObjsCount);
    int vSDK_Layer_PolygonSelObjs_InSelectObjs(void* Board, void* SelObjs, int SelCount, int SelectType, void* PolygonSelObjs, const int PolygonSelObjsCount, void* SelectObjs, int &SelectObjsCount);

 //只适用与非手动操作，自动避让，裁剪后object替换时
    // VSDK_EXPORT int vSDK_Layer_InitLayerDoUndo(Board _Board);
    int vSDK_Layer_InitLayerDoUndo(void* Board);

    // VSDK_EXPORT int vSDK_Layer_ExecuteLayer_do(Board _Board, const int _iLayerID);
    int vSDK_Layer_ExecuteLayer_do(void* Board, const int ILayerID);

    // VSDK_EXPORT int vSDK_Layer_ExecuteLayer_undo(Board _Board, const int _iLayerID);
    int vSDK_Layer_ExecuteLayer_undo(void* Board, const int ILayerID);

    // VSDK_EXPORT int vSDK_Layer_CanExecuteundoCount(Board _Board, int &_iCount);
    int vSDK_Layer_CanExecuteundoCount(void* Board, int &iCount);

 //刷新层上object的面积
    // VSDK_EXPORT int vSDK_Layer_RefreshLayerObjsArea(Board _Board, const int _iLayerID);
    int vSDK_Layer_RefreshLayerObjsArea(void* Board, const int ILayerID);

 //创建object变化替换数据存储仓库
    // VSDK_EXPORT int vSDK_Layer_CreatePCBChangeObjectShapeDatas(void* &_PCBChangeObjectShapeDatas);
    int vSDK_Layer_CreatePCBChangeObjectShapeDatas(void* &PCBChangeObjectShapeDatas);

    // VSDK_EXPORT int vSDK_Layer_DestroyPCBChangeObjectShapeDatas(void* _PCBChangeObjectShapeDatas);
    int vSDK_Layer_DestroyPCBChangeObjectShapeDatas(void* PCBChangeObjectShapeDatas);

    // VSDK_EXPORT int vSDK_Layer_SetPCBChangeObjectShapeDatas(void* _PCBChangeObjectShapeDatas, const int _iObjID, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Layer_SetPCBChangeObjectShapeDatas(void* PCBChangeObjectShapeDatas, const int IObjID, void* Shape);

    // VSDK_EXPORT int vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* _PCBChangeObjectShapeDatas, int &_Count);
    int vSDK_Layer_GetPCBChangeObjectShapeDatasCount(void* PCBChangeObjectShapeDatas, int &Count);

 //自动避让，裁剪后object的替换
    // VSDK_EXPORT int vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(Board _Board, const int _LayerID, void* _PCBChangeObjectShapeDatas, const int _iChangeObjectShapeDatasNum);
    int vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(void* Board, const int LayerID, void* PCBChangeObjectShapeDatas, const int IChangeObjectShapeDatasNum);

 //复制整层上所有的objects到指定层
    // VSDK_EXPORT int vSDK_Layer_CopyLayerAllobjs(Board _FromBoard, int _FromLayerid, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
    int vSDK_Layer_CopyLayerAllobjs(void* FromBoard, int FromLayerid, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);

 //复制层上选中的objects到指定层
    // VSDK_EXPORT int vSDK_Layer_CopyLayerSelectobjs(Board _FromBoard, int _FromLayerid, int* Selectobjs, int iSelectobjsNum, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
    int vSDK_Layer_CopyLayerSelectobjs(void* FromBoard, int FromLayerid, int* Selectobjs, int ISelectobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);

 //复制多层上选中的objects到指定层
 //_iModeType:1//原封复制,A,B,C多层选中的Fetures复制到D一个层
 //_SelectLayersobjs,来自于vSDK_Layer_Create_DeleteOrOffsetData,vSDK_Layer_SetDeleteOrOffsetData
    // VSDK_EXPORT int vSDK_Layer_CopyMultipleLayerSelectobjs(const int _iModeType, Board _FromBoard, void* _SelectLayersobjs, int _iSelectLayersobjsNum, Board _ToBoard, int _ToLayerID, double ox, double oy, int mirrorX, int mirrorY, double rotateAngle, double offsetX, double offsetY);
    int vSDK_Layer_CopyMultipleLayerSelectobjs(const int IModeType, void* FromBoard, void* SelectLayersobjs, int ISelectLayersobjsNum, void* ToBoard, int ToLayerID, double Ox, double Oy, int MirrorX, int MirrorY, double RotateAngle, double OffsetX, double OffsetY);

//----original file----vsdk_layershape.h
//Package的LayerShape相关相关
//获取图形信息时，LayerShape可以来自于以下4个函数：
//1、vSDK_Package_GetPackageLayerShapeByIndex
//2、vSDK_Package_PinLayerShape_GetLayerShape
//3、vSDK_PinLayerShape_GetLayerShape
//4、vSDK_PinLayerShape_GetPinLayerShapeData
    // VSDK_EXPORT int vSDK_LayerShape_SetLayerName(LayerShape _LayerShape, const char* LayerName);
    int vSDK_LayerShape_SetLayerName(void* LayerShape, const char* LayerName);

    // VSDK_EXPORT int vSDK_LayerShape_GetLayerName(LayerShape _LayerShape, char* &LayerName);
    int vSDK_LayerShape_GetLayerName(void* LayerShape, char* &LayerName);

    // VSDK_EXPORT int vSDK_LayerShape_AddShape(VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, LayerShape &_LayerShape);
    int vSDK_LayerShape_AddShape(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &LayerShape);

 //--------
    // VSDK_EXPORT int vSDK_LayerShape_GetShapeExposure(LayerShape _LayerShape, bool &PositiveNegative);
    int vSDK_LayerShape_GetShapeExposure(void* LayerShape, bool &PositiveNegative);

    // VSDK_EXPORT int vSDK_LayerShape_GetShapeCount(LayerShape _LayerShape, int &_ShapeCount);
    int vSDK_LayerShape_GetShapeCount(void* LayerShape, int &ShapeCount);

    // VSDK_EXPORT int vSDK_LayerShape_GetShapeByIndex(LayerShape _LayerShape, int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_LayerShape_GetShapeByIndex(void* LayerShape, int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape);

//----original file----vsdk_licensecheck.h
 //检查单个License号使用
    // VSDK_EXPORT int vSDK_License_CheckIdentity(int _iLicenseCode, char* &_cRet_Str);
    int vSDK_License_CheckIdentity(int ILicenseCode, char* &cRetStr);

 //软件启动时，调用
    // VSDK_EXPORT int vSDK_License_CheckSoftStart(const char* exePath, int _iLicenseCode, char* &_cRet_Str);
    int vSDK_License_CheckSoftStart(const char* ExePath, int ILicenseCode, char* &cRetStr);

 //软件主程序每隔3分钟握手时，调用
    // VSDK_EXPORT int vSDK_License_CheckDogAndLicense(int _iLicenseCode, char* &_cRet_Str);
    int vSDK_License_CheckDogAndLicense(int ILicenseCode, char* &cRetStr);

 //软件退出时，调用
    // VSDK_EXPORT int vSDK_License_ExitSystem(int _iLicenseCode, char* &_cRet_Str);
    int vSDK_License_ExitSystem(int ILicenseCode, char* &cRetStr);

//----original file----vsdk_mark.h
//Mark相关
 //设置Mark的MarkName
    // VSDK_EXPORT int vSDK_Mark_SetMarkName(Mark _Mark, const char* _MarkName);
    int vSDK_Mark_SetMarkName(void* Mark, const char* MarkName);

 //获取Mark的MarkName
    // VSDK_EXPORT int vSDK_Mark_GetMarkName(Mark _Mark, char* &_MarkName);
    int vSDK_Mark_GetMarkName(void* Mark, char* &MarkName);

 //必须设置，而且必须唯一
    // VSDK_EXPORT int vSDK_Mark_SetMarkID(Mark _Mark, const int _MarkID);
    int vSDK_Mark_SetMarkID(void* Mark, const int MarkID);

    // VSDK_EXPORT int vSDK_Mark_GetMarkID(Mark _Mark, int &_MarkID);
    int vSDK_Mark_GetMarkID(void* Mark, int &MarkID);

    // VSDK_EXPORT int vSDK_Mark_SetLayerName(Mark _Mark, const char* LayerName);
    int vSDK_Mark_SetLayerName(void* Mark, const char* LayerName);

    // VSDK_EXPORT int vSDK_Mark_GetLayerName(Mark _Mark, char* &LayerName);
    int vSDK_Mark_GetLayerName(void* Mark, char* &LayerName);

    // VSDK_EXPORT int vSDK_Mark_SetMarkPos(Mark _Mark, const double _MarkPosX, const double _MarkPosY);
    int vSDK_Mark_SetMarkPos(void* Mark, const double MarkPosX, const double MarkPosY);

    // VSDK_EXPORT int vSDK_Mark_GetMarkPos(Mark _Mark, double &_MarkPosX, double &_MarkPosY);
    int vSDK_Mark_GetMarkPos(void* Mark, double &MarkPosX, double &MarkPosY);

    // VSDK_EXPORT int vSDK_Mark_SetMarkAngle(Mark _Mark, const double _MarkAngle);
    int vSDK_Mark_SetMarkAngle(void* Mark, const double MarkAngle);

    // VSDK_EXPORT int vSDK_Mark_GetMarkAngle(Mark _Mark, double &_MarkAngle);
    int vSDK_Mark_GetMarkAngle(void* Mark, double &MarkAngle);

    // VSDK_EXPORT int vSDK_Mark_SetMarkSize(Mark _Mark, const double _MarkSize);
    int vSDK_Mark_SetMarkSize(void* Mark, const double MarkSize);

    // VSDK_EXPORT int vSDK_Mark_GetMarkSize(Mark _Mark, double &_MarkSize);
    int vSDK_Mark_GetMarkSize(void* Mark, double &MarkSize);

    // VSDK_EXPORT int vSDK_Mark_AddProperty(Mark _Mark, const char* ckey, const char* cvalue);
    int vSDK_Mark_AddProperty(void* Mark, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Mark_FindPropertyVal(Mark _Mark, const char* ckey, char* &cvalue);
    int vSDK_Mark_FindPropertyVal(void* Mark, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Mark_GetPropertyCount(Mark _Mark, int &_PropertyCount);
    int vSDK_Mark_GetPropertyCount(void* Mark, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Mark_GetPropertyByIndex(Mark _Mark, int Index, char* &ckey, char* &cvalue);
    int vSDK_Mark_GetPropertyByIndex(void* Mark, int Index, char* &ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Mark_GetShapeType(Mark _Mark, int &_ShapeType);
    int vSDK_Mark_GetShapeType(void* Mark, int &ShapeType);

    // VSDK_EXPORT int vSDK_Mark_GetShapeSize(Mark _Mark, double &_Size);
    int vSDK_Mark_GetShapeSize(void* Mark, double &Size);

    // VSDK_EXPORT int vSDK_Mark_AddShape(Mark _Mark, VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset);
    int vSDK_Mark_AddShape(void* Mark, void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset);

    // VSDK_EXPORT int vSDK_Mark_GetMarkData(Mark _Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize);
    int vSDK_Mark_GetMarkData(void* Mark, int &MarkID, char* &MarkName, char* &LayerName, double &MarkPosX, double &MarkPosY, double &MarkAngle, double &MarkSize);

//----original file----vsdk_math_calculate_unit.h
//存储计算距离结果的结构
 //加入的数据请先转为统一单位为mm
 //创建数据运算数据存储仓库，注意：void* &_ShapeConter，使用完需用vSDK_Delete_ShapeConter释放
    // VSDK_EXPORT int vSDK_CreateShapeConter(void* &_ShapeConter);
    int vSDK_CreateShapeConter(void* &ShapeConter);

 //清空数据运算数据存储仓库
    // VSDK_EXPORT int vSDK_Clear_ShapeConter(void* _ShapeConter);
    int vSDK_Clear_ShapeConter(void* ShapeConter);

 //删除数据运算数据存储仓库
    // VSDK_EXPORT int vSDK_Delete_ShapeConter(void* _ShapeConter);
    int vSDK_Delete_ShapeConter(void* ShapeConter);

 //向数据存储仓库中加入圆形图形，_iID：为编号，计算后返回对应的编号
    // VSDK_EXPORT int vSDK_ShapeConter_AddRound(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Diameter);
    int vSDK_ShapeConter_AddRound(void* ShapeConter, const int IID, double Dcx, double Dcy, double Diameter);

 //向数据存储仓库中加入矩形图形
    // VSDK_EXPORT int vSDK_ShapeConter_AddRectangle(void* _ShapeConter, const int _iID, double _dcx, double _dcy, double _Length, double _Width);
    int vSDK_ShapeConter_AddRectangle(void* ShapeConter, const int IID, double Dcx, double Dcy, double Length, double Width);

 //向数据存储仓库中加入两点线段
    // VSDK_EXPORT int vSDK_ShapeConter_AddLine(void* _ShapeConter, const int _iID, double StartX, double StartY, double EndX, double EndY, double LineWidth);
    int vSDK_ShapeConter_AddLine(void* ShapeConter, const int IID, double StartX, double StartY, double EndX, double EndY, double LineWidth);

 //向数据存储仓库中加入多边形, void* _Points来自于int vSDK_Shape_CreatePoints(void* &_Points)
    // VSDK_EXPORT int vSDK_ShapeConter_AddPolygon(void* _ShapeConter, const int _iID, void* _Points, int _iCount);
    int vSDK_ShapeConter_AddPolygon(void* ShapeConter, const int IID, void* Points, int ICount);

 //向数据存储仓库中加入图形
    // VSDK_EXPORT int vSDK_ShapeConter_AddShape(void* _ShapeConter, const int _iID, Shape* _Shape);
    int vSDK_ShapeConter_AddShape(void* ShapeConter, const int IID, void* Shape);

 //从对应层中取对应的obj图形数据，放置到数据存储仓库中；
 //_iMode != 0，内部会先裁剪去除挖孔，后面取到的图形都为正片;
 //_iCurData: 为编号
 //int _sub_index: 默认传0;
    // VSDK_EXPORT int vSDK_Layer_GetLayerObjectToShapeConter(Board _Board, const int _iMode, const int _iCurData, const int _ilayerID, const int _iobjid, const int _sub_index, void* _ShapeConter);
    int vSDK_Layer_GetLayerObjectToShapeConter(void* Board, const int IMode, const int ICurData, const int IlayerID, const int Iobjid, const int Subindex, void* ShapeConter);

 //----------------------
 //获取数据存储仓库中图形数量
    // VSDK_EXPORT int vSDK_ShapeConter_GetShapeCount(void* _ShapeConter, int &_ShapeCount);
    int vSDK_ShapeConter_GetShapeCount(void* ShapeConter, int &ShapeCount);

 //注意：Shape* &_Shape使用完需释放
    // VSDK_EXPORT int vSDK_ShapeConter_GetShapeByIndex(void* _ShapeConter, const int _iIndex, Shape* &_Shape);
    int vSDK_ShapeConter_GetShapeByIndex(void* ShapeConter, const int IIndex, void* &Shape);

 //----------------------
 //创建记录计算结果数组
    // VSDK_EXPORT int vSDK_Create_CALC_OBJTOOBJ_DIS_List(void* &_OBJTOOBJ_DIS_List);
    int vSDK_Create_CALC_OBJTOOBJ_DIS_List(void* &OBJTOOBJDISList);

 //删除记录计算结果数组
    // VSDK_EXPORT int vSDK_Delete_CALC_OBJTOOBJ_DIS_List(void* _OBJTOOBJ_DIS_List);
    int vSDK_Delete_CALC_OBJTOOBJ_DIS_List(void* OBJTOOBJDISList);

 //根据下标获取数组中各个值
    // VSDK_EXPORT int vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* _OBJTOOBJ_DIS_List, const int _iIndex, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
    int vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(void* OBJTOOBJDISList, const int IIndex, int &aobj, double &axmindis, double &aymindis, int &bobj, double &bxmindis, double &bymindis, double &dis);

 //计算距离，返回满足的（_dMin <= value < _dMax）
 //CALC_OBJTOOBJ_DIS：返回的结构aobj，bobj为加入图形的编号，不是同一个图形请编不同的号
    // VSDK_EXPORT int vSDK_ShapeConter_GetDistance(void* _Shape1Conter, void* _Shape2Conter, double _dMin, double _dMax, void* _OBJTOOBJ_DIS_List, int &_Num);
    int vSDK_ShapeConter_GetDistance(void* Shape1Conter, void* Shape2Conter, double DMin, double DMax, void* OBJTOOBJDISList, int &Num);
    //3组图形矢量数据计算距离，如两组中共用的图形，可提出放_Shape3Conter中，提升运算效率
    int vSDK_ShapeConter3_GetDistance(void *_Shape1Conter, void *_Shape2Conter, void *_Shape3Conter,
                        double _dMin, double _dMax,
                        void *_OBJTOOBJ_DIS_List, int &_Num);

 //计算碰撞
    // VSDK_EXPORT int vSDK_ShapeConter_GetTouch(void* _Shape1Conter, void* _Shape2Conter, void* _OBJTOOBJ_DIS_List, int &_Num);
    int vSDK_ShapeConter_GetTouch(void* Shape1Conter, void* Shape2Conter, void* OBJTOOBJDISList, int &Num);
    //3组图形矢量数据计算碰撞，如两组中共用的图形，可提出放_Shape3Conter中，提升运算效率
    int vSDK_ShapeConter3_GetTouch(void *Shape1Conter, void *Shape2Conter, void *Shape3Conter,
                        void *OBJTOOBJ_DIS_List, int &Num);
    //_CALC_INT_List来源于vSDK_Create_CALC_INT_List，Shape编号以0开始编，数组值就是编号
    int vSDK_ShapeConter_TouchIndexs(void *_ShapeConter, const int iShapeMaxNo,
                        void *_CALC_INT_List);

 //两组图形求交集,c=a^b，
    // VSDK_EXPORT int vSDK_ShapeConter_GetIntersection(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
    int vSDK_ShapeConter_GetIntersection(void* Shape1Conter, void* Shape2Conter, void* ResultConter);

 //两组图形求异或
    // VSDK_EXPORT int vSDK_ShapeConter_GetXOR(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
    int vSDK_ShapeConter_GetXOR(void* Shape1Conter, void* Shape2Conter, void* ResultConter);

 //两组图形数据求裁切,c=a-b
    // VSDK_EXPORT int vSDK_ShapeConter_GetCUT(void* _Shape1Conter, void* _Shape2Conter, void* _ResultConter);
    int vSDK_ShapeConter_GetCUT(void* Shape1Conter, void* Shape2Conter, void* ResultConter);

 //图形放大、缩小;_zoomR正值：放大，负值：缩小
    // VSDK_EXPORT int vSDK_ShapeConter_Zoom(void* _ShapeConter, double _zoomR);
    int vSDK_ShapeConter_Zoom(void* ShapeConter, double ZoomR);

 //图形放大、缩小;_zoomR正值：放大，负值：缩小;_iJoinType(多边形倒角，1:圆角，2：直角，其他原始);_MiterLimit:倒角值
    // VSDK_EXPORT int vSDK_ShapeConter_Zoom2(void* _ShapeConter, double _zoomR, const int _iJoinType, double _MiterLimit);
    int vSDK_ShapeConter_Zoom2(void* ShapeConter, double ZoomR, const int IJoinType, double MiterLimit);

 //图形求轮廓，注意：_Shape1Conter（如有负片图形，请在加入时编号编-1）
    // VSDK_EXPORT int vSDK_ShapeConter_GetConour(void* _ShapeConter, void* _ResultConter);
    int vSDK_ShapeConter_GetConour(void* ShapeConter, void* ResultConter);

 //输出Gerber文件，const char* _GerberFileName：输出全路径
    // VSDK_EXPORT int vSDK_ShapeConter_ExportGerber(void* _ShapeConter, const char* _GerberFileName);
    int vSDK_ShapeConter_ExportGerber(void* ShapeConter, const char* GerberFileName);

 //--------------------
 //创建运算前层属性设置数组
    // VSDK_EXPORT int vSDK_Create_CALC_LAYERPROPERTY_List(void* &_CALC_LAYERPROPERTY_List);
    int vSDK_Create_CALC_LAYERPROPERTY_List(void* &CALCLAYERPROPERTYList);

 //删除运算前层属性设置数组
    // VSDK_EXPORT int vSDK_Delete_CALC_LAYERPROPERTY_List(void* _CALC_LAYERPROPERTY_List);
    int vSDK_Delete_CALC_LAYERPROPERTY_List(void* CALCLAYERPROPERTYList);

 //清空运算前层属性设置数组
    // VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData(void* _CALC_LAYERPROPERTY_List);
    int vSDK_CALC_LAYERPROPERTY_ListPROPERTY_ClearData(void* CALCLAYERPROPERTYList);

 //运算前层属性设置数组中添加层ID及对应的属性
    // VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_SetData(void* _CALC_LAYERPROPERTY_List, const int _iLayerID, const double _dLayerThickness, const int _positive_or_negativet);
    int vSDK_CALC_LAYERPROPERTY_List_SetData(void* CALCLAYERPROPERTYList, const int ILayerID, const double DLayerThickness, const int Positiveornegativet);

    // VSDK_EXPORT int vSDK_CALC_LAYERPROPERTY_List_GetCount(void* _CALC_LAYERPROPERTY_List, int &_iCount);
    int vSDK_CALC_LAYERPROPERTY_List_GetCount(void* CALCLAYERPROPERTYList, int &iCount);

 //给底层设置运算前层属性
    // VSDK_EXPORT int vSDK_Board_PcbLayer_SetLayersPropertys(Board _Board, void* _CALC_LAYERPROPERTY_List, const int _LayerPropertyCount);
    int vSDK_Board_PcbLayer_SetLayersPropertys(void* Board, void* CALCLAYERPROPERTYList, const int LayerPropertyCount);

 //判断Profile是否封闭
    // VSDK_EXPORT int vSDK_Board_PcbLayer_CheckProfile(Pcb _Pcb, Board _Board, const int _ProfileLayerID, int &_IsClose);
    int vSDK_Board_PcbLayer_CheckProfile(void* Pcb, void* Board, const int ProfileLayerID, int &IsClose);

 //轮廓化板框
 //void* _ResultConter: vSDK_CreateShapeConter
 //再根据获取的Shape的正片表示外轮廓，负表示内轮廓,顺序的，后面的负片只作用于前面最近的正片。
    // VSDK_EXPORT int vSDK_Contouring_ProfileLayer(Board _Board, const int _ProfileLayerID, const double _dMinWidth, void* _ResultConter);
    int vSDK_Contouring_ProfileLayer(void* Board, const int ProfileLayerID, const double DMinWidth, void* ResultConter);
    //创建整数数组
    int vSDK_Create_CALC_INT_List(void* &_CALC_INT_List);
    //删除整数数组
    int vSDK_Delete_CALC_INT_List(void *_CALC_INT_List);
    //清空整数数组
    int vSDK_CALC_INT_List_ClearData(void *_CALC_INT_List);
    int vSDK_CALC_INT_List_SetData(void *_CALC_INT_List, const int _iValue);
    int vSDK_CALC_INT_List_GetCount(void *_CALC_INT_List, int &_iCount);
    int vSDK_CALC_INT_List_GetDataByIndex(void *_CALC_INT_List, const int _iIndex, int &_iValue);
    //int *_OnProfiles来源于vSDK_Create_CALC_INT_List，用完需释放vSDK_Delete_CALC_INT_List
    //int vSDK_Check_LayerLineArcOnProfile(Board _Board, const int _ProfileLayerID, const int _CheckLayerID,
    //                                                 int *_OnProfiles, int &_iCount);
    int vSDK_Check_LayerLineArcOnProfile(void *_Board, const int _ProfileLayerID, const int _CheckLayerID,
                            int *_OnProfiles, int &_iCount);
    //层轮廓化
    int vSDK_Board_PcbLayer_GetLayerConter(void *_Board, const int _LayerID, void *_ResultConter);
 //--------------------
 //创建筛选objs所用层数组
    // VSDK_EXPORT int vSDK_Create_CALC_LAYER_List(void* &_CALC_LAYER_List);
    int vSDK_Create_CALC_LAYER_List(void* &CALCLAYERList);

 //删除筛选objs所用层数组
    // VSDK_EXPORT int vSDK_Delete_CALC_LAYER_List(void* _CALC_LAYER_List);
    int vSDK_Delete_CALC_LAYER_List(void* CALCLAYERList);

 //清空筛选objs所用层数组
    // VSDK_EXPORT int vSDK_CALC_LAYER_List_ClearData(void* _CALC_LAYER_List);
    int vSDK_CALC_LAYER_List_ClearData(void* CALCLAYERList);

 //筛选objs所用层数组中添加层ID
    // VSDK_EXPORT int vSDK_CALC_LAYER_List_SetData(void* _CALC_LAYER_List, const int _iLayerID);
    int vSDK_CALC_LAYER_List_SetData(void* CALCLAYERList, const int ILayerID);

    // VSDK_EXPORT int vSDK_CALC_LAYER_List_GetCount(void* _CALC_LAYER_List, int &_iCount);
    int vSDK_CALC_LAYER_List_GetCount(void* CALCLAYERList, int &iCount);

 //创建筛选objs所用PADTYPE数组
    // VSDK_EXPORT int vSDK_Create_CALC_PADTYPE_List(void* &_CALC_PADTYPE_List);
    int vSDK_Create_CALC_PADTYPE_List(void* &CALCPADTYPEList);

 //删除筛选objs所用PADTYPE数组
    // VSDK_EXPORT int vSDK_Delete_CALC_PADTYPE_List(void* _CALC_PADTYPE_List);
    int vSDK_Delete_CALC_PADTYPE_List(void* CALCPADTYPEList);

 //清空筛选objs所用PADTYPE数组
    // VSDK_EXPORT int vSDK_CALC_PADTYPE_List_ClearData(void* _CALC_PADTYPE_List);
    int vSDK_CALC_PADTYPE_List_ClearData(void* CALCPADTYPEList);

 //筛选objs所用PADTYPE数组中添加数据
    // VSDK_EXPORT int vSDK_CALC_PADTYPE_List_SetData(void* _CALC_PADTYPE_List, const int _iType, const int _iValue);
    int vSDK_CALC_PADTYPE_List_SetData(void* CALCPADTYPEList, const int IType, const int IValue);

    // VSDK_EXPORT int vSDK_CALC_PADTYPE_List_GetCount(void* _CALC_PADTYPE_List, int &_iCount);
    int vSDK_CALC_PADTYPE_List_GetCount(void* CALCPADTYPEList, int &iCount);

 //创建筛选objs所用扩展参数数组
    // VSDK_EXPORT int vSDK_Create_CALC_PARAMVALUE_List(void* &_CALC_PARAMVALUE_List);
    int vSDK_Create_CALC_PARAMVALUE_List(void* &CALCPARAMVALUEList);

 //删除筛选objs所用扩展参数数组
    // VSDK_EXPORT int vSDK_Delete_CALC_PARAMVALUE_List(void* _CALC_PARAMVALUE_List);
    int vSDK_Delete_CALC_PARAMVALUE_List(void* CALCPARAMVALUEList);

 //清空筛选objs所用扩展参数数组
    // VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_ClearData(void* _CALC_PARAMVALUE_List);
    int vSDK_CALC_PARAMVALUE_List_ClearData(void* CALCPARAMVALUEList);

 //筛选objs所用扩展参数数组中添加数据
    // VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_SetData(void* _CALC_PARAMVALUE_List, const char* _cKey, const char* _cValue);
    int vSDK_CALC_PARAMVALUE_List_SetData(void* CALCPARAMVALUEList, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_CALC_PARAMVALUE_List_GetCount(void* _CALC_PARAMVALUE_List, int &_iCount);
    int vSDK_CALC_PARAMVALUE_List_GetCount(void* CALCPARAMVALUEList, int &iCount);

 //创建筛选所用PART数组
    // VSDK_EXPORT int vSDK_Create_CALC_PART_List(void* &_CALC_PART_List);
    int vSDK_Create_CALC_PART_List(void* &CALCPARTList);

 //删除计算所用PART数组
    // VSDK_EXPORT int vSDK_Delete_CALC_PART_List(void* _CALC_PART_List);
    int vSDK_Delete_CALC_PART_List(void* CALCPARTList);

 //清空计算所用PART数组
    // VSDK_EXPORT int vSDK_CALC_PART_List_ClearData(void* _CALC_PART_List);
    int vSDK_CALC_PART_List_ClearData(void* CALCPARTList);

 //计算所用PART数组设置大小
    // VSDK_EXPORT int vSDK_CALC_PART_List_SetMaxPartID(void* _CALC_PART_List, const int _iMaxPartID);
    int vSDK_CALC_PART_List_SetMaxPartID(void* CALCPARTList, const int IMaxPartID);

 //计算所用PART数组中添加数据
 //1、先申请vSDK_Create_CALC_PART_List；2、设置vSDK_CALC_PART_List_SetMaxPartID
    // VSDK_EXPORT int vSDK_CALC_PART_List_SetData(void* _CALC_PART_List, const int _iPartID, const int _iPartSide, const char* _cPartName, const double _dPartX, const double _dPartY, const double _dPartAngle);
    int vSDK_CALC_PART_List_SetData(void* CALCPARTList, const int IPartID, const int IPartSide, const char* CPartName, const double DPartX, const double DPartY, const double DPartAngle);

    // VSDK_EXPORT int vSDK_CALC_PART_List_GetCount(void* _CALC_PART_List, int &_iCount);
    int vSDK_CALC_PART_List_GetCount(void* CALCPARTList, int &iCount);

 //创建记录计算结果数组
    // VSDK_EXPORT int vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void* &_LAYER_OBJTOOBJ_DIS_List);
    int vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(void* &LAYEROBJTOOBJDISList);

 //删除记录计算结果数组
    // VSDK_EXPORT int vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List(void* _LAYER_OBJTOOBJ_DIS_List);
    int vSDK_Delete_CALC_LAYER_OBJTOOBJ_DIS_List(void* LAYEROBJTOOBJDISList);

 //根据下标获取数组中各个值
    // VSDK_EXPORT int vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* _LAYER_OBJTOOBJ_DIS_List, const int _iIndex, int &_alayerid, int &_aobj, double &_ax_mindis, double &_ay_mindis, int &_blayerid, int &_bobj, double &_bx_mindis, double &_by_mindis, double &_dis);
    int vSDK_CALC_LAYER_OBJTOOBJ_DIS_List_GetValueByIndex(void* LAYEROBJTOOBJDISList, const int IIndex, int &alayerid, int &aobj, double &axmindis, double &aymindis, int &blayerid, int &bobj, double &bxmindis, double &bymindis, double &dis);

 //int* checkLayIDlistfrom, int* checkLayIDlistto: vSDK_Create_CALC_LAYER_List;
 //void* padTypefrom, void* padTypeto: vSDK_Create_CALC_PADTYPE_List;
 //void* objext_Typefrom,void* objext_Typeto: vSDK_Create_CALC_PARAMVALUE_List
 //void* partidsfrom,void* partidsto: vSDK_Create_CALC_PART_List
 //计算距离，返回满足的（_dMin <= value < _dMax）
 //void* _LAYER_OBJTOOBJ_DIS_List: vSDK_Create_CALC_LAYER_OBJTOOBJ_DIS_List(返回的结构_alayerid, aobj，_blayerid, bobj)
    // VSDK_EXPORT int vSDK_Board_PcbLayer_ObjtoObj_Distance(Board _Board, int checkType, int* checkLayIDlistfrom, int checkLayIDNumfrom, int checkGroupfrom, void* padTypefrom, int padTypeNumfrom, void* partidsfrom, int partidsNumfrom, void* objext_Typefrom, int objext_TypeNumfrom, int* checkLayIDlistto, int checkLayIDNumto, int checkGroupto, void* padTypeto, int padTypeNumto, void* partidsto, int partidsNumto, void* objext_Typeto, int objext_TypeNumto, double minDis, double maxDis, int calcModal, int* _con1_SelectObjNum, int* _con2_SelectObjNum, void* _LAYER_OBJTOOBJ_DIS_List, int* _resultNum);
    int vSDK_Board_PcbLayer_ObjtoObj_Distance(void* Board, int CheckType, int* CheckLayIDlistfrom, int CheckLayIDNumfrom, int CheckGroupfrom, void* PadTypefrom, int PadTypeNumfrom, void* Partidsfrom, int PartidsNumfrom, void* ObjextTypefrom, int ObjextTypeNumfrom, int* CheckLayIDlistto, int CheckLayIDNumto, int CheckGroupto, void* PadTypeto, int PadTypeNumto, void* Partidsto, int PartidsNumto, void* ObjextTypeto, int ObjextTypeNumto, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum);

    // VSDK_EXPORT int vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(Board _Board, int checkType, const char* _cJsonStr, double minDis, double maxDis, int calcModal, int* _con1_SelectObjNum, int* _con2_SelectObjNum, void* _LAYER_OBJTOOBJ_DIS_List, int* _resultNum);
    int vSDK_Board_PcbLayer_ObjtoObj_Math_ByJson(void* Board, int CheckType, const char* CJsonStr, double MinDis, double MaxDis, int CalcModal, int* Con1SelectObjNum, int* Con2SelectObjNum, void* LAYEROBJTOOBJDISList, int* ResultNum);

//----original file----vsdk_mfgmpnpkg_datas.h
 //关联新BOM或MFGMPN_COMPONENT_PNDATAS_Get_PN_Count为0时，初始化数据结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_InitDatas(Pcb _Pcb);
    int vSDK_MFGMPN_COMPONENT_InitDatas(void* Pcb);

 //获取物料关联实物数据存储结构中物料的数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(Pcb _Pcb, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PN_Count(void* Pcb, int &iCount);

 //根据序号获取对应的物料结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PNDATA);
    int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByIndex(void* Pcb, const int IIndex, void* &PNDATA);

 //根据物料名称获取对应的物料结构
 //const int _InBOM,传0：不在BOM，1：在BOM中
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(Pcb _Pcb, const char* _cPN_NAME, const int _InBOM, void* &_PNDATA);
    int vSDK_MFGMPN_COMPONENT_PNDATAS_Get_PNDATA_ByName(void* Pcb, const char* CPNNAME, const int InBOM, void* &PNDATA);

 //物料关联实物_COMP_INDEX，给物料设置关联的实物序号
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* _BOMCOMP_PN_DATA, const int _COMP_INDEX);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_INDEX(void* BOMCOMPPNDATA, const int COMPINDEX);

 //给物料设置关联的实物名称
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME(void* _BOMCOMP_PN_DATA, const char* _cCOMP_NAME);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_COMP_NAME(void* BOMCOMPPNDATA, const char* CCOMPNAME);

 //给主料设置关联的供应商料号，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME(void* _BOMCOMP_PN_DATA, const char* _cMPN_NAME);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MPNNAME(void* BOMCOMPPNDATA, const char* CMPNNAME);

 //给主料设置关联的供应商名称，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME(void* _BOMCOMP_PN_DATA, const char* _cMFG_NAME);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_MFGNAME(void* BOMCOMPPNDATA, const char* CMFGNAME);

 //给主料设置关联的描述，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC(void* _BOMCOMP_PN_DATA, const char* _cDESC);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_DESC(void* BOMCOMPPNDATA, const char* CDESC);

 //给主料增加替代料，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN(void* _BOMCOMP_PN_DATA, const char* _cAlt_PN_NAME);
    int vSDK_MFGMPN_COMPONENT_PNDATA_AddAltPN(void* BOMCOMPPNDATA, const char* CAltPNNAME);

 //获取物料基本参数值，从初始化等来
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* _BOMCOMP_PN_DATA, int &_iISBOM, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_Infor(void* BOMCOMPPNDATA, int &iISBOM, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME);

 //给物料关联实物数据设置参数（Key-Value）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* _BOMCOMP_PN_DATA, const char* _cKey, const char* _cValue);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Set_PN_Property(void* BOMCOMPPNDATA, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount(void* _BOMCOMP_PN_DATA);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyCount(void* BOMCOMPPNDATA);

    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByIndex(void* BOMCOMPPNDATA, const int IIndex, char* &cKey, char* &cValue);

    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* _BOMCOMP_PN_DATA, const char* _cKey, char* &_cValue);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PN_PropertyByKey(void* BOMCOMPPNDATA, const char* CKey, char* &cValue);

 //物料关联的替代料
 //获取主物料关联的替代料数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_Count(void* BOMCOMPPNDATA, int &iCount);

 //根据序号获取对应的替代料结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, void* &_AltPN);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_AltPN_ByIndex(void* BOMCOMPPNDATA, const int IIndex, void* &AltPN);

 //给替代料设置关联的实物序号
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* _BOMCOMP_AltPN, const int _COMP_INDEX);
    int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_INDEX(void* BOMCOMPAltPN, const int COMPINDEX);

 //给替代料设置关联的实物名称
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME(void* _BOMCOMP_AltPN, const char* _cCOMP_NAME);
    int vSDK_MFGMPN_COMPONENT_AltPN_Set_COMP_NAME(void* BOMCOMPAltPN, const char* CCOMPNAME);

 //给替代料设置关联的供应商料号，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME(void* _BOMCOMP_AltPN, const char* _cMPN_NAME);
    int vSDK_MFGMPN_COMPONENT_AltPN_Set_MPNNAME(void* BOMCOMPAltPN, const char* CMPNNAME);

 //给替代料设置关联的供应商名称，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME(void* _BOMCOMP_AltPN, const char* _cMFG_NAME);
    int vSDK_MFGMPN_COMPONENT_AltPN_Set_MFGNAME(void* BOMCOMPAltPN, const char* CMFGNAME);

 //给替代料设置关联的描述，获取客户库中替代料时使用
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC(void* _BOMCOMP_AltPN, const char* _cDESC);
    int vSDK_MFGMPN_COMPONENT_AltPN_Set_DESC(void* BOMCOMPAltPN, const char* CDESC);

 //获取替代料基本参数值，从初始化等来
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* _BOMCOMP_AltPN, char* &_cPN_NAME, char* &_cMPN_NAME, char* &_cMFG_NAME, char* &_cDESC, int &_COMP_INDEX, char* &_cCOMP_NAME);
    int vSDK_MFGMPN_COMPONENT_AltPN_Get_Infor(void* BOMCOMPAltPN, char* &cPNNAME, char* &cMPNNAME, char* &cMFGNAME, char* &cDESC, int &COMPINDEX, char* &cCOMPNAME);

 //物料关联的元件序号
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_Count(void* BOMCOMPPNDATA, int &iCount);

 //int &_PartIndex为PARTDATA结构中的序号，vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, int &_PartIndex);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_PARTINDEX_ByIndex(void* BOMCOMPPNDATA, const int IIndex, int &PartIndex);

 //物料关联的外形名
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* _BOMCOMP_PN_DATA, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_Count(void* BOMCOMPPNDATA, int &iCount);

    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* _BOMCOMP_PN_DATA, const int _iIndex, char* &_cShapeName);
    int vSDK_MFGMPN_COMPONENT_PNDATA_Get_SHAPENAME_ByIndex(void* BOMCOMPPNDATA, const int IIndex, char* &cShapeName);

 //--------
 //Part相关，偏移补偿都最终设置在元件上
 //获取关联实物结构中，元件的数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PART_Count(Pcb _Pcb, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_Get_PART_Count(void* Pcb, int &iCount);

 //根据序号获取对应的关联实物结构中元件结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_PARTDATA);
    int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_ByIndex(void* Pcb, const int IIndex, void* &PARTDATA);

 //获取元件对应的元件编号和元件名
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* _BOMCOMP_PART, int &PART_ID, char* &_cPART_NAME);
    int vSDK_MFGMPN_COMPONENT_PARTDATA_Get_Infor(void* BOMCOMPPART, int &PARTID, char* &cPARTNAME);

 //给元件设置关联的实物序号
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, const int _COMP_INDEX);
    int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_COMP_INDEX(void* BOMCOMPPART, const int COMPINDEX);

 //获取元件关联的实物序号
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* _BOMCOMP_PART, int &_COMP_INDEX);
    int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_COMP_INDEX(void* BOMCOMPPART, int &COMPINDEX);

 //给元件设置偏移量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* _BOMCOMP_PART, const double _OFFSET_X, const double _OFFSET_Y, const double _OFFSET_R);
    int vSDK_MFGMPN_COMPONENT_Set_PARTDATA_Offset(void* BOMCOMPPART, const double OFFSETX, const double OFFSETY, const double OFFSETR);

 //获取元件的偏移量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* _BOMCOMP_PART, double &_OFFSET_X, double &_OFFSET_Y, double &_OFFSET_R);
    int vSDK_MFGMPN_COMPONENT_Get_PARTDATA_Offset(void* BOMCOMPPART, double &OFFSETX, double &OFFSETY, double &OFFSETR);

 //--------
 //MFG相关
 //根据供应商名称向物料关联实物数据存储结构中添加生成一个供应商结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Add_MFG(Pcb _Pcb, const char* _cMFG_NAME, void* &_BOMCOMP_MFG_DATA);
    int vSDK_MFGMPN_COMPONENT_Add_MFG(void* Pcb, const char* CMFGNAME, void* &BOMCOMPMFGDATA);

 //获取物料关联实物数据存储结构中供应商的数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFG_Count(Pcb _Pcb, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_Get_MFG_Count(void* Pcb, int &iCount);

 //根据序号获取对应的供应商结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_MFGDATA);
    int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByIndex(void* Pcb, const int IIndex, void* &MFGDATA);

 //根据供应商名称获取对应的供应商结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(Pcb _Pcb, const char* _cMFG_NAME, void* &_MFGDATA);
    int vSDK_MFGMPN_COMPONENT_Get_MFGDATA_ByName(void* Pcb, const char* CMFGNAME, void* &MFGDATA);

 //设置供应商的别名（数据库中的主名）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME(void* _BOMCOMP_MFG_DATA, const char* _cALIAS_MFG_NAME);
    int vSDK_MFGMPN_COMPONENT_MFGDATA_Set_ALIAS_MFG_NAME(void* BOMCOMPMFGDATA, const char* CALIASMFGNAME);

 //获取供应商对应的供应商名称和供应商别名
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* _BOMCOMP_MFG_DATA, int &_iMFG_ID, char* &_cMFG_NAME, char* &_cALIAS_MFG_NAME);
    int vSDK_MFGMPN_COMPONENT_MFGDATA_Get_Infor(void* BOMCOMPMFGDATA, int &iMFGID, char* &cMFGNAME, char* &cALIASMFGNAME);

 //--------
 //Component相关
 //根据实物名称向物料关联实物数据存储结构中添加生成一个实物结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Add_COMP(Pcb _Pcb, const char* _cCOMP_NAME, int &_COMP_INDEX, void* &_BOMCOMP_COMP_DATA);
    int vSDK_MFGMPN_COMPONENT_Add_COMP(void* Pcb, const char* CCOMPNAME, int &COMPINDEX, void* &BOMCOMPCOMPDATA);

 //获取物料关联实物数据存储结构中实物的数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMP_Count(Pcb _Pcb, int &_iCount);
    int vSDK_MFGMPN_COMPONENT_Get_COMP_Count(void* Pcb, int &iCount);

 //根据序号获取对应的实物结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(Pcb _Pcb, const int _iIndex, void* &_COMPDATA);
    int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByIndex(void* Pcb, const int IIndex, void* &COMPDATA);

 //根据实物名称获取对应的实物结构
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(Pcb _Pcb, const char* _cCOMP_NAME, void* &_COMPDATA);
    int vSDK_MFGMPN_COMPONENT_Get_COMPDATA_ByName(void* Pcb, const char* CCOMPNAME, void* &COMPDATA);

 //给实物结构设置基本数据
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* _BOMCOMP_COMP_DATA, const char* _cPKG_AliasName, const int _PIN_COUNT, const double _PITCH, const double _PKG_LENGTH, const double _PKG_WIDTH, const double _PKG_HEIGHT);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_BaseData(void* BOMCOMPCOMPDATA, const char* CPKGAliasName, const int PINCOUNT, const double PITCH, const double PKGLENGTH, const double PKGWIDTH, const double PKGHEIGHT);

 //给实物结构设置COMPTYPE
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPTYPE_ID, const char* _cCOMPTYPE_NAME);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPTYPE(void* BOMCOMPCOMPDATA, const int COMPTYPEID, const char* CCOMPTYPENAME);

 //给实物结构设置COMPSUBTYPE
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, const int _COMPSUBTYPE_ID, const char* _cCOMPSUBTYPE_NAME);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_COMPSUBTYPE(void* BOMCOMPCOMPDATA, const int COMPSUBTYPEID, const char* CCOMPSUBTYPENAME);

 //给实物结构设置图形数据（加密字符串）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA(void* _BOMCOMP_COMP_DATA, const char* _cGRAPHICS_OUTLINE, const char* _cGRAPHICS_PINS, const char* _cGRAPHICS_POLARITY);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_GRAPHICSDATA(void* BOMCOMPCOMPDATA, const char* CGRAPHICSOUTLINE, const char* CGRAPHICSPINS, const char* CGRAPHICSPOLARITY);

 //给实物结构设置参数（Key-Value）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property(void* _BOMCOMP_COMP_DATA, const char* _cKey, const char* _cValue);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Set_PKG_Property(void* BOMCOMPCOMPDATA, const char* CKey, const char* CValue);

 //------
 //从实物结构获取基本数据
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* _BOMCOMP_COMP_DATA, char* &_cPKG_AliasName, int &_PIN_COUNT, double &_PITCH, double &_PKG_LENGTH, double &_PKG_WIDTH, double &_PKG_HEIGHT);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_BaseData(void* BOMCOMPCOMPDATA, char* &cPKGAliasName, int &PINCOUNT, double &PITCH, double &PKGLENGTH, double &PKGWIDTH, double &PKGHEIGHT);

 //从实物结构获取COMPTYPE
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPTYPE_ID, char* &_cCOMPTYPE_NAME);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPTYPE(void* BOMCOMPCOMPDATA, int &COMPTYPEID, char* &cCOMPTYPENAME);

 //从实物结构获取COMPSUBTYPE
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* _BOMCOMP_COMP_DATA, int &_COMPSUBTYPE_ID, char* &_cCOMPSUBTYPE_NAME);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_COMPSUBTYPE(void* BOMCOMPCOMPDATA, int &COMPSUBTYPEID, char* &cCOMPSUBTYPENAME);

 //从实物结构获取图形数据（加密字符串）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* _BOMCOMP_COMP_DATA, char* &_cGRAPHICS_OUTLINE, char* &_cGRAPHICS_PINS, char* &_cGRAPHICS_POLARITY);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_GRAPHICSDATA(void* BOMCOMPCOMPDATA, char* &cGRAPHICSOUTLINE, char* &cGRAPHICSPINS, char* &cGRAPHICSPOLARITY);

 //从实物结构获取参数数量
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* _BOMCOMP_COMP_DATA, int &_PropertyCount);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyCount(void* BOMCOMPCOMPDATA, int &PropertyCount);

 //根据序号从实物结构获取对应的参数（Key-Value）
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* _BOMCOMP_COMP_DATA, const int _iIndex, char* &_cKey, char* &_cValue);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByIndex(void* BOMCOMPCOMPDATA, const int IIndex, char* &cKey, char* &cValue);

 //根据参数Key从实物结构获取对应的参数值Value
    // VSDK_EXPORT int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* _BOMCOMP_COMP_DATA, const char* _cKey, char* &_cValue);
    int vSDK_MFGMPN_COMPONENT_COMPDATA_Get_PKG_PropertyByKey(void* BOMCOMPCOMPDATA, const char* CKey, char* &cValue);

 //------
    // VSDK_EXPORT int vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void* &_base_shape);
    int vSDK_BaseShape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, void* &baseshape);

    // VSDK_EXPORT int vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &_base_shape);
    int vSDK_BaseShape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, void* &baseshape);

    // VSDK_EXPORT int vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &_base_shape);
    int vSDK_BaseShape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineWidth, bool PositiveNegative, void* &baseshape);

    // VSDK_EXPORT int vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &_base_shape);
    int vSDK_BaseShape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineWidth, bool PositiveNegative, void* &baseshape);

 //vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
    // VSDK_EXPORT int vSDK_BaseShape_CreateShapeByPolygon(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, void* &_base_shape);
    int vSDK_BaseShape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, void* &baseshape);

 //------
 //实物扩展图形数据
 //清空整个数据扩展图形数据
    // VSDK_EXPORT int vSDK_ComponentsShapes_ClearData(Pcb _Pcb);
    int vSDK_ComponentsShapes_ClearData(void* Pcb);

 //添加个实物图形存储结构
    // VSDK_EXPORT int vSDK_ComponentsShapes_AddCompShape(Pcb _Pcb, void* &_BodyPinsShapes);
    int vSDK_ComponentsShapes_AddCompShape(void* Pcb, void* &BodyPinsShapes);

 //根据序号获取实物图形存储结构
    // VSDK_EXPORT int vSDK_ComponentsShapes_GetCompShape(Pcb _Pcb, const int _iIndex, void* &_BodyPinsShapes);
    int vSDK_ComponentsShapes_GetCompShape(void* Pcb, const int IIndex, void* &BodyPinsShapes);

 //根据_iPartMaxID创建元件对应的扩展实物图形数据
    // VSDK_EXPORT int vSDK_ComponentsShapes_CreatePartCompByPartMaxID(Pcb _Pcb, const int _iPartMaxID);
    int vSDK_ComponentsShapes_CreatePartCompByPartMaxID(void* Pcb, const int IPartMaxID);

 //根据PartID获取对应的实物图形存储结构,需先调用ComponentsShapes_CreatePartCompByPartMaxID
    // VSDK_EXPORT int vSDK_ComponentsShapes_GetPartCompShapeByPartID(Pcb _Pcb, const int _iPartID, void* &_BodyPinsShapes);
    int vSDK_ComponentsShapes_GetPartCompShapeByPartID(void* Pcb, const int IPartID, void* &BodyPinsShapes);

 //当前实物图形存储结构清空数据
    // VSDK_EXPORT int vSDK_ComponentShape_ClearData(void* _BodyPinsShapes);
    int vSDK_ComponentShape_ClearData(void* BodyPinsShapes);

 //给实物图形存储结构中添加Outline（只有一个）
    // VSDK_EXPORT int vSDK_ComponentShape_SetOutline(void* _BodyPinsShapes, void* _base_shape);
    int vSDK_ComponentShape_SetOutline(void* BodyPinsShapes, void* Baseshape);

 //给实物图形存储结构中添加Bodys（可能有多个，3维的，不同高度区间不同图形）
    // VSDK_EXPORT int vSDK_ComponentShape_SetBodys(void* _BodyPinsShapes, void* _base_shape);
    int vSDK_ComponentShape_SetBodys(void* BodyPinsShapes, void* Baseshape);

 //给实物图形存储结构中添加引脚，_iPinMaxID最大的引脚ID
    // VSDK_EXPORT int vSDK_ComponentShape_CreatePinByPinMaxID(void* _BodyPinsShapes, const int _iPinMaxID);
    int vSDK_ComponentShape_CreatePinByPinMaxID(void* BodyPinsShapes, const int IPinMaxID);

 //根据引脚ID给对应的引脚添加引脚图形数据
    // VSDK_EXPORT int vSDK_ComponentShape_SetPinShape(void* _BodyPinsShapes, const int _iPinID, void* _base_shape);
    int vSDK_ComponentShape_SetPinShape(void* BodyPinsShapes, const int IPinID, void* Baseshape);

    // VSDK_EXPORT int vSDK_ComponentShape_SetPinData(void* _BodyPinsShapes, const int _iPinID, char* _cPinName, char* _cPinNumber, double dPinX, double dPinY, double dPinAngle, char* _cPinType, char* _cPinAttribute, char* _cPinModel);
    int vSDK_ComponentShape_SetPinData(void* BodyPinsShapes, const int IPinID, char* CPinName, char* CPinNumber, double DPinX, double DPinY, double DPinAngle, char* CPinType, char* CPinAttribute, char* CPinModel);

    // VSDK_EXPORT int vSDK_ComponentShape_SetPinKayValues(void* _BodyPinsShapes, const int _iPinID, char* _cKey, char* _cValue);
    int vSDK_ComponentShape_SetPinKayValues(void* BodyPinsShapes, const int IPinID, char* CKey, char* CValue);

//----original file----vsdk_net.h
//Net相关
 //设置Net的NetName(网络名称)
    // VSDK_EXPORT int vSDK_Net_SetNetName(Net _Net, const char* NetName);
    int vSDK_Net_SetNetName(void* Net, const char* NetName);

 //获取Net的NetName(网络名称)
    // VSDK_EXPORT int vSDK_Net_GetNetName(Net _Net, char* &NetName);
    int vSDK_Net_GetNetName(void* Net, char* &NetName);

    // VSDK_EXPORT int vSDK_Net_SetNetID(Net _Net, const int NetId);
    int vSDK_Net_SetNetID(void* Net, const int NetId);

    // VSDK_EXPORT int vSDK_Net_GetNetID(Net _Net, int &NetId);
    int vSDK_Net_GetNetID(void* Net, int &NetId);

    // VSDK_EXPORT int vSDK_Net_AddPartPinID(Net _Net, const int _iPartID, const int _iPinID, const int _iTestpoint);
    int vSDK_Net_AddPartPinID(void* Net, const int IPartID, const int IPinID, const int ITestpoint);

    // VSDK_EXPORT int vSDK_Net_AddViaID(Net _Net, const int _iViaID);
    int vSDK_Net_AddViaID(void* Net, const int IViaID);

    // VSDK_EXPORT int vSDK_Net_AddLayerObjectID(Net _Net, const int _iLayerID, const int _iObjectID);
    int vSDK_Net_AddLayerObjectID(void* Net, const int ILayerID, const int IObjectID);

    // VSDK_EXPORT int vSDK_Net_PinDatasCount(Net _Net, int &PinDatasCount);
    int vSDK_Net_PinDatasCount(void* Net, int &PinDatasCount);

    // VSDK_EXPORT int vSDK_Net_ViaDatasCount(Net _Net, int &ViaDatasCount);
    int vSDK_Net_ViaDatasCount(void* Net, int &ViaDatasCount);

    // VSDK_EXPORT int vSDK_Net_LayerObjectsCount(Net _Net, int &LayerObjectsCount);
    int vSDK_Net_LayerObjectsCount(void* Net, int &LayerObjectsCount);

    // VSDK_EXPORT int vSDK_Net_GetPartPinIDByIndex(Net _Net, const int _iIndex, int &_iPartID, int &_iPinID, int &_iTestpoint);
    int vSDK_Net_GetPartPinIDByIndex(void* Net, const int IIndex, int &iPartID, int &iPinID, int &iTestpoint);

 //int &_iViaID;（vSDK_Board_AddVia）Via对应的下标+1
    // VSDK_EXPORT int vSDK_Net_GetViaIDByIndex(Net _Net, const int _iIndex, int &_iViaID);
    int vSDK_Net_GetViaIDByIndex(void* Net, const int IIndex, int &iViaID);

    // VSDK_EXPORT int vSDK_Net_GetLayerObjectIDByIndex(Net _Net, const int _iIndex, int &_iLayerID, int &_iObjectID);
    int vSDK_Net_GetLayerObjectIDByIndex(void* Net, const int IIndex, int &iLayerID, int &iObjectID);

 //给网络添加附加属性Key和值
    // VSDK_EXPORT int vSDK_Net_AddProperty(Net _Net, const char* ckey, const char* cvalue);
    int vSDK_Net_AddProperty(void* Net, const char* Ckey, const char* Cvalue);

 //查找获取网络附加属性Key所对用的值
    // VSDK_EXPORT int vSDK_Net_FindPropertyVal(Net _Net, const char* ckey, char* &cvalue);
    int vSDK_Net_FindPropertyVal(void* Net, const char* Ckey, char* &cvalue);

 //获取网络附加属性的数量
    // VSDK_EXPORT int vSDK_Net_GetPropertyCount(Net _Net, int &_PropertyCount);
    int vSDK_Net_GetPropertyCount(void* Net, int &PropertyCount);

 //根据序号（0~n），获取网络附加属性对应的Key和值
    // VSDK_EXPORT int vSDK_Net_GetPropertyByIndex(Net _Net, int Index, char* &ckey, char* &cvalue);
    int vSDK_Net_GetPropertyByIndex(void* Net, int Index, char* &ckey, char* &cvalue);

 //获取网络的信息
    // VSDK_EXPORT int vSDK_Net_GetNetData(Net _Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount);
    int vSDK_Net_GetNetData(void* Net, int &NetId, char* &NetName, int &PinDatasCount, int &ViaDatasCount, int &LayerObjectsCount);

//----original file----vsdk_package.h
//Package相关
    // VSDK_EXPORT int vSDK_Package_SetPackageName(Package _Package, const char* PackageName);
    int vSDK_Package_SetPackageName(void* Package, const char* PackageName);

    // VSDK_EXPORT int vSDK_Package_GetPackageName(Package _Package, char* &PackageName);
    int vSDK_Package_GetPackageName(void* Package, char* &PackageName);

    // VSDK_EXPORT int vSDK_Package_SetCadShapeName(Package _Package, const char* PackageName);
    int vSDK_Package_SetCadShapeName(void* Package, const char* PackageName);

    // VSDK_EXPORT int vSDK_Package_GetCadShapeName(Package _Package, char* &PackageName);
    int vSDK_Package_GetCadShapeName(void* Package, char* &PackageName);

    // VSDK_EXPORT int vSDK_Package_SetPackageID(Package _Package, const int PackageId);
    int vSDK_Package_SetPackageID(void* Package, const int PackageId);

    // VSDK_EXPORT int vSDK_Package_GetPackageID(Package _Package, int &PackageId);
    int vSDK_Package_GetPackageID(void* Package, int &PackageId);

    // VSDK_EXPORT int vSDK_Package_SetBound(Package _Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax);
    int vSDK_Package_SetBound(void* Package, const double BoundXMin, const double BoundYMin, const double BoundXMax, const double BoundYMax);

    // VSDK_EXPORT int vSDK_Package_GetBound(Package _Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax);
    int vSDK_Package_GetBound(void* Package, double &BoundXMin, double &BoundYMin, double &BoundXMax, double &BoundYMax);

 //给封装添加附加属性Key和值
    // VSDK_EXPORT int vSDK_Package_AddProperty(Package _Package, const char* ckey, const char* cvalue);
    int vSDK_Package_AddProperty(void* Package, const char* Ckey, const char* Cvalue);

 //查找获取封装附加属性Key所对用的值
    // VSDK_EXPORT int vSDK_Package_FindPropertyVal(Package _Package, const char* ckey, char* &cvalue);
    int vSDK_Package_FindPropertyVal(void* Package, const char* Ckey, char* &cvalue);

 //获取封装附加属性的数量
    // VSDK_EXPORT int vSDK_Package_GetPropertyCount(Package _Package, int &_PropertyCount);
    int vSDK_Package_GetPropertyCount(void* Package, int &PropertyCount);

 //根据序号（0~n），获取封装附加属性对应的Key和值
    // VSDK_EXPORT int vSDK_Package_GetPropertyByIndex(Package _Package, int Index, char* &ckey, char* &cvalue);
    int vSDK_Package_GetPropertyByIndex(void* Package, int Index, char* &ckey, char* &cvalue);

 //--------
    // VSDK_EXPORT int vSDK_Package_AddPackagePin(Package _Package, Pin &_Pin);
    int vSDK_Package_AddPackagePin(void* Package, void* &Pin);

    // VSDK_EXPORT int vSDK_Package_AddPackagePin2(Package _Package, const int PinID, const char* PinName, Pin &_Pin);
    int vSDK_Package_AddPackagePin2(void* Package, const int PinID, const char* PinName, void* &Pin);

 //获取封装最大的PINID
    // VSDK_EXPORT int vSDK_Package_GetPackageMaxPinID(Package _Package, int &_iMaxPinID);
    int vSDK_Package_GetPackageMaxPinID(void* Package, int &iMaxPinID);

 //获取封装的引脚数量
    // VSDK_EXPORT int vSDK_Package_GetPackagePinListCount(Package _Package, int &_PinCount);
    int vSDK_Package_GetPackagePinListCount(void* Package, int &PinCount);

 //根据序号（0~n），获取Package中序号对应的引脚Pin
    // VSDK_EXPORT int vSDK_Package_GetPackagePinByIndex(Package _Package, int _PinIndex, Pin &_Pin);
    int vSDK_Package_GetPackagePinByIndex(void* Package, int PinIndex, void* &Pin);

 //--------
    // VSDK_EXPORT int vSDK_Package_AddPackageLayerShape(Package _Package, const char* LayerName, LayerShape &_LayerShape);
    int vSDK_Package_AddPackageLayerShape(void* Package, const char* LayerName, void* &LayerShape);

    // VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeCount(Package _Package, int &_LayerShapeCount);
    int vSDK_Package_GetPackageLayerShapeCount(void* Package, int &LayerShapeCount);

 //根据序号（0~n），获取Package中序号对应的LayerShape
    // VSDK_EXPORT int vSDK_Package_GetPackageLayerShapeByIndex(Package _Package, int _Index, LayerShape &_LayerShape);
    int vSDK_Package_GetPackageLayerShapeByIndex(void* Package, int Index, void* &LayerShape);

 //--------
    // VSDK_EXPORT int vSDK_Package_AddPackagePinLayerShape(Package _Package, const int PinID, PinLayerShape &_PinLayerShape);
    int vSDK_Package_AddPackagePinLayerShape(void* Package, const int PinID, void* &PinLayerShape);

    // VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeCount(Package _Package, int &_PinLayerShapeCount);
    int vSDK_Package_GetPackagePinLayerShapeCount(void* Package, int &PinLayerShapeCount);

 //根据序号（0~n），获取Package中序号对应的PinLayerShape
    // VSDK_EXPORT int vSDK_Package_GetPackagePinLayerShapeByIndex(Package _Package, int _Index, PinLayerShape &_PinLayerShape);
    int vSDK_Package_GetPackagePinLayerShapeByIndex(void* Package, int Index, void* &PinLayerShape);

    // VSDK_EXPORT int vSDK_Package_PinLayerShape_SetPinID(Package _Package, PinLayerShape _PinLayerShape, const int PinID);
    int vSDK_Package_PinLayerShape_SetPinID(void* Package, void* PinLayerShape, const int PinID);

    // VSDK_EXPORT int vSDK_Package_PinLayerShape_GetPinID(Package _Package, PinLayerShape _PinLayerShape, int &PinID);
    int vSDK_Package_PinLayerShape_GetPinID(void* Package, void* PinLayerShape, int &PinID);

    // VSDK_EXPORT int vSDK_Package_PinLayerShape_SetLayerName(Package _Package, PinLayerShape _PinLayerShape, const char* LayerName);
    int vSDK_Package_PinLayerShape_SetLayerName(void* Package, void* PinLayerShape, const char* LayerName);

    // VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerName(Package _Package, PinLayerShape _PinLayerShape, char* &LayerName);
    int vSDK_Package_PinLayerShape_GetLayerName(void* Package, void* PinLayerShape, char* &LayerName);

    // VSDK_EXPORT int vSDK_Package_PinLayerShape_GetLayerShape(Package _Package, PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
    int vSDK_Package_PinLayerShape_GetLayerShape(void* Package, void* PinLayerShape, void* &LayerShape);
    //清除封装上引脚和Body数据
    int vSDK_Package_ClearData(void* Package);
    //设置封装的Outline，需封闭，只支持Round，Rectangle, Polygpn
    int vSDK_Package_SetOutline(void* _Package, void* _Shape);

//----original file----vsdk_packageorpart_shapes.h
 //--------获取封装或元件组织好的图形数据
 //PackageShapes _PackageShapes可以用以下两个函数获取
 //1、vSDK_Board_Package_GetPackageShapesByID，根据PackageID获取封装的图形集
 //2、vSDK_Board_Part_GetPackageShapesByID，根据PartID获取元件的图形集（经过元件中心坐标，角度，正反面转换过的图形集）
 //注意Shape* &_Shape用完必须删除（释放内存）
 //获取Outline的图形数据根据顺序号
    // VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeCount(PackageShapes _PackageShapes, int &_ShapeCount);
    int vSDK_PackageShapes_GetOutlineShapeCount(void* PackageShapes, int &ShapeCount);

 //根据序号（0~n），获取Outline的图形数据
    // VSDK_EXPORT int vSDK_PackageShapes_GetOutlineShapeByIndex(PackageShapes _PackageShapes, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_PackageShapes_GetOutlineShapeByIndex(void* PackageShapes, const int IShapeIndex, void* &Shape);

 //获取PackageShapes非引脚图形数据的层数量，如SILKSCREEN层
    // VSDK_EXPORT int vSDK_PackageShapes_GetLayerShapes_LayerCount(PackageShapes _PackageShapes, int &_LayerCount);
    int vSDK_PackageShapes_GetLayerShapes_LayerCount(void* PackageShapes, int &LayerCount);

 //根据层序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据数量
    // VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_ShapesCount(PackageShapes _PackageShapes, const int _iLayer_Index, char* &_cLayerName, int &_ShapeCount);
    int vSDK_PackageShapes_GetOneLayer_ShapesCount(void* PackageShapes, const int ILayerIndex, char* &cLayerName, int &ShapeCount);

 //根据层序号（0~n）和图形序号（0~n），获取PackageShapes非引脚图形数据在对应层上的图形数据
    // VSDK_EXPORT int vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(PackageShapes _PackageShapes, const int _iLayer_Index, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_PackageShapes_GetOneLayer_OneShapesByIndex(void* PackageShapes, const int ILayerIndex, const int IShapeIndex, void* &Shape);

 //根据引脚编号获取对应引脚的图形数据数量
 //const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
    // VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeCount(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
    int vSDK_PackageShapes_GetPinShapeCount(void* PackageShapes, const int IPinID, const int ITopBotDrill, int &ShapeCount);

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形数据
    // VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_PackageShapes_GetPinShapeByIndex(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);

 //根据引脚编号和对应引脚的图形序号（0~n），获取引脚图形Box
    // VSDK_EXPORT int vSDK_PackageShapes_GetPinShapeBoxByIndex(PackageShapes _PackageShapes, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
    int vSDK_PackageShapes_GetPinShapeBoxByIndex(void* PackageShapes, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY);

//----original file----vsdk_padgroup.h
 //设置PadGroup的PadGroupName
    // VSDK_EXPORT int vSDK_PadGroup_SetPadGroupName(PadGroup _PadGroup, const char* _PadGroupName);
    int vSDK_PadGroup_SetPadGroupName(void* PadGroup, const char* PadGroupName);

 //获取PadGroup的PadGroupName
    // VSDK_EXPORT int vSDK_PadGroup_GetPadGroupName(PadGroup _PadGroup, char* &_PadGroupName);
    int vSDK_PadGroup_GetPadGroupName(void* PadGroup, char* &PadGroupName);

    // VSDK_EXPORT int vSDK_PadGroup_SetPadGroupID(PadGroup _PadGroup, const int _PadGroupID);
    int vSDK_PadGroup_SetPadGroupID(void* PadGroup, const int PadGroupID);

    // VSDK_EXPORT int vSDK_PadGroup_GetPadGroupID(PadGroup _PadGroup, int &_PadGroupID);
    int vSDK_PadGroup_GetPadGroupID(void* PadGroup, int &PadGroupID);

    // VSDK_EXPORT int vSDK_PadGroup_AddPadSymbol(PadGroup _PadGroup, const char* _LayerName, const int _SymbolID, const char* _SymbolName, PadSymbol &_PadSymbol);
    int vSDK_PadGroup_AddPadSymbol(void* PadGroup, const char* LayerName, const int SymbolID, const char* SymbolName, void* &PadSymbol);

 //获取PadGroup中PadSymbol数量
    // VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolListCount(PadGroup _PadGroup, int &_PadSymbolCount);
    int vSDK_PadGroup_GetPadSymbolListCount(void* PadGroup, int &PadSymbolCount);

 //根据序号（0~n），获取PadGroup中序号对应的PadSymbol
    // VSDK_EXPORT int vSDK_PadGroup_GetPadSymbolByIndex(PadGroup _PadGroup, int _PadSymbolIndex, PadSymbol &_PadSymbol);
    int vSDK_PadGroup_GetPadSymbolByIndex(void* PadGroup, int PadSymbolIndex, void* &PadSymbol);

    // VSDK_EXPORT int vSDK_PadGroup_AddProperty(PadGroup _PadGroup, const char* ckey, const char* cvalue);
    int vSDK_PadGroup_AddProperty(void* PadGroup, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_PadGroup_FindPropertyVal(PadGroup _PadGroup, const char* ckey, char* &cvalue);
    int vSDK_PadGroup_FindPropertyVal(void* PadGroup, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_PadGroup_GetPropertyCount(PadGroup _PadGroup, int &_PropertyCount);
    int vSDK_PadGroup_GetPropertyCount(void* PadGroup, int &PropertyCount);

    // VSDK_EXPORT int vSDK_PadGroup_GetPropertyByIndex(PadGroup _PadGroup, int Index, char* &ckey, char* &cvalue);
    int vSDK_PadGroup_GetPropertyByIndex(void* PadGroup, int Index, char* &ckey, char* &cvalue);

//----original file----vsdk_padsymbol.h
 //设置PadSymbol的LayerName
    // VSDK_EXPORT int vSDK_PadSymbol_SetLayerName(PadSymbol _PadSymbol, const char* _LayerName);
    int vSDK_PadSymbol_SetLayerName(void* PadSymbol, const char* LayerName);

 //获取PadSymbol的LayerName
    // VSDK_EXPORT int vSDK_PadSymbol_GetLayerName(PadSymbol _PadSymbol, char* &_LayerName);
    int vSDK_PadSymbol_GetLayerName(void* PadSymbol, char* &LayerName);

    // VSDK_EXPORT int vSDK_PadSymbol_SetSymbolID(PadSymbol _PadSymbol, const int _SymbolID);
    int vSDK_PadSymbol_SetSymbolID(void* PadSymbol, const int SymbolID);

    // VSDK_EXPORT int vSDK_PadSymbol_GetSymbolID(PadSymbol _PadSymbol, int &_SymbolID);
    int vSDK_PadSymbol_GetSymbolID(void* PadSymbol, int &SymbolID);

    // VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolPos(PadSymbol _PadSymbol, const double _PadSymbolPosX, const double _PadSymbolPosY);
    int vSDK_PadSymbol_SetPadSymbolPos(void* PadSymbol, const double PadSymbolPosX, const double PadSymbolPosY);

    // VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolPos(PadSymbol _PadSymbol, double &_PadSymbolPosX, double &_PadSymbolPosY);
    int vSDK_PadSymbol_GetPadSymbolPos(void* PadSymbol, double &PadSymbolPosX, double &PadSymbolPosY);

    // VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolMirror(PadSymbol _PadSymbol, const int _Mirror);
    int vSDK_PadSymbol_SetPadSymbolMirror(void* PadSymbol, const int Mirror);

    // VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolMirror(PadSymbol _PadSymbol, int &_Mirror);
    int vSDK_PadSymbol_GetPadSymbolMirror(void* PadSymbol, int &Mirror);

    // VSDK_EXPORT int vSDK_PadSymbol_SetPadSymbolAngle(PadSymbol _PadSymbol, const double _PadSymbolAngle);
    int vSDK_PadSymbol_SetPadSymbolAngle(void* PadSymbol, const double PadSymbolAngle);

    // VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolAngle(PadSymbol _PadSymbol, double &_PadSymbolAngle);
    int vSDK_PadSymbol_GetPadSymbolAngle(void* PadSymbol, double &PadSymbolAngle);

    // VSDK_EXPORT int vSDK_PadSymbol_GetPadSymbolData(PadSymbol _PadSymbol, char* &_LayerName, int &_SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror);
    int vSDK_PadSymbol_GetPadSymbolData(void* PadSymbol, char* &LayerName, int &SymbolID, double &PadSymbolPosX, double &PadSymbolPosY, double &PadSymbolAngle, int &Mirror);

//----original file----vsdk_panel.h
//Panel相关
 //设置Panel的PcbName(基板名称)
    // VSDK_EXPORT int vSDK_Panel_SetPcbName(Panel _Panel, const char* PcbName);
    int vSDK_Panel_SetPcbName(void* Panel, const char* PcbName);

 //获取Panel的PcbName(基板名称)
    // VSDK_EXPORT int vSDK_Panel_GetPcbName(Panel _Panel, char* &PcbName);
    int vSDK_Panel_GetPcbName(void* Panel, char* &PcbName);

    // VSDK_EXPORT int vSDK_Panel_SetStepPos(Panel _Panel, const double X, const double Y);
    int vSDK_Panel_SetStepPos(void* Panel, const double X, const double Y);

    // VSDK_EXPORT int vSDK_Panel_GetStepPos(Panel _Panel, double &X, double &Y);
    int vSDK_Panel_GetStepPos(void* Panel, double &X, double &Y);

 //矩阵拼，每步X，Y偏移量
    // VSDK_EXPORT int vSDK_Panel_SetStepOffset(Panel _Panel, const double DX, const double DY);
    int vSDK_Panel_SetStepOffset(void* Panel, const double DX, const double DY);

    // VSDK_EXPORT int vSDK_Panel_GetStepOffset(Panel _Panel, double &DX, double &DY);
    int vSDK_Panel_GetStepOffset(void* Panel, double &DX, double &DY);

 //矩阵拼X，Y板数量
    // VSDK_EXPORT int vSDK_Panel_SetStepXYCount(Panel _Panel, const int CountX, const int CountY);
    int vSDK_Panel_SetStepXYCount(void* Panel, const int CountX, const int CountY);

    // VSDK_EXPORT int vSDK_Panel_GetStepXYCount(Panel _Panel, int &CountX, int &CountY);
    int vSDK_Panel_GetStepXYCount(void* Panel, int &CountX, int &CountY);

 //矩阵拼角度
    // VSDK_EXPORT int vSDK_Panel_SetStepAngle(Panel _Panel, const double Angle);
    int vSDK_Panel_SetStepAngle(void* Panel, const double Angle);

    // VSDK_EXPORT int vSDK_Panel_GetStepAngle(Panel _Panel, double &Angle);
    int vSDK_Panel_GetStepAngle(void* Panel, double &Angle);

    // VSDK_EXPORT int vSDK_Panel_SetStepMirror(Panel _Panel, const int Mirror);
    int vSDK_Panel_SetStepMirror(void* Panel, const int Mirror);

    // VSDK_EXPORT int vSDK_Panel_GetStepMirror(Panel _Panel, int &Mirror);
    int vSDK_Panel_GetStepMirror(void* Panel, int &Mirror);

    // VSDK_EXPORT int vSDK_Panel_SetPanelData(Panel _Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror);
    int vSDK_Panel_SetPanelData(void* Panel, const char* PcbName, const double X, const double Y, const int CountX, const int CountY, const double DX, const double DY, const double Angle, const int Mirror);

    // VSDK_EXPORT int vSDK_Panel_GetPanelData(Panel PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName);
    int vSDK_Panel_GetPanelData(void* PanelData, int &PanelId, double &X, double &Y, double &DX, double &DY, int &CountX, int &CountY, double &Angle, int &Flip, int &Mirror, char* &PcbName);

//----original file----vsdk_parameters.h
//Parameter相关
    // VSDK_EXPORT int vSDK_Parameter_GetAllMachineCount(Board _Board, int &_iCount);
    int vSDK_Parameter_GetAllMachineCount(void* Board, int &iCount);

    // VSDK_EXPORT int vSDK_Parameter_GetMachineByIndex(Board _Board, const int _Index, char* &_cMachineName);
    int vSDK_Parameter_GetMachineByIndex(void* Board, const int Index, char* &cMachineName);

    // VSDK_EXPORT int vSDK_Parameter_GetAllKeyCount(Board _Board, int &_iCount);
    int vSDK_Parameter_GetAllKeyCount(void* Board, int &iCount);

    // VSDK_EXPORT int vSDK_Parameter_GetKeyByIndex(Board _Board, const int _Index, char* &_cKey);
    int vSDK_Parameter_GetKeyByIndex(void* Board, const int Index, char* &cKey);

    // VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue);

    // VSDK_EXPORT int vSDK_Parameter_GetParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, char* &cValue);

    // VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);

    // VSDK_EXPORT int vSDK_Parameter_GetParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, char* &cValue);

    // VSDK_EXPORT int vSDK_Parameter_GetParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValueByPNAndPackage(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);

 //const bool _bIsBomPN;获取于int vSDK_Part_GetInBomStatus(Part _Part, int &_InBom);
 //int &_InBom
 // 0:表示不在BOM中:_bIsBomPN为false;const char* _cPNName获取于int vSDK_Part_GetCadPN(Part _Part, char* &_CadPN);
 // 1:表示在BOM中: _bIsBomPN为true ;const char* _cPNName获取于int vSDK_Part_GetBomPN(Part _Part, char* &_BomPN);
 //const char* _cPackageName:来源于vSDK_Part_GetPackageName，vSDK_Package_GetPackageName
    // VSDK_EXPORT int vSDK_Parameter_GetParameterValue(Board _Board, const char* _cPartName, const bool _bIsBomPN, const char* _cPNName, const char* _cPackageName, const char* _cMachineName, const char* _cKey, char* &_cValue);
    int vSDK_Parameter_GetParameterValue(void* Board, const char* CPartName, const bool BIsBomPN, const char* CPNName, const char* CPackageName, const char* CMachineName, const char* CKey, char* &cValue);

    // VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, const char* _cValue);
    int vSDK_Parameter_AddParameterValueByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Parameter_AddParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey, const char* _cValue);
    int vSDK_Parameter_AddParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey, const char* _cValue);
    int vSDK_Parameter_AddParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Parameter_AddParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey, const char* _cValue);
    int vSDK_Parameter_AddParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Parameter_AddParameterValueByPNAndPackage(Board _Board, const bool _bIsInBOM, const char* _cPN, const char* _cPackageName, const char* _cMachineName, const char* _cKey, const char* _cValue);
    int vSDK_Parameter_AddParameterValueByPNAndPackage(void* Board, const bool BIsInBOM, const char* CPN, const char* CPackageName, const char* CMachineName, const char* CKey, const char* CValue);

    // VSDK_EXPORT int vSDK_Parameter_DeleteParameterByCADPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey);
    int vSDK_Parameter_DeleteParameterByCADPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey);

    // VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByBOMPN(Board _Board, const char* _cPN, const char* _cMachineName, const char* _cKey);
    int vSDK_Parameter_DeleteParameterValueByBOMPN(void* Board, const char* CPN, const char* CMachineName, const char* CKey);

    // VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByCADPackage(Board _Board, const char* _cPackageName, const char* _cMachineName, const char* _cKey);
    int vSDK_Parameter_DeleteParameterValueByCADPackage(void* Board, const char* CPackageName, const char* CMachineName, const char* CKey);

    // VSDK_EXPORT int vSDK_Parameter_DeleteParameterValueByCADPart(Board _Board, const char* _cPartName, const char* _cMachineName, const char* _cKey);
    int vSDK_Parameter_DeleteParameterValueByCADPart(void* Board, const char* CPartName, const char* CMachineName, const char* CKey);

 //获取图形操作类型及主指针int &_ModeType, void* &_EditShape
    // VSDK_EXPORT int vSDK_Parameter_Part_GetEditShape(Board _Board, const char* _cPartName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
    int vSDK_Parameter_Part_GetEditShape(void* Board, const char* CPartName, const char* CMachineName, int &ModeType, void* &EditShape);

    // VSDK_EXPORT int vSDK_Parameter_PNAndPackage_GetEditShape(Board _Board, const char* _cPN, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
    int vSDK_Parameter_PNAndPackage_GetEditShape(void* Board, const char* CPN, const bool BIsBomPN, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape);

    // VSDK_EXPORT int vSDK_Parameter_Package_GetEditShape(Board _Board, const char* _cPackageName, const char* _cMachineName, int &_ModeType, void* &_EditShape);
    int vSDK_Parameter_Package_GetEditShape(void* Board, const char* CPackageName, const char* CMachineName, int &ModeType, void* &EditShape);

 //注意Shape* &_Shape使用完要释放
    // VSDK_EXPORT int vSDK_Parameter_SetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Parameter_SetEditShape_OutlineShape(void* Board, void* EditShape, const int ModeType, void* Shape);

    // VSDK_EXPORT int vSDK_Parameter_GetEditShape_OutlineShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Parameter_GetEditShape_OutlineShape(void* Board, void* EditShape, const int ModeType, void* &Shape);

    // VSDK_EXPORT int vSDK_Parameter_Delete_OutlineShape(Board _Board, const char* _cPartName, const char* _cPNName, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName);
    int vSDK_Parameter_Delete_OutlineShape(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName);

    // VSDK_EXPORT int vSDK_Parameter_SetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_Parameter_SetEditShape_PolarityShape(void* Board, void* EditShape, const int ModeType, void* Shape);

    // VSDK_EXPORT int vSDK_Parameter_GetEditShape_PolarityShape(Board _Board, void* _EditShape, const int _ModeType, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Parameter_GetEditShape_PolarityShape(void* Board, void* EditShape, const int ModeType, void* &Shape);

    // VSDK_EXPORT int vSDK_Parameter_Delete_PolarityShape(Board _Board, const char* _cPartName, const char* _cPNName, const bool _bIsBomPN, const char* _cPackageName, const char* _cMachineName);
    int vSDK_Parameter_Delete_PolarityShape(void* Board, const char* CPartName, const char* CPNName, const bool BIsBomPN, const char* CPackageName, const char* CMachineName);

 //PinOffset
    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
    int vSDK_ParameterEdit_SetEditShape_PinOffset_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
    int vSDK_ParameterEdit_GetEditShape_PinOffset_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount);

    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_ParameterEdit_SetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_ParameterEdit_GetEditShape_PinOffset_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);

 //SENSOR
    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
    int vSDK_ParameterEdit_SetEditShape_SENSOR_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
    int vSDK_ParameterEdit_GetEditShape_SENSOR_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount);

    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_ParameterEdit_SetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_ParameterEdit_GetEditShape_SENSOR_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);

 //INSPECTION
    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, const int _iPinMaxID);
    int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, const int ModeType, const int IPinMaxID);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(Board _Board, void* _EditShape, const int _ModeType, int &_iPinCount);
    int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinCount(void* Board, void* EditShape, const int ModeType, int &iPinCount);

    // VSDK_EXPORT int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* _Shape);
    int vSDK_ParameterEdit_SetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* Shape);

    // VSDK_EXPORT int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(Board _Board, void* _EditShape, const int _ModeType, const int _iPinID, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_ParameterEdit_GetEditShape_INSPECTION_PinShapeByID(void* Board, void* EditShape, const int ModeType, const int IPinID, void* &Shape);

 //删除
    // VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins(Board _Board, void* _EditShape, const int _ModeType);
    int vSDK_ParameterEdit_Delete_EditShape_PinOffset_AllPins(void* Board, void* EditShape, const int ModeType);

    // VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins(Board _Board, void* _EditShape, const int _ModeType);
    int vSDK_ParameterEdit_Delete_EditShape_SENSOR_AllPins(void* Board, void* EditShape, const int ModeType);

    // VSDK_EXPORT int vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins(Board _Board, void* _EditShape, const int _ModeType);
    int vSDK_ParameterEdit_Delete_EditShape_INSPECTION_AllPins(void* Board, void* EditShape, const int ModeType);

//----original file----vsdk_part.h
//Part相关
 //设置Part的PartName
    // VSDK_EXPORT int vSDK_Part_SetPartName(Part _Part, const char* _PartName);
    int vSDK_Part_SetPartName(void* Part, const char* PartName);

 //获取Part的PartName
    // VSDK_EXPORT int vSDK_Part_GetPartName(Part _Part, char* &_PartName);
    int vSDK_Part_GetPartName(void* Part, char* &PartName);

    // VSDK_EXPORT int vSDK_Part_SetPartID(Part _Part, const int _PartID);
    int vSDK_Part_SetPartID(void* Part, const int PartID);

    // VSDK_EXPORT int vSDK_Part_GetPartID(Part _Part, int &_PartID);
    int vSDK_Part_GetPartID(void* Part, int &PartID);

    // VSDK_EXPORT int vSDK_Part_SetPartPos(Part _Part, const double _PartPosX, const double _PartPosY);
    int vSDK_Part_SetPartPos(void* Part, const double PartPosX, const double PartPosY);

    // VSDK_EXPORT int vSDK_Part_GetPartPos(Part _Part, double &_PartPosX, double &_PartPosY);
    int vSDK_Part_GetPartPos(void* Part, double &PartPosX, double &PartPosY);

    // VSDK_EXPORT int vSDK_Part_SetPartAngle(Part _Part, const double _PartAngle);
    int vSDK_Part_SetPartAngle(void* Part, const double PartAngle);

    // VSDK_EXPORT int vSDK_Part_GetPartAngle(Part _Part, double &_PartAngle);
    int vSDK_Part_GetPartAngle(void* Part, double &PartAngle);

    // VSDK_EXPORT int vSDK_Part_SetMirror(Part _Part, const int _Mirror);
    int vSDK_Part_SetMirror(void* Part, const int Mirror);

    // VSDK_EXPORT int vSDK_Part_GetMirror(Part _Part, int &_Mirror);
    int vSDK_Part_GetMirror(void* Part, int &Mirror);

    // VSDK_EXPORT int vSDK_Part_SetPinCount(Part _Part, const int _PinCount);
    int vSDK_Part_SetPinCount(void* Part, const int PinCount);

    // VSDK_EXPORT int vSDK_Part_GetPinCount(Part _Part, int &_PinCount);
    int vSDK_Part_GetPinCount(void* Part, int &PinCount);

    // VSDK_EXPORT int vSDK_Part_SetPackageID(Part _Part, const int _PackageID);
    int vSDK_Part_SetPackageID(void* Part, const int PackageID);

    // VSDK_EXPORT int vSDK_Part_GetPackageID(Part _Part, int &_PackageID);
    int vSDK_Part_GetPackageID(void* Part, int &PackageID);

    // VSDK_EXPORT int vSDK_Part_GetPackage(Part _Part, Package &_Package);
    int vSDK_Part_GetPackage(void* Part, void* &Package);

    // VSDK_EXPORT int vSDK_Part_SetPackageName(Part _Part, const char* _PackageName);
    int vSDK_Part_SetPackageName(void* Part, const char* PackageName);

    // VSDK_EXPORT int vSDK_Part_GetPackageName(Part _Part, char* &_PackageName);
    int vSDK_Part_GetPackageName(void* Part, char* &PackageName);

    // VSDK_EXPORT int vSDK_Part_SetPkgType(Part _Part, const char* _PkgType);
    int vSDK_Part_SetPkgType(void* Part, const char* PkgType);

    // VSDK_EXPORT int vSDK_Part_GetPkgType(Part _Part, char* &_PkgType);
    int vSDK_Part_GetPkgType(void* Part, char* &PkgType);

    // VSDK_EXPORT int vSDK_Part_SetLayerName(Part _Part, const char* _LayerName);
    int vSDK_Part_SetLayerName(void* Part, const char* LayerName);

    // VSDK_EXPORT int vSDK_Part_GetLayerName(Part _Part, char* &_LayerName);
    int vSDK_Part_GetLayerName(void* Part, char* &LayerName);

    // VSDK_EXPORT int vSDK_Part_SetLayerSide(Part _Part, const int _LayerSide);
    int vSDK_Part_SetLayerSide(void* Part, const int LayerSide);

    // VSDK_EXPORT int vSDK_Part_GetLayerSide(Part _Part, int &_LayerSide);
    int vSDK_Part_GetLayerSide(void* Part, int &LayerSide);

    // VSDK_EXPORT int vSDK_Part_SetInBomStatus(Part _Part, const int _InBom);
    int vSDK_Part_SetInBomStatus(void* Part, const int InBom);

    // VSDK_EXPORT int vSDK_Part_GetInBomStatus(Part _Part, int &_InBom);
    int vSDK_Part_GetInBomStatus(void* Part, int &InBom);

    // VSDK_EXPORT int vSDK_Part_SetPlaceMode(Part _Part, const int _PlaceMode);
    int vSDK_Part_SetPlaceMode(void* Part, const int PlaceMode);

    // VSDK_EXPORT int vSDK_Part_GetPlaceMode(Part _Part, int &_PlaceMode);
    int vSDK_Part_GetPlaceMode(void* Part, int &PlaceMode);

    // VSDK_EXPORT int vSDK_Part_SetCadShapeName(Part _Part, const char* _CadShapeName);
    int vSDK_Part_SetCadShapeName(void* Part, const char* CadShapeName);

    // VSDK_EXPORT int vSDK_Part_GetCadShapeName(Part _Part, char* &_CadShapeName);
    int vSDK_Part_GetCadShapeName(void* Part, char* &CadShapeName);

    // VSDK_EXPORT int vSDK_Part_SetCadPN(Part _Part, const char* _CadPN);
    int vSDK_Part_SetCadPN(void* Part, const char* CadPN);

    // VSDK_EXPORT int vSDK_Part_GetCadPN(Part _Part, char* &_CadPN);
    int vSDK_Part_GetCadPN(void* Part, char* &CadPN);

    // VSDK_EXPORT int vSDK_Part_SetBomPN(Part _Part, const char* _BomPN);
    int vSDK_Part_SetBomPN(void* Part, const char* BomPN);

    // VSDK_EXPORT int vSDK_Part_GetBomPN(Part _Part, char* &_BomPN);
    int vSDK_Part_GetBomPN(void* Part, char* &BomPN);

    // VSDK_EXPORT int vSDK_Part_SetBomPartName(Part _Part, const char* _BomPartName);
    int vSDK_Part_SetBomPartName(void* Part, const char* BomPartName);

    // VSDK_EXPORT int vSDK_Part_GetBomPartName(Part _Part, char* &_BomPartName);
    int vSDK_Part_GetBomPartName(void* Part, char* &BomPartName);

    // VSDK_EXPORT int vSDK_Part_SetBomCheckType(Part _Part, const int _CheckType);
    int vSDK_Part_SetBomCheckType(void* Part, const int CheckType);

    // VSDK_EXPORT int vSDK_Part_GetBomCheckType(Part _Part, int &_CheckType);
    int vSDK_Part_GetBomCheckType(void* Part, int &CheckType);

    // VSDK_EXPORT int vSDK_Part_SetBomMainPNIndex(Part _Part, const int _MainPNIndex);
    int vSDK_Part_SetBomMainPNIndex(void* Part, const int MainPNIndex);

    // VSDK_EXPORT int vSDK_Part_GetBomMainPNIndex(Part _Part, int &_MainPNIndex);
    int vSDK_Part_GetBomMainPNIndex(void* Part, int &MainPNIndex);

    // VSDK_EXPORT int vSDK_Part_AddProperty(Part _Part, const char* ckey, const char* cvalue);
    int vSDK_Part_AddProperty(void* Part, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Part_FindPropertyVal(Part _Part, const char* ckey, char* &cvalue);
    int vSDK_Part_FindPropertyVal(void* Part, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Part_GetPropertyCount(Part _Part, int &_PropertyCount);
    int vSDK_Part_GetPropertyCount(void* Part, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Part_GetPropertyByIndex(Part _Part, int Index, char* &ckey, char* &cvalue);
    int vSDK_Part_GetPropertyByIndex(void* Part, int Index, char* &ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Part_GetPartData(Part _Part, int &_PartID, char* &_PartName, double &_PartPosX, double &_PartPosY, double &_PartAngle, int &_Mirror, int &_PinCount, int &_PackageID, char* &_PackageName, char* &_PkgType, char* &_LayerName, int &_LayerSide, char* &_CadPN, char* &_BomPN, int &_InBom, int &_PlaceMode, char* &_CadShapeName, char* &_BomPartName, int &_BomCheckType, int &_BomMainPnIndex);
    int vSDK_Part_GetPartData(void* Part, int &PartID, char* &PartName, double &PartPosX, double &PartPosY, double &PartAngle, int &Mirror, int &PinCount, int &PackageID, char* &PackageName, char* &PkgType, char* &LayerName, int &LayerSide, char* &CadPN, char* &BomPN, int &InBom, int &PlaceMode, char* &CadShapeName, char* &BomPartName, int &BomCheckType, int &BomMainPnIndex);

//----original file----vsdk_pin.h
//Pin相关
 //设置Pin的PinName
    // VSDK_EXPORT int vSDK_Pin_SetPinName(Pin _Pin, const char* _PinName);
    int vSDK_Pin_SetPinName(void* Pin, const char* PinName);

 //获取Pin的PinName
    // VSDK_EXPORT int vSDK_Pin_GetPinName(Pin _Pin, char* &_PinName);
    int vSDK_Pin_GetPinName(void* Pin, char* &PinName);

    // VSDK_EXPORT int vSDK_Pin_SetPinNumber(Pin _Pin, const char* _PinNumber);
    int vSDK_Pin_SetPinNumber(void* Pin, const char* PinNumber);

    // VSDK_EXPORT int vSDK_Pin_GetPinNumber(Pin _Pin, char* &_PinNumber);
    int vSDK_Pin_GetPinNumber(void* Pin, char* &PinNumber);

    // VSDK_EXPORT int vSDK_Pin_SetPinID(Pin _Pin, const int _PinID);
    int vSDK_Pin_SetPinID(void* Pin, const int PinID);

    // VSDK_EXPORT int vSDK_Pin_GetPinID(Pin _Pin, int &_PinID);
    int vSDK_Pin_GetPinID(void* Pin, int &PinID);

    // VSDK_EXPORT int vSDK_Pin_SetPinPos(Pin _Pin, const double _PinPosX, const double _PinPosY);
    int vSDK_Pin_SetPinPos(void* Pin, const double PinPosX, const double PinPosY);

    // VSDK_EXPORT int vSDK_Pin_GetPinPos(Pin _Pin, double &_PinPosX, double &_PinPosY);
    int vSDK_Pin_GetPinPos(void* Pin, double &PinPosX, double &PinPosY);

    // VSDK_EXPORT int vSDK_Pin_SetPinSide(Pin _Pin, const int _PinSide);
    int vSDK_Pin_SetPinSide(void* Pin, const int PinSide);

    // VSDK_EXPORT int vSDK_Pin_GetPinSide(Pin _Pin, int &_PinSide);
    int vSDK_Pin_GetPinSide(void* Pin, int &PinSide);

    // VSDK_EXPORT int vSDK_Pin_SetPinAngle(Pin _Pin, const double _PinAngle);
    int vSDK_Pin_SetPinAngle(void* Pin, const double PinAngle);

    // VSDK_EXPORT int vSDK_Pin_GetPinAngle(Pin _Pin, double &_PinAngle);
    int vSDK_Pin_GetPinAngle(void* Pin, double &PinAngle);

    // VSDK_EXPORT int vSDK_Pin_SetPadName(Pin _Pin, const char* PadName);
    int vSDK_Pin_SetPadName(void* Pin, const char* PadName);

    // VSDK_EXPORT int vSDK_Pin_GetPadName(Pin _Pin, char* &PadName);
    int vSDK_Pin_GetPadName(void* Pin, char* &PadName);

    // VSDK_EXPORT int vSDK_Pin_SetPadGroupID(Pin _Pin, const int PadGroupID);
    int vSDK_Pin_SetPadGroupID(void* Pin, const int PadGroupID);

    // VSDK_EXPORT int vSDK_Pin_GetPadGroupID(Pin _Pin, int &PadGroupID);
    int vSDK_Pin_GetPadGroupID(void* Pin, int &PadGroupID);

    // VSDK_EXPORT int vSDK_Pin_AddProperty(Pin _Pin, const char* ckey, const char* cvalue);
    int vSDK_Pin_AddProperty(void* Pin, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Pin_FindPropertyVal(Pin _Pin, const char* ckey, char* &cvalue);
    int vSDK_Pin_FindPropertyVal(void* Pin, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Pin_GetPropertyCount(Pin _Pin, int &_PropertyCount);
    int vSDK_Pin_GetPropertyCount(void* Pin, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Pin_GetPropertyByIndex(Pin _Pin, int Index, char* &ckey, char* &cvalue);
    int vSDK_Pin_GetPropertyByIndex(void* Pin, int Index, char* &ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Pin_GetPinData(Pin _Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName);
    int vSDK_Pin_GetPinData(void* Pin, int &PinID, int &PinSide, int &SymbMaxId, int &PadGroupId, char* &PinNumber, char* &PinName, double &PinPosX, double &PinPosY, double &PinAngle, char* &PadName);

//----original file----vsdk_pinlayershape.h
//PinLayerShape相关相关
//PinLayerShape来自于函数vSDK_Package_GetPackagePinLayerShapeByIndex
    // VSDK_EXPORT int vSDK_PinLayerShape_SetPinID(PinLayerShape _PinLayerShape, const int PinID);
    int vSDK_PinLayerShape_SetPinID(void* PinLayerShape, const int PinID);

    // VSDK_EXPORT int vSDK_PinLayerShape_GetPinID(PinLayerShape _PinLayerShape, int &PinID);
    int vSDK_PinLayerShape_GetPinID(void* PinLayerShape, int &PinID);

    // VSDK_EXPORT int vSDK_PinLayerShape_SetLayerName(PinLayerShape _PinLayerShape, const char* LayerName);
    int vSDK_PinLayerShape_SetLayerName(void* PinLayerShape, const char* LayerName);

    // VSDK_EXPORT int vSDK_PinLayerShape_GetLayerName(PinLayerShape _PinLayerShape, char* &LayerName);
    int vSDK_PinLayerShape_GetLayerName(void* PinLayerShape, char* &LayerName);

    // VSDK_EXPORT int vSDK_PinLayerShape_GetLayerShape(PinLayerShape _PinLayerShape, LayerShape &_LayerShape);
    int vSDK_PinLayerShape_GetLayerShape(void* PinLayerShape, void* &LayerShape);

    // VSDK_EXPORT int vSDK_PinLayerShape_GetPinLayerShapeData(PinLayerShape _PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, LayerShape &_LayerShape);
    int vSDK_PinLayerShape_GetPinLayerShapeData(void* PinLayerShape, int &PinID, char* &LayerName, int &OffsetX, int &OffsetY, void* &LayerShape);

//----original file----vsdk_pinshape.h
//获取封装元件引脚图形数据
//const int _iTopBotDrill;1:获取正面，2:获取反面，3:获取孔
    // VSDK_EXPORT int vSDK_Board_GetPackagePinShapeCount(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
    int vSDK_Board_GetPackagePinShapeCount(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, int &ShapeCount);

    // VSDK_EXPORT int vSDK_Board_GetPackagePinShapeByIndex(Board _Board, const int _iPackageID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Board_GetPackagePinShapeByIndex(void* Board, const int IPackageID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);

    // VSDK_EXPORT int vSDK_Board_GetPartPinShapeCount(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, int &_ShapeCount);
    int vSDK_Board_GetPartPinShapeCount(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, int &ShapeCount);

    // VSDK_EXPORT int vSDK_Board_GetPartPinShapeByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Board_GetPartPinShapeByIndex(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, void* &Shape);

    // VSDK_EXPORT int vSDK_Board_GetPartPinShapeBoxByIndex(Board _Board, const int _iPartID, const int _iPinID, const int _iTopBotDrill, const int _iShape_Index, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
    int vSDK_Board_GetPartPinShapeBoxByIndex(void* Board, const int IPartID, const int IPinID, const int ITopBotDrill, const int IShapeIndex, double &MinX, double &MinY, double &MaxX, double &MaxY);

//----original file----vsdk_smtmachinepds_datas.h
 //const char* _cMachineName，不同加速器模式机器型号类名，由Vayo规定
 //const char* _cKey1, const char* _cKey2暂时都穿传空字符串
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas(Pcb _Pcb, const char* _cMachineName, const char* _cKey1, const char* _cKey2, void* &_MACHINEPD_Datas);
    int vSDK_SMT_MACHINEPD_Get_MACHINEPDDatas(void* Pcb, const char* CMachineName, const char* CKey1, const char* CKey2, void* &MACHINEPDDatas);

 //给MACHINEPD添加附加属性Key和值
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_AddProperty(void* _MACHINEPD_Datas, const char* ckey, const char* cvalue);
    int vSDK_SMT_MACHINEPD_AddProperty(void* MACHINEPDDatas, const char* Ckey, const char* Cvalue);

 //查找获取MACHINEPD附加属性Key所对用的值
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_FindPropertyVal(void* _MACHINEPD_Datas, const char* ckey, char* &cvalue);
    int vSDK_SMT_MACHINEPD_FindPropertyVal(void* MACHINEPDDatas, const char* Ckey, char* &cvalue);

    //清空当前的MACHINEPD_Datas数据下的PDShape和Part
    int vSDK_SMT_MACHINEPD_ClearData(void *_MACHINEPD_Datas);

 //设置对应的MACHINEPD被变化，影响保存等
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Set_Changed(void* _MACHINEPD_Datas);
    int vSDK_SMT_MACHINEPD_Set_Changed(void* MACHINEPDDatas);

 //-----------------------------------------------------------------------
 //PDShape相关
 //根据PDShape名称向关联PDShape数据存储结构中添加生成一个PDShape结构
 //增加PD外形
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Add_PDShape(void* _MACHINEPD_Datas, const char* _cPDShapeName, int &_iPDShapeID, void* &_PDShape_Data);
    int vSDK_SMT_MACHINEPD_Add_PDShape(void* MACHINEPDDatas, const char* CPDShapeName, int &iPDShapeID, void* &PDShapeData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeCount(void* _MACHINEPD_Datas, int &_iPDShapeCount);
    int vSDK_SMT_MACHINEPD_Get_PDShapeCount(void* MACHINEPDDatas, int &iPDShapeCount);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeByIndex(void* _MACHINEPD_Datas, const int _iPDShapeIndex, void* &_PDShape_Data);
    int vSDK_SMT_MACHINEPD_Get_PDShapeByIndex(void* MACHINEPDDatas, const int IPDShapeIndex, void* &PDShapeData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeByName(void* _MACHINEPD_Datas, const char* _cPDShapeName, void* &_PDShape_Data);
    int vSDK_SMT_MACHINEPD_Get_PDShapeByName(void* MACHINEPDDatas, const char* CPDShapeName, void* &PDShapeData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PDShapeInfo(void* _PDShape_Data, int &_iPDShapeIndex, char* &_cPDShapeName);
    int vSDK_SMT_MACHINEPD_Get_PDShapeInfo(void* PDShapeData, int &iPDShapeIndex, char* &cPDShapeName);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PDShape_AddProperty(void* _PDShape_Data, const char* ckey, const char* cvalue);
    int vSDK_SMT_MACHINEPD_PDShape_AddProperty(void* PDShapeData, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal(void* _PDShape_Data, const char* ckey, char* &cvalue);
    int vSDK_SMT_MACHINEPD_PDShape_FindPropertyVal(void* PDShapeData, const char* Ckey, char* &cvalue);

 //获取PD的外形数据
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes(void* _PDShape_Data, void* &_PinLayerShapes);
    int vSDK_SMT_MACHINEPD_Get_PackagePinLayerShapes(void* PDShapeData, void* &PinLayerShapes);

 //往外形数据中设置引脚数量
 //const int _iTopBotDrill;1:正面，2:反面，3:孔
    // VSDK_EXPORT int vSDK_PinLayerShapes_Add_PinCount(void* _PinLayerShapes, const int _iTopBotDrill, const int _iPinCount);
    int vSDK_PinLayerShapes_Add_PinCount(void* PinLayerShapes, const int ITopBotDrill, const int IPinCount);

 //void* &_vayobase_shape用接口生成vSDK_BaseShape_CreateShapeByCircle
 //_iPinID:往里加时，序号+1
    // VSDK_EXPORT int vSDK_PinLayerShapes_Add_PinShape(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, void* _vayobase_shape);
    int vSDK_PinLayerShapes_Add_PinShape(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, void* Vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Add_Outline(void* sub_PinLayerShapes, void* _vayobase_shape);
    int vSDK_PinLayerShapes_Add_Outline(void* SubPinLayerShapes, void* Vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Add_LayerOutline(void* sub_PinLayerShapes, const char* _cLayerName, void* _vayobase_shape);
    int vSDK_PinLayerShapes_Add_LayerOutline(void* SubPinLayerShapes, const char* CLayerName, void* Vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Add_Polarity_Shape(void* sub_PinLayerShapes, void* _vayobase_shape);
    int vSDK_PinLayerShapes_Add_Polarity_Shape(void* SubPinLayerShapes, void* Vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_PinCount(void* sub_PinLayerShapes, const int _iTopBotDrill, int &_iPinCount);
    int vSDK_PinLayerShapes_Get_PinCount(void* SubPinLayerShapes, const int ITopBotDrill, int &iPinCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_PinShapeCount(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, int &_ShapeCount);
    int vSDK_PinLayerShapes_Get_PinShapeCount(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, int &ShapeCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_Pin_OneShape(void* sub_PinLayerShapes, const int _iTopBotDrill, const int _iPinID, const int _iShapeIndex, void* &_vayobase_shape);
    int vSDK_PinLayerShapes_Get_Pin_OneShape(void* SubPinLayerShapes, const int ITopBotDrill, const int IPinID, const int IShapeIndex, void* &vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_Outline_ShapeCount(void* sub_PinLayerShapes, int &_ShapeCount);
    int vSDK_PinLayerShapes_Get_Outline_ShapeCount(void* SubPinLayerShapes, int &ShapeCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_Outline_OneShape(void* sub_PinLayerShapes, int _iShapeIndex, void* &_vayobase_shape);
    int vSDK_PinLayerShapes_Get_Outline_OneShape(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_LayerCount(void* sub_PinLayerShapes, int &_iLayerCount);
    int vSDK_PinLayerShapes_Get_LayerOutline_LayerCount(void* SubPinLayerShapes, int &iLayerCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount(void* sub_PinLayerShapes, int _iLayerIndex, char* &_cLayerName, int &_ShapeCount);
    int vSDK_PinLayerShapes_Get_LayerOutline_LayerShapeCount(void* SubPinLayerShapes, int ILayerIndex, char* &cLayerName, int &ShapeCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_LayerOutline_OneShape(void* sub_PinLayerShapes, const char* _cLayerName, int _iShapeIndex, void* &_vayobase_shape);
    int vSDK_PinLayerShapes_Get_LayerOutline_OneShape(void* SubPinLayerShapes, const char* CLayerName, int IShapeIndex, void* &vayobaseshape);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_Polarity_ShapeCount(void* sub_PinLayerShapes, int &_ShapeCount);
    int vSDK_PinLayerShapes_Get_Polarity_ShapeCount(void* SubPinLayerShapes, int &ShapeCount);

    // VSDK_EXPORT int vSDK_PinLayerShapes_Get_Polarity_OneShape(void* sub_PinLayerShapes, int _iShapeIndex, void* &_vayobase_shape);
    int vSDK_PinLayerShapes_Get_Polarity_OneShape(void* SubPinLayerShapes, int IShapeIndex, void* &vayobaseshape);

 //1:Round;2:Rectangle;24:Line;14:Arc;16:Polygon;71:TRIANGLE;8:CROSS
    // VSDK_EXPORT int vSDK_VBaseShape_Get_ShapeType(void* _vayobase_shape, int &_ShapeType);
    int vSDK_VBaseShape_Get_ShapeType(void* Vayobaseshape, int &ShapeType);

    // VSDK_EXPORT int vSDK_VBaseShape_Get_Round(void* _vayobase_shape, double &_dX, double &_dY, double &_dia);
    int vSDK_VBaseShape_Get_Round(void* Vayobaseshape, double &dX, double &dY, double &dia);

    // VSDK_EXPORT int vSDK_VBaseShape_Get_Rectangle(void* _vayobase_shape, double &_dX, double &_dY, double &_dWidth, double &_dHeight);
    int vSDK_VBaseShape_Get_Rectangle(void* Vayobaseshape, double &dX, double &dY, double &dWidth, double &dHeight);

    // VSDK_EXPORT int vSDK_VBaseShape_Get_Line(void* _vayobase_shape, double &_dFromX, double &_dFromY, double &_dToX, double &_dToY, double &_dLineWidth);
    int vSDK_VBaseShape_Get_Line(void* Vayobaseshape, double &dFromX, double &dFromY, double &dToX, double &dToY, double &dLineWidth);

    // VSDK_EXPORT int vSDK_VBaseShape_Get_Arc(void* _vayobase_shape, double &_dX, double &_dY, double &_radius, double &_angle_start, double &_angle_Rot, double &_dLineWidth);
    int vSDK_VBaseShape_Get_Arc(void* Vayobaseshape, double &dX, double &dY, double &radius, double &anglestart, double &angleRot, double &dLineWidth);

 //vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
    // VSDK_EXPORT int vSDK_VBaseShape_Get_Polygon(void* _vayobase_shape, ArcOrPoints* &_ArcOrPoints, int &_iArcPoint_Count);
    int vSDK_VBaseShape_Get_Polygon(void* Vayobaseshape, void* &ArcOrPoints, int &iArcPointCount);

 //-----------------------------------------------------------------------
 //MachinePD中的元件
 //const char* _cPartName对应CAD读入的元件名
 //const int _iPartID对应CAD读入的元件编号
    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Add_Part(void* _MACHINEPD_Datas, const char* _cPartName, const int _iPartID, void* &_PDPart_Data);
    int vSDK_SMT_MACHINEPD_Add_Part(void* MACHINEPDDatas, const char* CPartName, const int IPartID, void* &PDPartData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartCount(void* _MACHINEPD_Datas, int &_iPartCount);
    int vSDK_SMT_MACHINEPD_Get_PartCount(void* MACHINEPDDatas, int &iPartCount);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartByIndex(void* _MACHINEPD_Datas, const int _iPartIndex, void* &_PDPart_Data);
    int vSDK_SMT_MACHINEPD_Get_PartByIndex(void* MACHINEPDDatas, const int IPartIndex, void* &PDPartData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_Get_PartByName(void* _MACHINEPD_Datas, const char* _cPartName, void* &_PDPart_Data);
    int vSDK_SMT_MACHINEPD_Get_PartByName(void* MACHINEPDDatas, const char* CPartName, void* &PDPartData);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex(void* _PDPart_Data, const int _iPDShapeIndex);
    int vSDK_SMT_MACHINEPD_PartData_Set_PDShapeIndex(void* PDPartData, const int IPDShapeIndex);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Set_Offset(void* _PDPart_Data, const double _dOffsetX, const double _dOffsetY, const double _dOffsetAngle);
    int vSDK_SMT_MACHINEPD_PartData_Set_Offset(void* PDPartData, const double DOffsetX, const double DOffsetY, const double DOffsetAngle);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex(void* _PDPart_Data, int &_iPDShapeIndex);
    int vSDK_SMT_MACHINEPD_PartData_Get_PDShapeIndex(void* PDPartData, int &iPDShapeIndex);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_Get_Offset(void* _PDPart_Data, double &_dOffsetX, double &_dOffsetY, double &_dOffsetAngle);
    int vSDK_SMT_MACHINEPD_PartData_Get_Offset(void* PDPartData, double &dOffsetX, double &dOffsetY, double &dOffsetAngle);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_AddProperty(void* _PDPart_Data, const char* ckey, const char* cvalue);
    int vSDK_SMT_MACHINEPD_PartData_AddProperty(void* PDPartData, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_SMT_MACHINEPD_PartData_FindPropertyVal(void* _PDPart_Data, const char* ckey, char* &cvalue);
    int vSDK_SMT_MACHINEPD_PartData_FindPropertyVal(void* PDPartData, const char* Ckey, char* &cvalue);

//----original file----vsdk_symbol.h
 //设置Symbol的SymbolName
    // VSDK_EXPORT int vSDK_Symbol_SetSymbolName(Symbol _Symbol, const char* _SymbolName);
    int vSDK_Symbol_SetSymbolName(void* Symbol, const char* SymbolName);

 //获取Symbol的SymbolName
    // VSDK_EXPORT int vSDK_Symbol_GetSymbolName(Symbol _Symbol, char* &_SymbolName);
    int vSDK_Symbol_GetSymbolName(void* Symbol, char* &SymbolName);

    // VSDK_EXPORT int vSDK_Symbol_SetSymbolID(Symbol _Symbol, const int _SymbolID);
    int vSDK_Symbol_SetSymbolID(void* Symbol, const int SymbolID);

    // VSDK_EXPORT int vSDK_Symbol_GetSymbolID(Symbol _Symbol, int &_SymbolID);
    int vSDK_Symbol_GetSymbolID(void* Symbol, int &SymbolID);

    // VSDK_EXPORT int vSDK_Symbol_AddProperty(Symbol _Symbol, const char* ckey, const char* cvalue);
    int vSDK_Symbol_AddProperty(void* Symbol, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Symbol_FindPropertyVal(Symbol _Symbol, const char* ckey, char* &cvalue);
    int vSDK_Symbol_FindPropertyVal(void* Symbol, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Symbol_AddShape(VSDK_SHAPE_LIB::Shape* _Shape, const double _XOrigin, const double _YOrigin, const int _Mirror, const double _Angle, const double _XOffset, const double _YOffset, Symbol &_Symbol);
    int vSDK_Symbol_AddShape(void* Shape, const double XOrigin, const double YOrigin, const int Mirror, const double Angle, const double XOffset, const double YOffset, void* &Symbol);

    // VSDK_EXPORT int vSDK_Symbol_GetShapeCount(Symbol _Symbol, int &_ShapeCount);
    int vSDK_Symbol_GetShapeCount(void* Symbol, int &ShapeCount);

    // VSDK_EXPORT int vSDK_Symbol_GetShapeByIndex(Symbol _Symbol, const int _Index, double &_XOrigin, double &_YOrigin, int &_Mirror, double &_Angle, double &_XOffset, double &_YOffset, VSDK_SHAPE_LIB::Shape* &_Shape);
    int vSDK_Symbol_GetShapeByIndex(void* Symbol, const int Index, double &XOrigin, double &YOrigin, int &Mirror, double &Angle, double &XOffset, double &YOffset, void* &Shape);

//----original file----vsdk_texttolines.h
    // VSDK_EXPORT int vSDK_Text_GetLineFromBGI(char* ch,char* fontname,double fonthight,double x0,double y0,double angle_deg,double xk,double yk,double* &ps,int &pointcount);
    int vSDK_Text_GetLineFromBGI(char* Ch, char* Fontname, double Fonthight, double X0, double Y0, double Angledeg, double Xk, double Yk, double* &ps, int &pointcount);

 //Cadence使用，double xk,double yk为x,y镜像
    // VSDK_EXPORT int vSDK_Text_GetLineFromVFPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double fontWidth,double fontSpace, double* &ps,int &pointcount);
    int vSDK_Text_GetLineFromVFPS(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double FontWidth, double FontSpace, double* &ps, int &pointcount);

    // VSDK_EXPORT int vSDK_Text_GetLineFromADPS(char* ch,double x0,double y0,double angle_deg,int align,double xk,double yk,double fontHeight,double* &ps,int &pointcount);
    int vSDK_Text_GetLineFromADPS(char* Ch, double X0, double Y0, double Angledeg, int Align, double Xk, double Yk, double FontHeight, double* &ps, int &pointcount);

//----original file----vsdk_via.h
//Via相关
    // VSDK_EXPORT int vSDK_Via_SetNetID(Via _Via, const int _NetID);
    int vSDK_Via_SetNetID(void* Via, const int NetID);

    // VSDK_EXPORT int vSDK_Via_GetNetID(Via _Via, int &_NetID);
    int vSDK_Via_GetNetID(void* Via, int &NetID);

    // VSDK_EXPORT int vSDK_Via_SetViaPos(Via _Via, const double _ViaPosX, const double _ViaPosY);
    int vSDK_Via_SetViaPos(void* Via, const double ViaPosX, const double ViaPosY);

    // VSDK_EXPORT int vSDK_Via_GetViaPos(Via _Via, double &_ViaPosX, double &_ViaPosY);
    int vSDK_Via_GetViaPos(void* Via, double &ViaPosX, double &ViaPosY);

    // VSDK_EXPORT int vSDK_Via_SetViaMirror(Via _Via, const int _Mirror);
    int vSDK_Via_SetViaMirror(void* Via, const int Mirror);

    // VSDK_EXPORT int vSDK_Via_GetViaMirror(Via _Via, int &_Mirror);
    int vSDK_Via_GetViaMirror(void* Via, int &Mirror);

    // VSDK_EXPORT int vSDK_Via_SetViaSide(Via _Via, const int _ViaSide);
    int vSDK_Via_SetViaSide(void* Via, const int ViaSide);

    // VSDK_EXPORT int vSDK_Via_GetViaSide(Via _Via, int &_ViaSide);
    int vSDK_Via_GetViaSide(void* Via, int &ViaSide);

    // VSDK_EXPORT int vSDK_Via_SetViaAngle(Via _Via, const double _ViaAngle);
    int vSDK_Via_SetViaAngle(void* Via, const double ViaAngle);

    // VSDK_EXPORT int vSDK_Via_GetViaAngle(Via _Via, double &_ViaAngle);
    int vSDK_Via_GetViaAngle(void* Via, double &ViaAngle);

    // VSDK_EXPORT int vSDK_Via_SetTestPointSide(Via _Via, const int _TestPointSide);
    int vSDK_Via_SetTestPointSide(void* Via, const int TestPointSide);

    // VSDK_EXPORT int vSDK_Via_GetTestPointSide(Via _Via, int &_TestPointSide);
    int vSDK_Via_GetTestPointSide(void* Via, int &TestPointSide);

    // VSDK_EXPORT int vSDK_Via_SetPadName(Via _Via, const char* PadName);
    int vSDK_Via_SetPadName(void* Via, const char* PadName);

    // VSDK_EXPORT int vSDK_Via_GetPadName(Via _Via, char* &PadName);
    int vSDK_Via_GetPadName(void* Via, char* &PadName);

    // VSDK_EXPORT int vSDK_Via_SetPadGroupID(Via _Via, const int PadGroupID);
    int vSDK_Via_SetPadGroupID(void* Via, const int PadGroupID);

    // VSDK_EXPORT int vSDK_Via_GetPadGroupID(Via _Via, int &PadGroupID);
    int vSDK_Via_GetPadGroupID(void* Via, int &PadGroupID);

    // VSDK_EXPORT int vSDK_Via_AddProperty(Via _Via, const char* ckey, const char* cvalue);
    int vSDK_Via_AddProperty(void* Via, const char* Ckey, const char* Cvalue);

    // VSDK_EXPORT int vSDK_Via_FindPropertyVal(Via _Via, const char* ckey, char* &cvalue);
    int vSDK_Via_FindPropertyVal(void* Via, const char* Ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Via_GetPropertyCount(Via _Via, int &_PropertyCount);
    int vSDK_Via_GetPropertyCount(void* Via, int &PropertyCount);

    // VSDK_EXPORT int vSDK_Via_GetPropertyByIndex(Via _Via, int Index, char* &ckey, char* &cvalue);
    int vSDK_Via_GetPropertyByIndex(void* Via, int Index, char* &ckey, char* &cvalue);

    // VSDK_EXPORT int vSDK_Via_GetViaData(Via _Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide);
    int vSDK_Via_GetViaData(void* Via, int &NetID, int &PadGroupID, char* &PadName, double &ViaPosX, double &ViaPosY, double &ViaAngle, int &Mirror, int &ViaSide, int &TestPointSide);

//----original file----vsdk_vshape.h
//所有的基础单位都是mm
//注意_ArcOrPoints与_ArcOrPoint是不同的
    // VSDK_EXPORT int vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByCircle(double X, double Y, double Diameter, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByRectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled, void* &Shape);

 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
    // VSDK_EXPORT int vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByLine(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByArc(double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByArcThreeDrop(double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_CreateArcOrPoints(ArcOrPoints* &_ArcOrPoints);
    int vSDK_Shape_CreateArcOrPoints(void* &ArcOrPoints);

    // VSDK_EXPORT int vSDK_Shape_DestroyArcOrPoints(ArcOrPoints* _ArcOrPoints);
    int vSDK_Shape_DestroyArcOrPoints(void* ArcOrPoints);

    // VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArc(ArcOrPoints* _ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);
    int vSDK_Shape_AddArcOrPointByArc(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);

    // VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArcThreeDrop(ArcOrPoints* _ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count);
    int vSDK_Shape_AddArcOrPointByArcThreeDrop(void* ArcOrPoints, double StartX, double StartY, double ArcPointX, double ArcPointY, double EndX, double EndY, int &Count);

    // VSDK_EXPORT int vSDK_Shape_AddArcOrPoint(ArcOrPoints* _ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count);
    int vSDK_Shape_AddArcOrPoint(void* ArcOrPoints, double ArcOrPointX, double ArcOrPointY, double ArcRadius, double ArcStartAngle, double ArcAngleRotate, int &Count);

    // VSDK_EXPORT int vSDK_Shape_GetArcOrPointCount(ArcOrPoints* _ArcOrPoints, int &Count);
    int vSDK_Shape_GetArcOrPointCount(void* ArcOrPoints, int &Count);

 //VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, int Index, ArcOrPoint &_ArcOrPoint);
    // VSDK_EXPORT int vSDK_Shape_GetArcOrPointByIndex(ArcOrPoints* _ArcOrPoints, const int _Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
    int vSDK_Shape_GetArcOrPointByIndex(void* ArcOrPoints, const int Index, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);

    // VSDK_EXPORT int vSDK_Shape_CreateShapeByPolygon(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByPolygon(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_CreateShapeByContinuousLine(ArcOrPoints* _ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double _Width, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByContinuousLine(void* ArcOrPoints, int Count, bool PositiveNegative, bool Filled, const double Width, void* &Shape);

 //VSDK_EXPORT int vSDK_Shape_AddArcOrPoint2(ArcOrPoints* _ArcOrPoints, ArcOrPoint _ArcOrPoint, const int _iCount);
 //void* _Points,三角形3个顶点坐标,vSDK_Shape_CreatePoints
 //三角形,现仅仅用于参数设置，极性标志图形
    // VSDK_EXPORT int vSDK_Shape_CreateShapeByTriangle(void* _Points, int Count, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByTriangle(void* Points, int Count, bool PositiveNegative, bool Filled, void* &Shape);

 //十字线,现仅仅用于参数设置，极性标志图形
    // VSDK_EXPORT int vSDK_Shape_CreateShapeByCross(double _dx, double _dy, double _dSize, double _dLinewidth, bool PositiveNegative, bool Filled, Shape* &_Shape);
    int vSDK_Shape_CreateShapeByCross(double Dx, double Dy, double DSize, double DLinewidth, bool PositiveNegative, bool Filled, void* &Shape);

    // VSDK_EXPORT int vSDK_Shape_DestroyShape(Shape* _Shape);
    int vSDK_Shape_DestroyShape(void* Shape);

 //----------------------------------------------------------
 //ArcOrPoints* &_ArcOrPoints使用完需使用vSDK_Shape_DestroyArcOrPoint释放
 //菱形
    // VSDK_EXPORT int vSDK_GetArcOrPointsByDiamond(double _dWidth, double _dHeight, ArcOrPoints* &_ArcOrPoints);
    int vSDK_GetArcOrPointsByDiamond(double DWidth, double DHeight, void* &ArcOrPoints);

 //切角矩形
    // VSDK_EXPORT int vSDK_GetArcOrPointsByRectCham(double _dWidth, double _dHeight, double _dChamfer, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
    int vSDK_GetArcOrPointsByRectCham(double DWidth, double DHeight, double DChamfer, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints);

 //圆角矩形
    // VSDK_EXPORT int vSDK_GetArcOrPointsByRectRound(double _dWidth, double _dHeight, double _dRadius, bool _UpperRight, bool _UpperLeft, bool _LowerLeft, bool _LowerRight, ArcOrPoints* &_ArcOrPoints);
    int vSDK_GetArcOrPointsByRectRound(double DWidth, double DHeight, double DRadius, bool UpperRight, bool UpperLeft, bool LowerLeft, bool LowerRight, void* &ArcOrPoints);

 //六边形
    // VSDK_EXPORT int vSDK_GetArcOrPointsByHexagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
    int vSDK_GetArcOrPointsByHexagon(double DLength, void* &ArcOrPoints);

 //八边形
    // VSDK_EXPORT int vSDK_GetArcOrPointsByOctagon(double _dLength, ArcOrPoints* &_ArcOrPoints);
    int vSDK_GetArcOrPointsByOctagon(double DLength, void* &ArcOrPoints);

 //----------------------------------------------------------
 //"Circle","Rectangle","Line","ContinuousLine","Arc","Polygon"
    // VSDK_EXPORT int vSDK_Shape_GetShapeType(Shape* _Shape, char* &_ShapeType);
    int vSDK_Shape_GetShapeType(void* Shape, char* &ShapeType);

    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByCircle(Shape* _Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByCircle(void* Shape, double &X, double &Y, double &Diameter, bool &PositiveNegative, bool &Filled);

    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByRectangle(Shape* _Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByRectangle(void* Shape, double &CenterX, double &CenterY, double &Length, double &Width, bool &PositiveNegative, bool &Filled);

    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByLine(Shape* _Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByLine(void* Shape, double &StartX, double &StartY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByContinuousLine(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    // VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByContinuousLine(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetArcOrPointsByContinuousLine(void* Shape, void* &ArcOrPoints, int &Count, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);

 //圆弧起始弧度：StartAngle,起始角度除以180.0乘以PI
 //圆弧旋转弧度：AngleRotate,旋转角度除以180.0乘以PI，正值代表逆时针，负值代表顺时针
    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByArc(Shape* _Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByArc(void* Shape, double &CenterX, double &CenterY, double &Radius, double &StartAngle, double &AngleRotate, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);

    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByArcThreeDrop(Shape* _Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByArcThreeDrop(void* Shape, double &StartX, double &StartY, double &ArcPointX, double &ArcPointY, double &EndX, double &EndY, double &LineLength, double &LineWidth, bool &isRectangle, bool &PositiveNegative, bool &Filled);

 //VSDK_EXPORT int vSDK_Shape_GetShapeDataByPolygon(Shape* _Shape, // ArcOrPoint &_ArcOrPoint, int &Count, bool &PositiveNegative, bool &Filled);
    // VSDK_EXPORT int vSDK_Shape_GetArcOrPointsByPolygon(Shape* _Shape, ArcOrPoints* &_ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetArcOrPointsByPolygon(void* Shape, void* &ArcOrPoints, int &Count, bool &PositiveNegative, bool &Filled);

 //与vSDK_Shape_GetArcOrPointByIndex相似
 //VSDK_EXPORT int vSDK_Shape_GetArcOrPoint(ArcOrPoint _ArcOrPoint, const int PointIndex, // double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
 //void* &_Points,三角形3个顶点坐标,vSDK_Shape_CreatePoints
    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByTriangle(Shape* _Shape, void* &_Points, int &Count, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByTriangle(void* Shape, void* &Points, int &Count, bool &PositiveNegative, bool &Filled);

    // VSDK_EXPORT int vSDK_Shape_GetShapeDataByCross(Shape* _Shape, double &_dX, double &_dY, double &_dSize, double &LineWidth, bool &PositiveNegative, bool &Filled);
    int vSDK_Shape_GetShapeDataByCross(void* Shape, double &dX, double &dY, double &dSize, double &LineWidth, bool &PositiveNegative, bool &Filled);

 //创建线段点集合
    // VSDK_EXPORT int vSDK_Shape_CreatePoints(void* &_Points);
    int vSDK_Shape_CreatePoints(void* &Points);

 //销毁线段点集合
    // VSDK_EXPORT int vSDK_Shape_DestroyPoints(void* _Points);
    int vSDK_Shape_DestroyPoints(void* Points);

 //加点坐标
    // VSDK_EXPORT int vSDK_Shape_SetPointsData(void* _Points, double _dX, double _dY);
    int vSDK_Shape_SetPointsData(void* Points, double DX, double DY);

    // VSDK_EXPORT int vSDK_Shape_GetPointsCount(void* _Points, int &_PointsCount);
    int vSDK_Shape_GetPointsCount(void* Points, int &PointsCount);

    // VSDK_EXPORT int vSDK_Shape_GetPointByIndex(void* _Points, const int _iIndex, double &_dX, double &_dY);
    int vSDK_Shape_GetPointByIndex(void* Points, const int IIndex, double &dX, double &dY);

 //连续线（含圆弧），多边形（含圆弧）转线段
    // VSDK_EXPORT int vSDK_ContinuousLineOrPolygon_To_Points(Shape* _Shape, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
    int vSDK_ContinuousLineOrPolygon_To_Points(void* Shape, const double Degreeofaccuracy, void* Points, int &PointsCount);

 //圆弧转线段
 //ArcOrPoints* _ArcOrPoints, 带圆弧的连续结点; const int _iCount, 结点个数；
 //const double _degree_of_accuracy精度，一般圆弧只拆分360份
 //void* _Points, 拆分的结点; int &_PointsCount, 拆分的结点个数
    // VSDK_EXPORT int vSDK_ArcOrPoints_To_Points(ArcOrPoints* _ArcOrPoints, const int _iCount, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
    int vSDK_ArcOrPoints_To_Points(void* ArcOrPoints, const int ICount, const double Degreeofaccuracy, void* Points, int &PointsCount);

 //--------
 //vSDK_Shape_GetShapeDataByContinuousLine，vSDK_Shape_GetShapeDataByPolygon获取的 ArcOrPoint &_ArcOrPoint, int &Count
 //注意ArcOrPoints与ArcOrPoint是不同的
 //VSDK_EXPORT int vSDK_ContinuousArcOrPoint_To_Points(ArcOrPoint _ArcOrPoint, const int _iCount, const double _degree_of_accuracy, void* _Points, int &_PointsCount);
 //获取Shape的BOX值
    // VSDK_EXPORT int vSDK_Shape_GetShapeBox(Shape* _Shape, double &_MinX, double &_MinY, double &_MaxX, double &_MaxY);
    int vSDK_Shape_GetShapeBox(void* Shape, double &MinX, double &MinY, double &MaxX, double &MaxY);

 //获取Shape的面积
    // VSDK_EXPORT int vSDK_Shape_GetShapeArea(Shape* _Shape, double &_Area);
    int vSDK_Shape_GetShapeArea(void* Shape, double &Area);

 //Shape的变化函数
 //_iMirror:镜像，1:相对X轴镜像（上下），2:相对Y轴镜像（左右）
 //_dAngle_Rot:旋转角度
 //double _dOffsetX, double _dOffsetY:X,Y偏移
    // VSDK_EXPORT int vSDK_Shape_Transform(Shape* _Shape, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, Shape* &_tf_Shape);
    int vSDK_Shape_Transform(void* Shape, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, void* &tfShape);

 //单点变换,double &_dX, double &_dY：需变换的坐标值，变换后的坐标值
    // VSDK_EXPORT int vSDK_Point_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double &_dNewX, double &_dNewY);
    int vSDK_Point_Transform(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double &dNewX, double &dNewY);

 //double _dX, double _dY //圆弧中心坐标
 //double _angle_start; //圆弧结点起始弧度;
 //double _angle_Rot; //圆弧旋转弧度（正值：逆时针;负值：顺时针）;
 //double _radius; //圆弧半径
    // VSDK_EXPORT int vSDK_ArcPoint_Transform(const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY, double _dX, double _dY, double _angle_start, double _angle_Rot, double _radius, double &_dNewX, double &_dNewY, double &_New_angle_start, double &_New_angle_Rot);
    int vSDK_ArcPoint_Transform(const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY, double DX, double DY, double Anglestart, double AngleRot, double Radius, double &dNewX, double &dNewY, double &Newanglestart, double &NewangleRot);

    // VSDK_EXPORT int vSDK_Points_Transform(void* _Points, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
    int vSDK_Points_Transform(void* Points, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);

    // VSDK_EXPORT int vSDK_ArcPoints_Transform(ArcOrPoints* _ArcOrPoints, const int _iCount, const int _iMirror, double _dAngle_Rot, double _dOffsetX, double _dOffsetY);
    int vSDK_ArcPoints_Transform(void* ArcOrPoints, const int ICount, const int IMirror, double DAngleRot, double DOffsetX, double DOffsetY);

    // VSDK_EXPORT int vSDK_CheckPointsIsRect(void* _Points, const int _iCount, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
    int vSDK_CheckPointsIsRect(void* Points, const int ICount, bool &IsRect, double &cx, double &cy, double &Length, double &Width);

    // VSDK_EXPORT int vSDK_Shape_CheckShapeIsRect(Shape* _Shape, bool &_IsRect, double &_cx, double &_cy, double &_Length, double &_Width);
    int vSDK_Shape_CheckShapeIsRect(void* Shape, bool &IsRect, double &cx, double &cy, double &Length, double &Width);

 //线转连续的轮廓化点
 //isRectangle:false,为圆头线段，double LineLength（矩形线头用）, double LineWidth赋相同值
    // VSDK_EXPORT int vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool isRectangle, void* _Points, int &_iCount);
    int vSDK_LineToContinuousPoints(double StartX, double StartY, double EndX, double EndY, double LineLength, double LineWidth, bool IsRectangle, void* Points, int &iCount);

//----original file----vsdkdisplay.h
    //设置获取显示对象回调函数
    //VSDK_EXPORT int vSDK_Display_DisplayObjectCallBack(void *pDisplayObjectCallBack);
    int vSDK_Display_DisplayObjectCallBack(void *pDisplayObjectCallBack);

    //设置起点显示状态
    //VSDK_EXPORT int vSDK_Display_SetOrign(bool bIsDisplayIn);
    int vSDK_Display_SetOrign(bool BIsDisplayIn);

    //获取起点显示状态
    //VSDK_EXPORT int vSDK_Display_GetOrign(bool *pbIsDisplayout);
    int vSDK_Display_GetOrign(bool *pbIsDisplayout);

    //设置起点大小
    //VSDK_EXPORT int vSDK_Display_SetOriginSize(int nValueIn);
    int vSDK_Display_SetOriginSize(int NValueIn);

    //获取起点大小
    //VSDK_EXPORT int vSDK_Display_GetOriginSize(int *pnValueIn);
    int vSDK_Display_GetOriginSize(int *pnValueIn);

    //设置起点颜色
    //VSDK_EXPORT int vSDK_Display_SetOriginColor(TAG_COLOR tagColorIn);
    int vSDK_Display_SetOriginColor(TAG_COLOR TagColorIn);

    //获取起点颜色
    //VSDK_EXPORT int vSDK_Display_GetOriginColor(PTAG_COLOR ptagColorOut);
    int vSDK_Display_GetOriginColor(void* PtagColorOut);

    //设置光标大小
    //VSDK_EXPORT int vSDK_Display_SetCurrorSize(int nValueIn);
    int vSDK_Display_SetCurrorSize(int NValueIn);

    //获取光标大小
    //VSDK_EXPORT int vSDK_Display_GetCurrorSize(int *pnValueIn);
    int vSDK_Display_GetCurrorSize(int *pnValueIn);

    //设置光标颜色
    //VSDK_EXPORT int vSDK_Display_SetCurrorColor(TAG_COLOR tagColorIn);
    int vSDK_Display_SetCurrorColor(TAG_COLOR TagColorIn);

    //获取光标颜色
    //VSDK_EXPORT int vSDK_Display_GetCurrorColor(PTAG_COLOR ptagColorOut);
    int vSDK_Display_GetCurrorColor(void* PtagColorOut);

    //0# 元件ID 元件引脚数量， 元件引脚ID 1# 主体颜色，和显示状态 2# 外框颜色，和显示状态 3# 元件名称颜色，和显示状态 4# 极性颜色，和显示状态 5# 引脚颜色，和显示状态 6# 引脚名称颜色，和显示状态 7# 第一脚颜色，和显示状态 8# 引脚孔，和显示状态
    //VSDK_EXPORT int vSDK_Display_Highlight2Parts(int nPartCountIn, int *aryPartIdsIn, TAG_COLOR tagBodyColorIn, bool bIsBodyDisplayIn, TAG_COLOR tagOutlineColorIn, bool bIsOutlineDisplayIn, TAG_COLOR tagPartTextColorIn, bool bIsPartTextDisplayIn, TAG_COLOR tagPolarityColor, bool bIsPolarityDisplayIn, TAG_COLOR tagPinColorIn, bool bIsPinDisplay, TAG_COLOR tagPinTextColorIn, bool bIsTextDisplayIn, TAG_COLOR tagFirstPinColorIn, bool bIsFirstPinDisplayIn, TAG_COLOR tagPinDrillColorIn, bool bIsPinDrillDisplayIn);
    int vSDK_Display_Highlight2Parts(int NPartCountIn, int *aryPartIdsIn, TAG_COLOR TagBodyColorIn, bool BIsBodyDisplayIn, TAG_COLOR TagOutlineColorIn, bool BIsOutlineDisplayIn, TAG_COLOR TagPartTextColorIn, bool BIsPartTextDisplayIn, TAG_COLOR TagPolarityColor, bool BIsPolarityDisplayIn, TAG_COLOR TagPinColorIn, bool BIsPinDisplay, TAG_COLOR TagPinTextColorIn, bool BIsTextDisplayIn, TAG_COLOR TagFirstPinColorIn, bool BIsFirstPinDisplayIn, TAG_COLOR TagPinDrillColorIn, bool BIsPinDrillDisplayIn);

    //VSDK_EXPORT int vSDK_Display_UnHighlight2Parts();
    int vSDK_Display_UnHighlight2Parts();

    //0# 1# 通过拼接信息查询到元件 元件.引脚
    //VSDK_EXPORT int vSDK_Display_Highlight2PinsByFind(int nLayerIdIn, char *pcPartPinIdIn,TAG_COLOR tagPinColorIn);
    int vSDK_Display_Highlight2PinsByFind(int NLayerIdIn, char *pcPartPinIdIn, TAG_COLOR TagPinColorIn);

    //VSDK_EXPORT int vSDK_Display_Highlight2Pins(int nLayerIdIn, int nPartIdIn, int nHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR tagPartPinColorIn);
    int vSDK_Display_Highlight2Pins(int NLayerIdIn, int NPartIdIn, int NHightPartPinIdCountIn, int *aryPartPinIdsIn, TAG_COLOR TagPartPinColorIn);

    //VSDK_EXPORT int vSDK_Display_UnHighlight2Pins();
    int vSDK_Display_UnHighlight2Pins();

    //0# 1# 高亮网络数量，信号网络ID 2# 高亮颜色
    //VSDK_EXPORT int vSDK_Display_Highlight2Signals(int nLayerIdIn, int nNetIdCountIn, int *aryNetIds, TAG_COLOR tagNetColorIn);
    int vSDK_Display_Highlight2Signals(int NLayerIdIn, int NNetIdCountIn, int *aryNetIds, TAG_COLOR TagNetColorIn);

    //VSDK_EXPORT int vSDK_Display_UnHighlight2Signals();
    int vSDK_Display_UnHighlight2Signals();

    //0# 层ID 1# 高亮特征数量 2# 3# 高亮特征下标，和颜色
    //VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectIndex(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
    int vSDK_Display_Highlight2FeaturesByObjectIndex(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn);

    //VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectId(int nLayerIdIn, int nFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR tagNetColorIn);
    int vSDK_Display_Highlight2FeaturesByObjectId(int NLayerIdIn, int NFeatureIndexCountIn, int *aryFeatureIndexs, TAG_COLOR TagNetColorIn);

    //VSDK_EXPORT int vSDK_Display_UnHighlight2Features();
    int vSDK_Display_UnHighlight2Features();

    //跳转到（板子物理坐标，非屏幕坐标）
    //VSDK_EXPORT int vSDK_Display_Goto(double dblPointionXIn, double dblPointYIn);
    int vSDK_Display_Goto(double DblPointionXIn, double DblPointYIn);

    //刷新绘制
    //VSDK_EXPORT int vSDK_Display_Refresh();
    int vSDK_Display_Refresh();

    //设置层显示状态
    //VSDK_EXPORT int vSDK_Display_SetLayer(int nLayerIdIn, bool bIsDisplayIn);
    int vSDK_Display_SetLayer(int NLayerIdIn, bool BIsDisplayIn);

    //VSDK_EXPORT int vSDK_Display_ReloadLayer(int nLayerIdIn, bool bIsDisplayIn);
    int vSDK_Display_ReloadLayer(int NLayerIdIn, bool BIsDisplayIn);

    //获取层显示状态
    //VSDK_EXPORT int vSDK_Display_GetLayer(int nLayerIdIn, bool *pbIsDisplayOut);
    int vSDK_Display_GetLayer(int NLayerIdIn, bool *pbIsDisplayOut);

    //0# 设置层配置颜色 1# 2#
    //VSDK_EXPORT int vSDK_Display_SetLayerColor(int nLayerIdIn, TAG_COLOR tagLineColorIn, TAG_COLOR tagPadColorIn, TAG_COLOR tagPolygonColorIn);
    int vSDK_Display_SetLayerColor(int NLayerIdIn, TAG_COLOR TagLineColorIn, TAG_COLOR TagPadColorIn, TAG_COLOR TagPolygonColorIn);

    //VSDK_EXPORT int vSDK_Display_GetLayerColor(int nLayerIdIn, PTAG_COLOR tagLineColorOut, PTAG_COLOR tagPadColorOut, PTAG_COLOR tagPolygonColorOut);
    int vSDK_Display_GetLayerColor(int NLayerIdIn, void* TagLineColorOut, void* TagPadColorOut, void* TagPolygonColorOut);

    //VSDK_EXPORT int vSDK_Display_SetUnit(int nUnitTypeIn);
    int vSDK_Display_SetUnit(int NUnitTypeIn);

    //获取单位类型 1mm 2mil 3inch
    //VSDK_EXPORT int vSDK_Display_GetUnit(int *pnUnitTypeOut);
    int vSDK_Display_GetUnit(int *pnUnitTypeOut);

    //放大
    //VSDK_EXPORT int vSDK_Display_ZoomIn();
    int vSDK_Display_ZoomIn();

    //缩小
    //VSDK_EXPORT int vSDK_Display_ZoomOut();
    int vSDK_Display_ZoomOut();

    //0# 框选显示 左下角，右上角坐标 1#
    //VSDK_EXPORT int vSDK_Display_ZoomWindows(double dblLeftDownXIn, double dblLeftDownYIn, double dblRightUpXIn, double dblRightUpYIn);
    int vSDK_Display_ZoomWindows(double DblLeftDownXIn, double DblLeftDownYIn, double DblRightUpXIn, double DblRightUpYIn);

    //VSDK_EXPORT int vSDK_Display_ZoomHome();
    int vSDK_Display_ZoomHome();

    //设置角度 1:0 2:90 3:180 4:270
    //VSDK_EXPORT int vSDK_Display_SetAngle(int nAngleTypeIn);
    int vSDK_Display_SetAngle(int NAngleTypeIn);

    //获取角度 1:0 2:90 3:180 4:270
    //VSDK_EXPORT int vSDK_Display_GetAngle(int *pnAngleTypeOut);
    int vSDK_Display_GetAngle(int *pnAngleTypeOut);

    //设置正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
    //VSDK_EXPORT int vSDK_Display_SetSide(int nSideIn);
    int vSDK_Display_SetSide(int NSideIn);

    //获取正反面nSideIn：1:top 2:bottom 3:top touch 4:bottom touch
    //VSDK_EXPORT int vSDK_Display_GetSide(int *pnSideout);
    int vSDK_Display_GetSide(int *pnSideout);

    //设置元件显示状态 false:不显示 true:显示
    //VSDK_EXPORT int vSDK_Display_SetPartDisplay(bool bIsDisplayIn);
    int vSDK_Display_SetPartDisplay(bool BIsDisplayIn);

    //获取元件显示状态 false:不显示 true:显示
    //VSDK_EXPORT int vSDK_Display_GetPartDisplay(bool *pbIsDisplayOut);
    int vSDK_Display_GetPartDisplay(bool *pbIsDisplayOut);

    //0# 测距 起始点，结束点 1#
    //VSDK_EXPORT int vSDK_Display_Measure(double dblStartXIn, double dblStartYIn, double dblEndXIn, double dblEndYIn);
    int vSDK_Display_Measure(double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn);

    //VSDK_EXPORT int vSDK_Display_SetObjectMode(int nObjectModeIn);
    int vSDK_Display_SetObjectMode(int NObjectModeIn);

    //获取绘制模式
    //VSDK_EXPORT int vSDK_Display_GetObjectMode(int *pnObjectModeIn);
    int vSDK_Display_GetObjectMode(int *pnObjectModeIn);

    //设置选择模式
    //VSDK_EXPORT int vSDK_Display_SetSelectMode(int nSelectModeIn);
    int vSDK_Display_SetSelectMode(int NSelectModeIn);

    //获取绘制模式
    //VSDK_EXPORT int vSDK_Display_GetSelectMode(int *pnSelectModeIn);
    int vSDK_Display_GetSelectMode(int *pnSelectModeIn);

    //VSDK_EXPORT int vSKD_Display_GetDisplayObject(void **pDisplayObjectOut);
    int vSKD_Display_GetDisplayObject(void** PDisplayObjectOut);

    //元件选择集
    //VSDK_EXPORT int vSDK_Display_GetSelectPartObject(PTAG_SELECTED_BOARD_PARTS pSelectedPartsOut);
    int vSDK_Display_GetSelectPartObject(void* PSelectedPartsOut);

    //获取pin/via选择集
    //VSDK_EXPORT int vSDK_Display_GetSelectPartPinsObjects(PTAG_SELECTED_BOARD_PART_PIN pSelectedPartPinsOut);
    int vSDK_Display_GetSelectPartPinsObjects(void* PSelectedPartPinsOut);

    //获取信号选择集
    //VSDK_EXPORT int vSDK_Display_GetSelectSignalsObjects(PTAG_SELECTED_BOARD_SIGNALS pSelectedSignalsOut);
    int vSDK_Display_GetSelectSignalsObjects(void* PSelectedSignalsOut);

    //获取特征选择集
    //VSDK_EXPORT int vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES pSelectedFeaturesOut);
    int vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES PSelectedFeaturesOut);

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
    int vSDK_Display_SelectedPcbListBoardByIndex(int NIndexIn);

    //设置多选按钮状态
    //VSDK_EXPORT int vSDK_Display_SetMulipleShapeButtonStatus(int nMulipleShapeIn);
    int vSDK_Display_SetMulipleShapeButtonStatus(int NMulipleShapeIn);

    //设置多边形按钮状态
    //VSDK_EXPORT int vSDK_Display_SetPolygonShapeButtonStatus(int nPolygonShapeButtonStatusIn);
    int vSDK_Display_SetPolygonShapeButtonStatus(int NPolygonShapeButtonStatusIn);

    //设置焊盘按钮状态
    //VSDK_EXPORT int vSDK_Display_SetPadShapeButtonStatus(int nPadShapeButtonStatusIn);
    int vSDK_Display_SetPadShapeButtonStatus(int NPadShapeButtonStatusIn);

    //设置线按钮状态
    //VSDK_EXPORT int vSDK_Display_SetLineShapeButtonStatus(int nLineShapeButtonStatusIn);
    int vSDK_Display_SetLineShapeButtonStatus(int NLineShapeButtonStatusIn);

    //设置闪烁按钮状态
    //VSDK_EXPORT int vSDK_Display_SetFlashButtonStatus(int nFlashButtonStatusIn);
    int vSDK_Display_SetFlashButtonStatus(int NFlashButtonStatusIn);

    //设置测量按钮状态
    //VSDK_EXPORT int vSDK_Display_SetMeasureButtonStatus(int nMeasureButtonStatusIn);
    int vSDK_Display_SetMeasureButtonStatus(int NMeasureButtonStatusIn);

    //pvblist切换board 下标从0开始
    //VSDK_EXPORT int vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn,bool bIsShowIn);
    int vSDK_Display_AutoDisplayLayerByLayerName(char *playerNameIn, bool BIsShowIn);

    //设置元件配置
    //VSDK_EXPORT int vSDK_Display_PartSetting(PTAG_PART_SETTING pPartSettingIn);
    int vSDK_Display_PartSetting(void* PPartSettingIn);

    //设置回调：鼠标选择操作后通知设置的该回调函数
    //VSDK_EXPORT int vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn);
    int vSDK_Display_SetSelectedCallBack(void *pCallbackBySelectedIn);

//2024070901FH 新增 绘制自定义数据
    //停止绘制自定义图形/文字
    //VSDK_EXPORT int vSDK_Display_StopCustomPainter();
    int vSDK_Display_StopCustomPainter();

    //开始绘制自定义图形/文字
    //VSDK_EXPORT int vSDK_Display_StartCustomPainter();
    int vSDK_Display_StartCustomPainter();

    //0# std::vector<TAG_PREVIEWSHAPE_DATA> * 1# std::vector<PartDrawText> * 2# std::map<int, TAG_COLOR> int:DShapeGroup.pad_trace_polygon字段指定颜色类型 3# std::map<int, TAG_COLOR> int:PartDrawText.type字段指定颜色类型
    //VSDK_EXPORT int vSDK_Display_SetCustomPaintedDatas(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn);
    int vSDK_Display_SetCustomPaintedDatas(void *pVPaintedDatasIn, void *pMapPaintedDatasConfigIn, void *pVTextDatasIn, void *pMapTextDatasConfigIn);

//2024071801 设置预览图形
    //停止绘制自定义图形/文字
    //VSDK_EXPORT int vSDK_Display_StopPreviewPainter();
    int vSDK_Display_StopPreviewPainter();

    //开始绘制自定义图形/文字
    //VSDK_EXPORT int vSDK_Display_StartPreviewPainter();
    int vSDK_Display_StartPreviewPainter();

    //0# std::vector<DShapeGroup> *pvCustomPaintedShapeDatasIn 1# 绘制图形颜色 2# std::vector<PartDrawText> *pvCustomPaintedTextDatasIn 3# 绘制字体颜色 4# 5# 设置预览图形/图形配置/文字/文字配置 dblMouseflowPositionXIn、dblMouseflowPositionYIn 鼠标跟随的图形x、y坐标
    //VSDK_EXPORT int vSDK_Display_SetPreviewPaintedDatas(void *pVShpaePaintedDatasIn, TAG_COLOR tagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR tagTextPaintedColorIn, double dblMouseflowPositionXIn, double dblMouseflowPositionYIn);
    int vSDK_Display_SetPreviewPaintedDatas(void *pVShpaePaintedDatasIn, TAG_COLOR TagShapePaintedColorIn, void *pVTextDatasIn, TAG_COLOR TagTextPaintedColorIn, double DblMouseflowPositionXIn, double DblMouseflowPositionYIn);

    //VSDK_EXPORT int vSDK_Display_SetPreviewSelectedPositionCallBack(void *pFuncPreviewSelectedPositionCallBackIn);
    int vSDK_Display_SetPreviewSelectedPositionCallBack(void *pFuncPreviewSelectedPositionCallBackIn);

//2024072901 获取光标坐标
    //获取光标坐标
    //VSDK_EXPORT int vSDK_Display_GetCurrorPosition(double *dblPositionXOut, double *dblPositionYOut);
    int vSDK_Display_GetCurrorPosition(double *dblPositionXOut, double *dblPositionYOut);

//2024081501 更改获取选择集出参
//VSDK_EXPORT int vSDK_Display_GetSelectPartObject(PTAG_SELECTED_BOARD_PARTS pSelectedPartsOut);                  //元件选择集
//VSDK_EXPORT int vSDK_Display_GetSelectPartPinsObjects(PTAG_SELECTED_BOARD_PART_PIN pSelectedPartPinsOut);       //获取pin/via选择集
//VSDK_EXPORT int vSDK_Display_GetSelectSignalsObjects(PTAG_SELECTED_BOARD_SIGNALS pSelectedSignalsOut);          //获取信号选择集
//VSDK_EXPORT int vSDK_Display_GetSelectFeatureObjects(PTAG_SELECTED_BOARD_FEATURES pSelectedFeaturesOut);  //获取特征选择集
//2024082201 绘制层正反面
    //0# 1#
    //VSDK_EXPORT int vSDK_Display_GetLayerTopAndBottomPainted(int nLayerCountIn, int *paryLayerIdsIn, void *pFUNC_ResaveImageCallBackIn);
    int vSDK_Display_GetLayerTopAndBottomPainted(int NLayerCountIn, int *paryLayerIdsIn, void *pFUNCResaveImageCallBackIn);

    //0# 是否生效 fale清空绘制，true设置该次绘制 1# 测距 起始点，结束点 2#
    //VSDK_EXPORT int vSDK_Display_Set2PositionMeasure(bool bIsExecute, double dblStartXIn, double dblStartYIn, double dblEndXIn, double dblEndYIn);
    int vSDK_Display_Set2PositionMeasure(bool BIsExecute, double DblStartXIn, double DblStartYIn, double DblEndXIn, double DblEndYIn);

    //0# 批量设置层列表-显示状态 显示/取消 1# 板子和层信息
    //VSDK_EXPORT int vSDK_Display_SetLayersShowStatus(int nBoardCountIn, PTAG_BOARD_LAYER_SHOWSTATUS pAryLayerShowStatusIn);
    int vSDK_Display_SetLayersShowStatus(int NBoardCountIn, void* PAryLayerShowStatusIn);

    //VSDK_EXPORT int vSDK_Display_GetDrawWindowInfo(PTAG_DRAW_WINDOWINFO pTagDrawWindowInfoOut);
    int vSDK_Display_GetDrawWindowInfo(void* PTagDrawWindowInfoOut);

    //0# 输出层到PDF 1# 导出PDF数量 2# 导出PDF信息
    //VSDK_EXPORT int vSDK_Display_OutPutBoardLayersToPDF(const char *pExportPathIn, int nPDFGroupsCountIn, PTAG_PDF_GOURPINFO pAryPDFGroupDatasIn);
    int vSDK_Display_OutPutBoardLayersToPDF(const char *pExportPathIn, int NPDFGroupsCountIn, void* PAryPDFGroupDatasIn);

    //VSDK_EXPORT int vSDK_Display_MergePDFFiles(int nPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn);
    int vSDK_Display_MergePDFFiles(int NPDFFileCountsIn, char ** pAryStrPDFFilePathsIn, char *pstrMergePDFFilePathIn);

    //板子和层信息
    //VSDK_EXPORT int vSDK_Display_ReloadLayersAndSetStatus(PTAG_BOARD_LAYER_SHOWSTATUS pAryLayerShowStatusIn);
    int vSDK_Display_ReloadLayersAndSetStatus(void* PAryLayerShowStatusIn);

//20241203 描述：在已有工程里调用addpcb增加板子之后的显示刷新;
    //VSDK_EXPORT int vSDK_Display_AddPcbContext();
    int vSDK_Display_AddPcbContext();

//获取全局配置---背景色
    //VSDK_EXPORT int vSDK_Display_GetGlobalSettingBackGroundColor(TAG_COLOR &tagBackGroundColorOut);
    int vSDK_Display_GetGlobalSettingBackGroundColor(TAG_COLOR TagBackGroundColorOut);

//获取全局配置---高亮色
    //VSDK_EXPORT int vSDK_Display_GetGlobalSettingHighlightColor(TAG_COLOR &tagHighlightColorOut);
    int vSDK_Display_GetGlobalSettingHighlightColor(TAG_COLOR &TagHighlightColorOut);

//获取全局配置---元件配置
    //0# 1# 2# 3# 4# 5# 6# 7# 8#
    //VSDK_EXPORT int vSDK_Display_GetGlobalSettingPartSetting(TAG_COLOR &tagMainBodyColorOut, bool &bMainBodyShowStatusOut, TAG_COLOR &tagOutlineColorOut, bool &bOutlineShowStatusOut, TAG_COLOR &tagPartNameColorOut, bool &bPartNameShowStatusOut, TAG_COLOR &tagPolarityColorOut, bool &bPolarityShowStatusOut, TAG_COLOR &tagOtherPinColorOut, bool &bOtherPinShowStatusOut, TAG_COLOR &tagPinNameColorOut, bool &bPinNameShowStatusOut, TAG_COLOR &tagFirstPinColorOut, TAG_COLOR &tagPolarityPinColorOut, TAG_COLOR &tagPinHoleColorOut, bool &bPinHoleShowStatusOut);
    int vSDK_Display_GetGlobalSettingPartSetting(TAG_COLOR TagMainBodyColorOut, bool &bMainBodyShowStatusOut, TAG_COLOR TagOutlineColorOut, bool &bOutlineShowStatusOut, TAG_COLOR TagPartNameColorOut, bool &bPartNameShowStatusOut, TAG_COLOR TagPolarityColorOut, bool &bPolarityShowStatusOut, TAG_COLOR TagOtherPinColorOut, bool &bOtherPinShowStatusOut, TAG_COLOR TagPinNameColorOut, bool &bPinNameShowStatusOut, TAG_COLOR TagFirstPinColorOut, TAG_COLOR TagPolarityPinColorOut, TAG_COLOR TagPinHoleColorOut, bool &bPinHoleShowStatusOut);

    //0# 单组图形碰撞 碰撞图形数据 1# 2# 比较结果图形下标A（pShapeDatasIn.m_nGroupIndex下标） 3# 比较结果图形下标B（pShapeDatasIn.m_nGroupIndex下标）
    //VSDK_EXPORT int vSDK_Calc_ShapesTouch(std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasIn, PTAG_CALC_COLLISION_DATA pLayerBoudingIn, std::vector<int> *pATouchOut, std::vector<int> *pBTouchOut);
    int vSDK_Calc_ShapesTouch(void *pShapeDatasIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut);

    //VSDK_EXPORT int vSDK_Calc_ShapesTouchGroup(std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasAIn, std::vector<TAG_CALC_COLLISION_DATA> *pShapeDatasBIn, PTAG_CALC_COLLISION_DATA pLayerBoudingIn, std::vector<int> *pATouchOut, std::vector<int> *pBTouchOut);
    int vSDK_Calc_ShapesTouchGroup(void *pShapeDatasAIn, void *pShapeDatasBIn, void* PLayerBoudingIn, void *pATouchOut, void *pBTouchOut);

    //VSDK_EXPORT int vSDK_Display_Highlight2FeaturesByObjectIdGroups(int nDependentLayerShowStatusIn, int nLayerCountIn, PTAG_HIGHLIGHT_FEATURE_GROUP pHighLightFeatureGroupIn);
    int vSDK_Display_Highlight2FeaturesByObjectIdGroups(int nDependentLayerShowStatusIn, int NLayerCountIn, void* PHighLightFeatureGroupIn);

    //添加接口：设置回调：框选元件和特征数据
    //VSDK_EXPORT int vSDK_Display_SetSelectedPartAndObjectIdCallBack(void *pFuncSelectedPartAndObjectIdCallBackIn);
    //typedef void __cdecl (* FUNC_SelectedPartAndObjectIdCallBack)(int nPartCountIn, int *pPartCountIn, int nLayerCount, PTAG_SELECTED_LAYER_FEATURES pSelectedLayerFeatures);
    int vSDK_Display_SetSelectedPartAndObjectIdCallBack(void *pFuncSelectedPartAndObjectIdCallBackIn);

    int vSDK_Display_UpdataPartPaintedDatas();
    int vSDK_Display_UpdataPartDatas();

    //绘制并截图 2025062501
    int vSDK_Display_InitAutoScreenshot();//截图初始化（截图中：中断正在截图任务）
    /**
     * vSDK_Display_AddAutoScreenshot 参数说明
     * vSDK_Display_ExecuteAutoScreenshot执行之前可以添加多组数据
     * 单次添加视为同样的层、元件、实物一致，多张不同截图（截图矩阵不同）
     * 执行：1、vSDK_Display_InitAutoScreenshot 进行初始化 2、vSDK_Display_AddAutoScreenshot添加截图内容 3、vSDK_Display_ExecuteAutoScreenshot执行截图
    */
    int vSDK_Display_AddAutoScreenshot(int iLayerIDCount, int *LayerIDs,                                                            //层ID数组  生成图片顺序
                        bool bShowProfile,                                                                           //bShowProfile是否显示PF层
                        bool bShowSide,                                                                              //bShowSide正反面（反面倒序贴图）
                        bool bShowPart,                                                                              //bShowPart是否显示元件
                        bool bShowComp,                                                                              //bShowComp是否绘制实物（非PD）
                        void *pCallBackGetAllQImageObjectsIn,                                                        //pCallBackGetAllQImageObjectsIn=nullptr:根据路径产生图片；设置回调：图片截图完成后，调用回调获取QObject对象
                        int  nImageCountIn,                                                                          //绘制图片的数量
                        double *arydrectminxIn, double *arydrectminy, double *arydrectmaxx, double *arydrectmaxy,    //绘制范围大小（物理坐标范围）
                        double *arydposx1, double *arydposy1, double *arydposx2, double *arydposy2,                  //线（标注）
                        int *aryiPicSizeX, int *aryiPicSizeY, const char **_cSavePicPath);                           //图片大小 保存路径
    int vSDK_Display_ExecuteAutoScreenshot();//开始截图任务
    int vSDK_Display_GetMulipleShapeButtonStatus(int &nMulipleShapeIn);//获取特征选择集 nMulipleShapeIn：0未启用  1启用

    //扩展截图接口 2025070201
    int vSDK_Display_SetAutoScreenshotLayerInfos(int iLayerIDCount, int *LayerIDs,                         //层ID数组  生成图片顺序
                        bool bShowProfile,                                                                 //bShowProfile是否显示PF层
                        bool bShowSide,                                                                    //bShowSide正反面（反面倒序贴图）
                        bool bShowPart,                                                                    //bShowPart是否显示元件
                        bool bShowComp);                                                                   //bShowComp是否绘制实物（非PD）

    int vSDK_Display_SetAutoScreenshotImageInfos(double dblRectminx, double dblRrectminy, double dblRrectmaxx, double dblRrectmaxy,//绘制范围大小（物理坐标范围）
                        double dblRposx1, double dblRposy1, double dblRposx2, double dblRposy2,            //线（标注）
                        int iPicSizeX, int iPicSizeY, const char *_cSavePicPath);                          //图片大小 保存路径

    //添加获取/设置界面元件实物按钮状态接口 20250730
    int vSDK_Display_GetPartComButtonStatus(int &nPartComOut);                                  //获取元件实物按钮状态
    int vSDK_Display_SetPartComButtonStatus(int nPartComIn);                                    //设置元件实物按钮状态

};

#endif // VSDK_H

