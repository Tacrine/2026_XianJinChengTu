#include "tools.h"

/// @brief tools类的默认构造函数
/// @details 目前为空实现，不进行任何初始化操作
///          类的所有功能通过静态成员函数实现
tools::tools() {}

vSDK& tools::initsdk()
{
    static vSDK vSDK;
    static bool initialized = false;
    if (!initialized) {
        qDebug() << "vSDK初始化";
        initialized = true;
    }
    return vSDK;
}

void tools::LogInfo(std::string info)
{
    QString qCurrentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    std::string strLogInfo = qCurrentTime.toStdString() + " " + info;
    printf("%s\n", strLogInfo.c_str());
}

/**
 * @brief 初始化vSDK并获取PCB板的层数量
 * @param Board [输出] Board对象指针
 * @param Job [输出] Job工程对象指针
 * @param Pcb [输出] Pcb对象指针
 * @param layercount [输出] Board中的层数量
 * @return 成功返回层数量，失败返回-1
 *
 * 执行流程：
 * 1. vSDK_Init - 初始化vSDK动态库，加载vSdk.dll
 * 2. vSDK_GetCurrentJob - 获取当前打开的Job工程对象
 * 3. vSDK_Job_GetCurrentPcb - 从Job中获取当前Pcb对象
 * 4. vSDK_Pcb_GetPcbName - 获取Pcb名称，验证Pcb有效性（防御性检查）
 * 5. vSDK_Pcb_GetBoard - 从Pcb中获取Board对象
 * 6. vSDK_Board_GetLayerListCount - 获取Board的层数量
 *
 * 数据结构关系：Job → Pcb → Board → LayerList
 */
int tools::GetBoardLayerCount(void*& Board, void *&Job, void *&Pcb, int &layercount)
{
    // 初始化vSDK
    QString exepath = QApplication::applicationDirPath();
    if (initsdk().vSDK_Init(exepath.toStdString().c_str()) != 1){
        qDebug() << "vSDK初始化失败";
        return -1;
    }

    // 获取并检查当前Job对象是否存在
    if (initsdk().vSDK_GetCurrentJob(Job) != 1){
        qDebug() << "获取当前Job对象失败";
        return -1;
    }

    // 获取并检查当前Pcb列表是否存在
    int pcbCount = 0;
    if (initsdk().vSDK_Job_GetCurrentPcb(Job, Pcb) != 1){
        qDebug() << "获取当前Pcb列表失败";
        return -1;
    }

    char* PcbName;
    if (initsdk().vSDK_Pcb_GetPcbName(Pcb, PcbName) != 1){
        qDebug() << "获取当前Pcb名称失败";
        return -1;
    }

    // 获取并检查当前Board对象是否存在
    if (initsdk().vSDK_Pcb_GetBoard(Pcb, Board) != 1){
        qDebug() << "获取当前Board对象失败";
        return -1;
    }

    // 返回Board中层的数量
    return initsdk().vSDK_Board_GetLayerListCount(Board, layercount);
}

/**
 * @brief 重新加载指定层的数据
 * @param Board Board对象指针
 * @param layer Layer对象指针
 * @param layerid 用于输出层的ID
 * @return 无返回值
 *
 * 执行流程：
 * 1. vSDK_Layer_GetLayerID - 从layer对象获取对应的layer ID
 * 2. vSDK_Board_SaveLayer - 保存当前层的数据到内存（如果中间没有增删操作则不需要调用）
 * 3. vSDK_Board_FreeMemoryLayer - 释放该层当前占用的内存
 * 4. vSDK_Board_ReLoadLayer - 重新从磁盘加载该层数据到内存
 *
 * 适用场景：当层的原始数据（如CAD文件）发生变化后，需要重新加载以获取最新数据
 */
int tools::ReloadLayerByid(void *Board, void *layer, int &layerid)
{
    initsdk().vSDK_Layer_GetLayerID(layer, layerid);
    initsdk().vSDK_Board_SaveLayer(Board, layerid);
    initsdk().vSDK_Board_FreeMemoryLayer(Board, layerid, 1);
    initsdk().vSDK_Board_ReLoadLayer(Board, layerid, 1);
};

