# JSON语义测试


## 介绍
这个测试主要聚焦于json字符串解析之后得到内容是否正确  

## 增加测试

要增加测试直接在本文所在目录下的 `flJson_SemanticTest.c` 中增加函数即可  

### 规则

该测试以函数为单位, 函数的命令规则是 `SEMANTICTEST_FROM_{content}` , **content**是指json文件或者这个测试的来源(可以是任何东西); 函数必须是静态函数, 即在函数前面加上 `static` 关键字  
最后在 `main` 函数中加上新单元测试即可  

#### 提供的工具函数

| 函数原型 | 功能 | 其他 |
| --- | --- | --- |
| `LOAD_FILE` | 将文件中的内容复制到堆中的字符串 | 如果复制失败, 返回 `NULL` |
| `FLJSON_CHECK_JSON_*` | 将json指针于其他类型进行对比, 如果发现不同, 则打印信息 | tag 是每个打印信息的标识符, 用于区分信息 |


#### 例子

假设解析在 `/test/semantic/me/` 目录下的 `me.json` 文件 (内容为 `12`)  

```c
static void SEMANTICTEST_FROM_me() {
    const char* dir = "me/me.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_L(json, 12, "me", "integer is different in file %s", dir);

    flJson_UnRef(json);
    free(str);
}


int main() 
{
    SEMANTICTEST_FROM_me();

    /* main函数的其他内容... */
}

```


## 如何运行语义测试
将项目根目录设为工作目录, 然后输入下面的命令  

```shell
# FLJSON_BUILD_TEST 用于开启测试, FLJSON_SEMANTIC_TEST 用于开启语义测试
cmake -B build -S . -DFLJSON_BUILD_TEST=ON -DFLJSON_SEMANTIC_TEST=ON

cmake --build build

cd build && ctest -V
```