# ChangeLog

该文档记录版本变化  

## [Unreleased]

### Changed
- 取消使用CMake的选项来选择拉取依赖库的方式, 使用 git 命令来设置, 具体见 [README.md](./README.md)
- 部分函数的指针参数增加 `const` 
    - 检查JSON类型的函数
    - 获取数组和对象的大小的函数
    - 数组和对象的迭代器的初始化函数
    - JSON树序列化函数


## [0.3.0] - 2026-12-04

### Added
- 增加获取指定JSON链中的最后一个节点的函数 -- `flJsonChain_Get()`
- 增加直接在对象或数组中添加基础类型(null, string 等)的JSON的函数, 具体见 [便捷函数文档](docs/simple.md#Add函数)
    - `flJsonObject_Add*()`
    - `flJsonArray_Add*()`

### Changed
- 使用ssh来拉取依赖库的cmake选项从 `FLJSON_USE_SSH_FOR_GIT` 改成 `FLJSON_USE_SSH_GET_DEPEND`  

## [0.2.1] - 2026-10-09

### Fixed
- 修复了在C++中使用该库时的语法报错 -- 不可以在enum, struct定义之前进行前置声明  
- 修复了当浮点型的Json在输出为json字符串的时候再次读取后类型却变成了整数的问题
- 修复了在cmake拉取的时候自动拉取flJson的时候自动拉取子模块使用的是ssh拉取而导致出现仓库下载失败的问题

## [0.2.0] - 2026-09-27

### Added
- 增加数组和对象类型Json的迭代器
    - 支持迭代器初始化, 判断当前迭代器索引是否有效, 获取当前迭代器索引的值和移动迭代器索引到下一个  

### Changed
- **Refactor!:** Get相关函数不增加引用计数, 减少代码复杂度 

## [0.1.6] - 2026-09-26

### Added
- 增加构建json树的相关函数
- 增加解析json字符串的相关函数
- 增加json树输出为字符串的相关函数

### Fixed
- 修复没有递归深度限制而导致的栈溢出
- 修复在解析了能解析的字段后, 没有自动过滤空白字符来判断是否到了字符串末尾  
- 修复Unicode字符解析出错
- 修复了空白字符的错误跳过规则
- 修复了在解析数字的时候, 带长度解析的无效
- 修复了json深度的计算错误