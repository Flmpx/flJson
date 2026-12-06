# flJson
> 该项目基于 [hmfocx](https://github.com/Flmpx/hmfocx) 库的用于解析JSON文本的一个库  


## 快速开始
由于此项目具备依赖, 所以先 [通过CMake来获取](#构建) 后方可使用该库  
  
配置好CMake之后复制如下代码到一个C/C++文件中  

```c
#include <stdio.h>

#if defined(__cplusplus) 
    extern "C" {
        #include <flJson.h>
        #include <flJsons.h>
    }
#else 
    #include <flJson.h>
    #include <flJsons.h>
#endif

int main()
{
    flJson* info = flJsonObject_New();

    flJsonObject_AddS(info, "author", "Flmpx");

    char* str = flJson_Dump(info);
    printf("%s\n", str);

    flJson_UnRef(info);
    free(str);

    return 0;
}
```
  
运行结果如下    
```txt
{"author":"Flmpx"}
```


## 介绍
### 文件目录  
采用的是经典的 `include` 和 `src` 目录  

```txt
.
├── CMakeLists.txt          # CML
├── README.md               # 简介
├── CHANGELOG.md            # 版本变更
├── LICENSE                 # 开源许可
├── docs            
│   ├── function.md         # API文档
│   ├── develop.md          # 开发文档
│   ├── user.md             # 使用文档
│   └── simple.md           # 便捷API文档
├── include
│   ├── flJson.md           # 标准头文件
│   └── flJson.h            # 便捷函数头文件
├── src
│   ├── flJson.c            # 构建JSON树的实现代码
│   ├── flJsons.c           # 便捷函数实现代码
│   ├── flJsonDump.c        # JSON树转字符串的实现代码
│   └── flJsonParse.c       # 字符串转JSON树的实现代码
└── test
    ├── README.md           # 测试相关简介
    ├── grammar             # 语法测试
    ├── speed               # 速度测试
    └── semantic            # 语义测试
```
### JSON

#### JSON类型(总共七种)  
采用每种类型占据一个 bit 的方式, 在判断JSON类型的时候可以同时判断多种  

```c
enum flJsonType {
    flJsonTypeLL            = 1L << 0,          // 整型
    flJsonTypeDouble        = 1L << 1,          // 浮点型
    flJsonTypeString        = 1L << 2,          // 字符串型
    flJsonTypeNull          = 1L << 3,          // 空
    flJsonTypeBool          = 1L << 4,          // 布尔型
    flJsonTypeObject        = 1L << 5,          // 对象型
    flJsonTypeArray         = 1L << 6           // 数组型
};
```


#### JSON本体  
由于直接使用 hmfocx, JSOn中的 `valArray_` 和 `valObject_` 分别来自于 hmfocx 的 `hm_arr` 和 `hm_map`  
  
为了不把过多的 有关 hmfocx 库的相关实现细节展示出来, 数组和对象的内嵌结构体中只保留必要的字段(大小数据和指针)  

```c
struct flJson {
    flJsonType type_;        // json的类型标志
    union {
        long long valLL_;  
        double valDouble_;
        char* valString_;    // 字符串传入时会自动生成副本
        bool valBool_;

        /* 数组型 */
        struct {
            /* 只需记录各字段的指针即可, hmfocx库会自行处理其他内容 */
            void** array_;      
            size_t size_;
            size_t cap_;
        } valArray_;

        /* 对象型 */
        struct {    
            void* entrys_;
            int* status_;
            size_t size_;
            size_t cap_;
        } valObject_;
    };
    size_t refCount_;         // 引用计数, 为 0 时即是释放内存时机
};
```

## 构建

### 使用CMake集成到你的项目中

在 `CMakeLists.txt` 文件中添加下面代码  

```cmake
# ...
include(FetchContent)

FetchContent_Declare(
    flJson
    GIT_REPOSITORY https://github.com/Flmpx/flJson.git  # or git@github.com:Flmpx/flJson.git
    GIT_TAG v0.3.0
)

FetchContent_MakeAvailable(flJson)

# ...

target_link_libraries(your_executable PRIVATE flJson)
```

接下来执行 CMake 的构建命令即可    

```shell
# 配置 CMake
cmake -B build -S . 

# 构建
cmake --build build 
```

若要使用 `ssh` 来拉取该项目所依赖的库, 在配置和构建之前, 输入下面的 `git` 命令  

```bash
git config --global url."git@github.com:".insteadOf "https://github.com/"
```

若要去除, 输入下面的命令  

```bash
git config --global --unset url."git@github.com:".insteadOf
```