/**
 * @brief 根据层类型获取对应层的ID和名称
 * @param Board Board对象指针
 * @param layercount Board中的层总数
 * @param ilayerid 用于输出匹配层的ID
 * @param name 用于输出匹配层的名称
 * @param layerType 要查找的层类型（如：电气层、丝印层、阻焊层等）
 * @return 成功返回1，未找到匹配层也返回1，失败返回-1
 *
 * 执行流程：
 * 1. 遍历Board中的所有层（从0到layercount-1）
 * 2. 通过vSDK_Board_GetLayerByIndex获取每个层的对象
 * 3. 通过vSDK_Layer_GetLayerType获取层的类型
 * 4. 如果层的类型匹配目标类型，则：
 *    - 获取层名称（vSDK_Layer_GetLayerName）
 *    - 获取层ID（vSDK_Layer_GetLayerID）
 *    - 返回成功
 *
 * 注意：如果存在多个同类型层，默认返回第一个匹配到的层
 */
int tools::getLayeridName(void*& Board, int layercount, int &ilayerid, char *name, int layerType)
{
    // 遍历Board中的所有层
    for (int i = 0; i < layercount; ++i){
        void* layer=nullptr;
        if (initsdk().vSDK_Board_GetLayerByIndex(Board, i, layer) != 1){        // 获取当前层对象
            return -1;
        }
        
        int type = -1;
        if (initsdk().vSDK_Layer_GetLayerType(layer, type) != 1){        // 获取当前层类型
            return -1;
        }

        if (type == layerType){
            if (initsdk().vSDK_Layer_GetLayerName(layer, name) != 1){        // 获取当前层名称
                return -1;
            }
            if (initsdk().vSDK_Layer_GetLayerID(layer, ilayerid) != 1){        // 获取当前层ID
                return -1;
            }
            return 1;
        }
    }
    return 1;
};

/**
 * @brief 获取指定层的对象数量
 * @param Board Board对象指针
 * @param layerid 层ID
 * @param iObjCount [输出] 该层的对象数量
 * @return 成功返回1，失败返回负数
 */
int tools::layerid_getObjCount(void* Board, int layerid, int& iObjCount)
{
    initsdk().vSDK_Layer_LoadLayerByLayerID(Board, layerid);
    return initsdk().vSDK_Layer_GetLayerObjectCount(Board, layerid, iObjCount);
}

int tools::layerid_getLayerGraphicObj(void* Board, int &LayerID, int StartCount,  void *ShapeConter)
{
    int iCount = -1;
    initsdk().vSDK_Board_SaveLayer(Board, LayerID);
    initsdk().vSDK_Board_FreeMemoryLayer(Board, LayerID, 1);
    initsdk().vSDK_Board_ReLoadLayer(Board, LayerID, 1);
    if(tools::layerid_getObjCount(Board, LayerID, iCount) != 1){
        qDebug() << "获取层对象数量失败";
        return -1;
    }
    for(int i = 0; i < iCount; ++i) {
        int iObjid = i + 1;
        initsdk().vSDK_Layer_GetLayerObjectToShapeConter(Board, 1, StartCount + iObjid, LayerID, iObjid, 0, ShapeConter);
    }
    return iCount;
};

/**
 * @brief 创建新层
 * @details 如果层已存在则先删除再创建，确保最终创建指定名称的层
 * @param Board Board对象指针
 * @param ilayerid [输出] 创建成功后的层ID
 * @param layername 层名称
 * @return 成功返回层ID，失败返回-1
 * @note 缺少层管理刷新按钮，新生成层不显示，勾选其他层后显示
 */
int tools::board_createLayer(void* Board, int& ilayerid, QString layername)
{
    QByteArray Qba = layername.toUtf8();
    char* tempcstr = Qba.data();
    void* layer = nullptr;
    
    if(initsdk().vSDK_Board_GetLayerByName(Board, tempcstr, layer) != 1){
        qDebug() << "获取层对象失败";
        return -1;
    }
    char* _layername;
    if (layer != nullptr) {
        initsdk().vSDK_Layer_GetLayerName(layer, _layername);
        initsdk().vSDK_Board_DeleteLayer(Board, tempcstr);
    }
    initsdk().vSDK_Board_AddLayer(Board, tempcstr, layer);
    initsdk().vSDK_Layer_GetLayerName(layer, _layername);
    return initsdk().vSDK_Layer_GetLayerID(layer, ilayerid);
}