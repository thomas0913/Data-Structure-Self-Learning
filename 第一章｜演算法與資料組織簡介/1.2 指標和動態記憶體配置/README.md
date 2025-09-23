## 1.2.1 指標

對 C 中任何型態 T 都有一個對應之指向 T 的指標型態 (pointer-to-T)，其值為記憶體位置。

最主要的兩大運算為：

1. 「 & 」位置運算符號
2. 「 * 」間接 (indirection) 運算符號

使用方式如下：
```c
int i; // i 為整數型態 
int *pi; // pi 為一指向整數的指標

pi = &i; // &i 傳回 i 的地址，並指派其為 pi 的值

*pi = 10 // 10 被存入指標 pi 所指的地址而非指標本身
```

由於指標為一非負整數值，C 允許我們對指標進行算術運算，因此可以指派一個指標給指標型態的變數。

C 巨集「空指標 (NULL)」被定義為 0 此常數，其沒有指向任何物件或函式，因此如要測試空指標可寫為如下：
```c
int *pi;

// 方法 1
if (pi == NULL) {;}

// 方法 2
if (!pi) {;}
```

## 1.2.2 動態記憶體配置

當撰寫程式時，可能不知道會需要多少記憶體空間，或是配置太多空間造成浪費，因此 C 提供「堆疊 (Heap)」機制，執行時配置記憶體，結束時釋放記憶體。

* 配置記憶體
```c
// 要求 size 大小之記憶體範圍
// 如可取得則回傳範圍之起始位置，反之回傳 NULL
void * malloc(size_t size);
```

* 釋放記憶體
```c
// 一旦釋放則不能使用
void free(void *ptr);
```

下方程式碼為使用範例：
```c
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    pi =  malloc(sizeof(int)); // int = 1 byte
    pf =  malloc(sizeof(float)); // float = 4 byte
    *pi = 1024;
    *pf = (float) 3.14;
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    free(pi);
    free(pf);
}
```

可以檢查是否有足夠空間請求記憶體：
```c
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    if ((pi = malloc(sizeof(int))) == NULL || (pf =  malloc(sizeof(float))) == NULL) {
        fprintf(stderr, "Insufficient memory");
        exit(EXIT_FAILURE);
    }
    *pi = 1024;
    *pf = (float) 3.14;
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    free(pi);
    free(pf);
}
```

當記憶體未釋放直接接收新記憶體區塊，舊的記憶體區塊 (所有指向動態配置記憶體空間的指標都消失) 會消失，造成「懸浮參考 (dangling reference)」問題，如不解決將造成記憶體浪費。
```c
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    pi =  malloc(sizeof(int));
    pf =  malloc(sizeof(float));
    *pi = 1024;
    *pf = (float) 3.14;
    /*
        0x00 <-- pf
        0x01
        0x02
        0x03
        ...
        0x10
        0x11
        0x12
        0x13
    */
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    // an integer = 1024, a float = 3.140000
    pf = malloc(sizeof(float));
    /*
        0x00 (dangling)
        0x01
        0x02
        0x03
        ...
        0x10 <-- pf
        0x11
        0x12
        0x13
    */
    printf("an integer = %d, a float = %f\n", *pi, *pf);
    // an integer = 1024, a float = 0.000000
    free(pi);
    free(pf);
}
```

## 1.2.3 指標可能造成的危險

* 技巧 1：將未實際指向物件的所有指標設為 NULL：
  * 減少企圖存取某一塊超出程式記憶體範圍的區域 or 沒有指向一個合法物件的指標參考的機會。
  * 這樣在某些情況會產生嚴重錯誤。

```c
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    pi = NULL;
    pf = NULL;
    pi = malloc(sizeof(int));
    pf = malloc(sizeof(float));
    free(pi);
    free(pf);
}
```
* 技巧 2：型別轉換時，使用明確的型別轉換運算。
```c
#include <stdlib.h>

int main(void) {
    int *pi;
    float *pf;
    pi = malloc(sizeof(int));
    /* 指派 pi 一個指向整數的指標 */
    pf = (float *) pi;
    /* 轉換一個整數指標為一個浮點數指標 */
    free(pi);
    free(pf);
}
```

* 技巧 3：明確區分 int 與指標之間的不同
  * 即使兩者記憶體大小相同，函式回傳之型態不能省略。