/*#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

const char* ssid = "testpico";
const char* password = "testpico";
WiFiServer server(80);
*/
#include "BluetoothSerial.h" // ライブラリ
BluetoothSerial SerialBT; // SE通信のOJ宣言

unsigned long myTime = millis() / 1000;
const int relay[]={12,14,27,26};  // GPIOピン リレー変数[0,1,2,3]  eps32[12,14,27,26] stamp pico[25,22,21,19]　上下左右
const int str[]={1,0}; // HIGH:1 LOW:0
int val_ipt; //シjjリアル通信入力変数

float downr,awe;
String iptData;
//String sb1,sb2;
//int sb3,sb4; 

void setup()
{ //BT処理
  Serial.begin(500000);  //通信速度
  SerialBT.println("Boot中");
  SerialBT.begin("STAMP自動ノコ外用"); //SE通信開始 名称 1.自動往復1内用 2.自動往復2外用 3.STAMP開発用
  SerialBT.println("\nようこそ！自動走行システムへ"
                                "\n下降設定値は現在0.2秒"
                                "\n上下左右の各処理はそれぞれのボタンを押してください"
                                "\n自動走行(対話型)ver0.5ベータを起動するにはAPボタンを押してください。");
   //リレー初期処理 
    for(int i=0;i<4;i++){pinMode(relay[i], OUTPUT); 
                         digitalWrite(relay[i], str[1]);} //リレー1-4　選択 オフ
/*
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("Connecting...");
    delay(500);
    ESP.restart();
  }
  ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH)
        type = "sketch";
      else // U_SPIFFS
        type = "filesystem";
         Serial.println("Start updating " + type);
    })
    .onEnd([]() {
      Serial.println("\nEnd");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    })
    .onError([](ota_error_t error) {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
      else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });

  ArduinoOTA.begin();

  Serial.println("Ready");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  server.begin();
  */
  downr = 0.4;
}
//
void mes(String a){SerialBT.println(a);Serial.println(a);}
//delay処理による完全停止を回避するための構文
void mit(int ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
  //if(SerialBT.available()){break;}
  }}

void emj(){mes("緊急停止");  //緊急停止 信号
   for(int i=0;i<4;i++){pinMode(relay[i], OUTPUT); 
                        digitalWrite(relay[i], str[1]);}} //リレー1-4　選択 オフ
        
//各リレーへ信号送信処理
void rrey(String a,int b,int c,int d,int e){mes(a); 
  for (int i = b; i < c+1; i++) {pinMode(relay[i], OUTPUT);}
        digitalWrite(relay[b], str[d]);
        digitalWrite(relay[c], str[e]);}     // HIGH:1 LOW:0
    void up     (){rrey("上昇",      0,1,      0,1);}
    void down   (){rrey("下降",      0,1,      1,0);}

    void left   (){rrey("右走行",    2,3,      0,1);}
    void right  (){rrey("左走行",    2,3,      1,0);}

    void udstop (){rrey("上下停止",  0,1,      1,1);}
    void lrstop (){rrey("走行停止",  2,3,      1,1);}

void dows(String a,float b){mes(a); down(); delay(b*1000); udstop();}

void help(){mes("\n自動走行システムヘルプ"
                                "\n下降設定値は現在0.2秒"
                                "\nオートパイロットを起動するには以下のように記述してください。"
                                "\n atl15s10c"
                                "\n右から始動左へ片道15秒移動を往復10サイクル繰り返す"
                                "\n ""\n atr15s10c"
                                "\n左から始動右へ片道15秒移動を往復10サイクル繰り返す"
                                "\n頭文字atでオートモードを判断しＬもしくはＲで始動位置を伝える"
                                "\n秒数sで移動距離 サイクル数cで繰り返す数を認識します。"
                                "\n ""\n修正距離 lからrに加算修正b rからlに加算修正d"
                                "\n設定距離が変化するので処理中は速度を変更しないで下さい"
                                "\n入力は半角英数字です");
                                }

  //入ったデータの始点が""の文字の時　変数に"起点"に一つ足した文字位置から後方の文字を文字として入れる
int hen(String a , String b) {int result = String(iptData.substring(int(iptData.indexOf(a))+1,int(iptData.indexOf(b)))).toInt();
                                return result ;}

