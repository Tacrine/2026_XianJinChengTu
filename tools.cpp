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