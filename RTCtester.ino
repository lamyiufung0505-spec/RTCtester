#include <Wire.h>
#include <RTClib.h>
#include <TM1637.h>
#define CLK 10          // TM1637 的 CLK 接 D10
#define DIO 9           // TM1637 的 DIO 接 D9
#define GROUP_NUM 5     // <-- 【请修改】改成你们组的实际组号
RTC_DS1307 rtc;
TM1637 tm1637(CLK, DIO);
void setup() {
  Serial.begin(9600);
  tm1637.init();
  tm1637.set(BRIGHT_TYPICAL);
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC!");
    while (1);
  }
  if (!rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}
void loop() {
  DateTime now = rtc.now();
  // 1. 串口输出组号 + 当前时间
  Serial.print("Group: ");
  Serial.print(GROUP_NUM);
  Serial.print(" | Time: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(' ');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.println(now.second(), DEC);
  // 2. TM1637 数码管显示“组号 : 分钟”
  int minVal = now.minute();
  tm1637.point(POINT_ON);
  tm1637.display(0, GROUP_NUM / 10);
  tm1637.display(1, GROUP_NUM % 10);
  tm1637.display(2, minVal / 10);
  tm1637.display(3, minVal % 10);
  delay(1000);
}
