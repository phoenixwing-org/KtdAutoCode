# KtdAutoCode

`KtdAutoCode` 是基于 Qt 的自动代码界面和运行时集成模块，包含配置加载、替换结果模型、视图、面板及应用入口。

## 组成

- `KtdAutoCodeItf`：自动代码配置、数据模型、文件加载和 Qt 委托接口。
- `KtdAutoCodeUI`：Qt 视图、面板、命令和插件集成。
- `KtAutoCode`：应用入口目标；依赖前两个模块。

## 开源状态与范围

本子库正迁移到 Apache-2.0。项目权利人已确认：仓库中所有文件名以 `Kt` 开头的项目自有 C/C++ 头文件及其对应自有实现可以采用该许可证。该确认不扩展到被引用的外部代码、第三方组件或范围外内部库。

当前构建需要 Qt5、spdlog、nlohmann/json，以及内部库 `KtCore`、`KtViewer`、`KtdBase`、`KtwWidgets`、`KtdMainUI`。其中 `KtCore` 与 `KtViewer` 明确不在本次开源范围。其余内部库将在正式发布前决定是否开源、替换为可选适配层，或移除依赖目标；在此之前，本项目不保证可独立构建。

有关发布顺序、许可证迁移和第三方声明，请参阅父仓库的 [开源迁移计划](../doc/OPEN_SOURCE_AUDIT.md)。
