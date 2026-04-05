# 26-03-24-Tue
1. 硬體通訊與驅動 (SPI & Driver)通訊成功：
Pico 2W 透過 `SPI` 成功驅動了這塊 2.9 吋電子紙，_command 與 _data 函式運作正常。
初始化序列：目前的 init() 腳本能正確喚醒螢幕並進入準備狀態（出現雪花後轉白）。

2. 數據結構與掃描邏輯 (Data Structure)
確認螢幕 RAM 掃描物理特性為 $128 \times 296$。
位元翻轉 (Bit Reverse)：實測發現 framebuf 的 HLSB 格式與螢幕預期的 MSB/LSB 順序不符，需透過 rev_bits 處理，字母筆劃才不會變成鏡像。
字序對齊：透過「每一行內部位元組反轉（Byte Reversing per row）」成功將原本從右到左的字序轉正。

3. 核心問題與待突破點
廣告頁面顯示這是一塊「4 階灰階（4-level Gray Scale）」螢幕。這代表一個像素點在 RAM 中佔用 2 bits，而非一般 framebuf 的 1 bit。現象：直接推黑白資料會導致畫面「橫向壓縮」或「位移」，這是因為資料量（Payload）對齊錯誤。偏移與白邊：目前畫面左右兩側的位移，來自於 $RAM$ 指標（Counter）與資料窗口（Window）的起始點微調。

# 26-04-04-Sat
1.配合廠商給的函式庫，架好在VS CODE的開發環境
2.設定腳位與初始化，已經做到Clear，依照設定是要變為白螢幕，但實際上沒有更新畫面