//自動往復処理
void atlan(){
  if(iptData.startsWith("at")){ int as1,sc2,cb3,bd4;
            if(iptData.startsWith("atl")){as1=hen("l","s");} /*始動位置が左からの場合*/
       else if(iptData.startsWith("atr")){as1=hen("r","s");} /*始動位置が右からの場合*/
         sc2=hen("s","c");cb3=hen("c","b");bd4=hen("b","d");

        for(int i =0;i<sc2;i++){
          int i2 =i+1;
          int kkt =as1*2*(sc2-i2); 
          
       if (SerialBT.available()){break;}

       /*繰り返し処理メイン*/

            if(iptData.startsWith("atl")){left();} /*左から右へスタート   と 右から左へ折り返し*/
       else if(iptData.startsWith("atr")){right();} /*右から左へスタート と 右から左へ折り返し*/
       
       mes("片道" + String(as1) + "秒移動中です"); delay(as1*1000);
       mes("修正" + String(cb3) + "秒/10 移動"); delay(cb3*100);
       lrstop(); delay(200); dows(String(downr) +"秒降下",downr); delay(200);
       
       if (SerialBT.available()){break;}
       mes(" \n折返します");

       if(iptData.startsWith("atl")){right();} /*左から右へスタート   と 右から左へ折り返し*/
       else if(iptData.startsWith("atr")){left();} /*右から左へスタート と 右から左へ折り返し*/
       
       mes("片道" + String(as1) + "秒移動中です"); delay(as1*1000);
       mes("修正" + String(cb3) + "秒/10 移動"); delay(bd4*100);
       lrstop(); delay(200); dows(String(downr) +"秒降下",downr); delay(200);
       
       mes("\n片道" + String(as1) + "秒往復の" + String(i2) + "/" + String(sc2) + "回目です"
                        "\nあと" + String(kkt) + "秒です"
                        "\n片下げ0.5cmの場合" + String(i2) + "/" + String(sc2*2) + "cmです"
                        "\n速度を変えると距離が変化しますご注意下さい"
                        "\nコマンド" + String(iptData) + "実行中…\n");                        
 }}}


