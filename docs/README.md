# 文档

> 分为**开发文档**, **使用文档**, **API文档** 以及 **便捷API文档**

## 文档链接   

| 文档 | 概述 |
| ---- | ---- | 
| [开发文档](./develop.md) | 介绍一下设计选择以及一些重要的重构和决策  |
| [使用文档](./user.md) | 讲述如何使用这个该库 | 
| [API文档](./function.md) | 列举函数, 并说明注意事项 |
| [便捷API文档](./simple.md) | 简要结束便捷函数的声明和使用 |

## JSON类型的名词

| 类型 | 名字 | 
| ------- | ---------- |
| `null` | 空JSON |
| `long long` | 整型JSON |
| `string` | 字符串型JSON |
| `double` | 浮点型JSON |
| `boolean` | 布尔型JSON |
| `array` | 数组型JSON |
| `object` | 对象型JSON |

> 名字中的 `JSON` 可以去掉   

## 函数形参的含义

> 其他的是较容易理解的, 不必介绍

| 形参 | 含义 |
| --- | --- |
| `j` | `json` |
| `o` | `object` |
| `a` | `array` |
| `l` | `long` |
| `d` | `double` |
| `b` | `boolean` |
| `s` | `string` |
| `n` | `null` |
| `i` | `iterator` |

例子:   
- `jll` --> long long 类型的 json --> 整型JSON
- `js` --> string 类型的 json --> 字符串型JSON
- `jd` --> double 类型的 json --> 浮点型JSON
- `b` --> boolean 类型 --> 布尔值
- `joi` --> object 类型的json 的iterator --> 对象型JSON迭代器