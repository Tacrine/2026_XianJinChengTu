---
name: rule
description: need to build and debug the code after each modification, only allow modifications to logic and interface header and source files, do not modify other code logic, can add a small amount of qDebug for debugging, do not modify logic.
---

只允许修改logic，interface的头文件和源文件。
不允许修改其余代码的逻辑，最多只允许添加少量qDebug用于调试，不允许修改逻辑。
每次代码修改完毕后运行Qt MCP编译验证。调用MCP时候先使用build，后续list_issues，get_build_status，以上流程完毕后debug。