# KtdAutoCode

`KtdAutoCode` 是基于 Qt 的自动代码界面和运行时集成模块，包含配置加载、替换结果模型、视图、面板及应用入口。

## 组成

- `KtdAutoCodeItf`：自动代码配置、数据模型、文件加载和 Qt 委托接口。
- `KtdAutoCodeUI`：Qt 视图、面板、命令和插件集成。
- `KtAutoCode`：应用入口目标；依赖前两个模块。

## 开源状态与范围

本子库中由上海锟钛自主开发的内容均以 Apache-2.0 发布。第三方组件、第三方源文件及其再分发材料继续适用各自原有的版权声明和许可证。

当前构建需要 Qt5、spdlog、nlohmann/json，以及内部基础设施 `KtCore`、`KtViewer`、`KtdBase`、`KtwWidgets`、`KtdMainUI`。这五个库属于同一套内部基础设施，均不在本次开源范围，将在后续单独处理；在此之前，本项目不保证可独立构建。

依赖版本、许可证和发布核对项见本仓库的 [第三方声明](THIRD_PARTY_NOTICES.md)。贡献和安全报告要求见 [CONTRIBUTING.md](CONTRIBUTING.md) 与 [SECURITY.md](SECURITY.md)；聚合仓库中的 [开源迁移计划](../doc/OPEN_SOURCE_AUDIT.md) 仅作为补充材料。