//メイン処理
void loop() { 
  //ArduinoOTA.handle();
  //BTデータ取得
  if (SerialBT.available() > 0) {
    iptData = SerialBT.readStringUntil('/n');
    val_ipt = iptData.toInt();
    atlan();
    //区切りから区切りまでのデータを取得
    //iｆ分そのものをオブジェクト化するとやりやすいかも
    //データ入りがあった場合インプットデータにシリアルから来たデータを一文字ずつ読み取り区切りまでのデータを入れる
    //そのデータをif分をもとに場合分けしてスイッチをかまして各動作に反映しているほかに自動処理に分けているそれ以外の文字をブロックしてスレーブに返している

    //複数回の；まで受信して順番に処理していくように記述する回数分ループ処理する
    //スレーブ側のデータをマスタが受け取ったときに；区切りで順番に処理するように記述したい

    if(iptData.startsWith("help")){help();}
else if(iptData.startsWith("dows")){ awe=hen("s","");dows(String(awe)+"秒降下",awe);} //下降タイマー
//else if(iptData.startsWith("vol")){ awe=hen("l","");mes(awe);}
else if(iptData.startsWith("setd")){ downr=hen("d","");}
     
//リレー入力処理
else if (val_ipt == 93) {emj();}   //緊急停止
else{ switch (val_ipt) {
  //リレー駆動
    case 11:up();      break;  //上昇
    case 10:udstop();  break;  //上下停止
    case 12:down();    break;  //下降
    case 21:left();    break;  //左走行
    case 20:lrstop();  break;  //走行停止
    case 22:right();   break;  //右走行   
  //下降タイマー
    case 30:dows("0.05秒降下",   0.05); break;
    case 31:dows("0.1秒降下",     0.1); break;
    case 32:dows("0.2秒降下0.2cm",0.2); break;
    case 33:dows("0.3秒降下0.5cm",0.3); break;
    case 34:dows("0.4秒降下0.5cm",0.4); break;
    case 35:dows("0.5秒降下0.6cm",0.5); break;
    case 36:dows("0.6秒降下0.8cm",0.6); break;
    case 37:dows("0.7秒降下0.8cm",0.7); break;
    case 38:dows("0.8秒降下0.8cm",0.8); break;
    case 39:dows("0.9秒降下",     0.9); break;
    case 40:dows("1秒降下",      1); break;
    case 41:dows("1.5秒降下",    1.5); break;
    case 42:dows("2秒降下",      2); break;
    case 99:emj();break; //現在の動作が終了次停止
    default:mes("入力は半角英数字です範囲外または無効です\nコマンドの連続送信に注意"); break;}
}
    mes("\nコマンド" + String(iptData) + "処理が終了しました"
        "\nシステム起動から" + String(myTime) + "秒経過中…");}
}
            
 
/*    else

   
   /自動走行 対話式
    if (receiveData.startsWith("AP")){
      SerialBT.println("\n自動走行システム(対話型)を開始します"
                       "\n始動位置はどちらですか？(R/L)"
                       "\n右から左：R　左から右：L");
                       delay(200);
                       while((receiveData != "R")||(receiveData != "L")){SerialBT.read();}
                    
                       if (receiveData == "R"){ sb1 = "atr";  sb2 = "右から左"; }
                       if (receiveData == "L"){ sb1 = "atl";  sb2 = "左から右"; }
       
       SerialBT.println("\n始動位置を" + String(sb2) + "からに設定しました"
                       "\n片道何秒間移動させますか？(半角数字で任意の数値)"
                       "\n例:120");
                       delay(200);
                       while(SerialBT.read() == 0){SerialBT.read();}
                       int sb3=SerialBT.read();
                 
        SerialBT.println("\n移動距離を片道" + String(sb3) + "秒に設定しました"
                         "\n何回往復させますか？(半角数字で任意の数値)"
                         "\n行って帰ってきて１カウント"
                         "\n例:20");
                         delay(200);
                         while(SerialBT.read() == 0){SerialBT.read();}
                        int sb4=SerialBT.read();
                         
         SerialBT.println("\n往復回数を" + String(sb4) + "回に設定しました"
                          "\n始動位置:" + String(sb2) + " " + String(sb3) + "秒移動" + String(sb4) + "回繰り返す"
                          "\n現在の設定でよろしいですか？(Y/N)");
                          delay(200);
                          while((receiveData != "Y")||(receiveData != "N")){SerialBT.read();}
                          
                          if (receiveData == "Y"){
                            
                            for(int i =0;i<sb4;i++){
                              
                              int i2 =i+1;
                              int kkt =sb3*2*(sb4-i2);
                              
                              if(SerialBT.available()){break;}
                              
                              if(sb1 == "atl"){  left();} /*左から右へスタート*//*
                         else if(sb1 == "atr"){ right();} /*右から左へスタート*//*
                         
                         SerialBT.println("片道" + String(sb3) + "秒移動中です"); delay(sb3*1000);
                         SerialBT.println("修正秒/10 移動"); delay(0*100);
                         lrstop(); delay(200); downr(); delay(200);
                         
                         if(SerialBT.available()){break;}
                         
                         SerialBT.println(" \n折返します");
                         
                         if(sb1 == "atl"){ right();} /*右からきた台車を左へ折り返す*//*
                    else if(sb1 == "atr"){  left();} /*左からきた台車を右へ折り返す*//*
                    
                    SerialBT.println("片道" + String(sb3) + "秒移動中です"); delay(sb3*1000);
                    SerialBT.println("修正秒/10 移動"); delay(0*100);
                    lrstop(); delay(200); downr(); delay(200);
                    
                    SerialBT.println("\n片道" + String(sb3) + "秒往復の" + String(i2) + "/" + String(sb4) + "回目です"
                                     "\nあと" + String(kkt) + "秒です"
                                     "\n片下げ0.5cmの場合" + String(i2*2) + "/" + String(sb4*2) + "cmです"
                                     "\n速度を変えると距離が変化しますご注意下さい"
                                     "\nコマンド" + String(receiveData) + "実行中…\n");
                                     
                                     }
                                     }   
                        else if (receiveData == "N"){ SerialBT.println("\nAPコマンド送信からやり直して下さい");}
                        
                        }  */
