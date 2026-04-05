#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"


#ifdef __cplusplus
extern "C" {
#endif
    #include "DEV_Config.h"
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
    #include "GUI_Paint.h"
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
    #include "EPD_2in9_V2.h"
#ifdef __cplusplus
}
#endif

static UBYTE BlackImage[9472];

int main() {
    // 1. 初始化 Pico 系統 (USB Serial 等)
    stdio_init_all();
    if(DEV_Module_Init() != 0) return -1;

    sleep_ms(5000);
    printf("EPD 2.9inch Demo Starting...\r\n");

    EPD_2IN9_V2_Init();
    EPD_2IN9_V2_Clear(); // 若執行成功，應會切換成白色
    
    DEV_Delay_ms(500);

    // 3. 宣告畫布 (根據之前的實驗：296 x 128 橫向)
    uint16_t Imagesize = ((296 % 8 == 0) ? (296 / 8) : (296 / 8 + 1)) * 128;
    
    // if ((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
    //     printf("Failed to apply for black memory...\r\n");
    //     return -1;
    // }

    // 4. 建立畫布並初始化
    //Paint_NewImage(BlackImage, 296, 128, 90, WHITE); // 90度代表橫向


    printf("Paint_NewImage...\n");
    Paint_NewImage(BlackImage, EPD_2IN9_V2_WIDTH, EPD_2IN9_V2_HEIGHT, 0, WHITE);

    Paint_SelectImage(BlackImage);
    Paint_Clear(WHITE);

    // 5. 繪製內容
    Paint_DrawString_EN(10, 10, "CORBIN CHUNG", &Font24, WHITE, BLACK);
    Paint_DrawString_EN(10, 40, "PICO 2W C++ TEST", &Font16, WHITE, BLACK);
    Paint_DrawLine(10, 70, 200, 70, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);

    // 6. 將畫布推送到螢幕
    printf("Initialing...\r\n");

    EPD_2IN9_V2_Init();
    printf("Start Clear...\n");
    EPD_2IN9_V2_Clear(); // 強制電子紙進行全螢幕刷新（黑白閃爍）
    printf("Clear Done!\n"); // 如果這行有印出來，代表通訊沒問題，其餘應是圖片資料的問題
    printf("Displaying...\r\n");
    stdio_flush(); // or fflush(stdout); 強迫 CPU 先把 Buffer 傳完再往下走
    sleep_ms(100);  // 留 0.1 秒的緩衝，給硬體時間傳輸資料
    EPD_2IN9_V2_Display(BlackImage); /
    printf("If displaying blackimage is sucessful, this line will show...\r\n");

    while (true) {
        tight_loop_contents(); // 保持程式運行
    }

    return 0;
}