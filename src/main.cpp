//このシステムは自動ノコ往復繰り返し制御システムです。
//リレーとESP32を使用した制御システムです。

#include "BluetoothSerial.h" // ライブラリ

BluetoothSerial SerialBT; // SE通信のOJ宣言

//const char* ssid = "testpico";
//const char* password = "testpico";

unsigned long myTime;
const int relay[]={12,14,27,26};  // GPIOピン リレー変数[0,1,2,3]  eps32[12,14,27,26] stamp pico[25,22,21,19]
int val_ipt; //シリアル通信入力変数
int sst,st2,st3,sst3,stt4,stt5,rikao; 

void setup()
{ //BT処理
  Serial.begin(921600);  //通信速度
  //SerialBT.println("ブート中");
  SerialBT.begin("自動往復2外用"); //SE通信開始 名称 1.自動往復1内用 2.自動往復2外用 3.STAMP開発用
  
  //リレー初期処理 
    for(int i=0;i<4;i++){pinMode(relay[i], OUTPUT);} //リレー1-4　選択
    for(int i=0;i<4;i++){digitalWrite(relay[i], HIGH);} //リレー1-4 オフ
}

void emj(){SerialBT.println("緊急停止");  //緊急停止 信号
   for(int i=0;i<4;i++){pinMode(relay[i], OUTPUT);} //リレー1-4　選択
   for(int i=0;i<4;i++){digitalWrite(relay[i], HIGH);} //リレー1-4 オフ
        }
        
void up(){SerialBT.println("上昇"); //上昇 信号      
   for(int i=0;i<2;i++){pinMode(relay[i], OUTPUT);}
       digitalWrite(relay[0], LOW);   
       digitalWrite(relay[1], HIGH);
       }
void udstop(){SerialBT.println("上下停止"); //上下停止 信号
   for(int i=0;i<2;i++){pinMode(relay[i], OUTPUT);}
   for(int i=0;i<2;i++){digitalWrite(relay[i], HIGH);}
       }
void down(){SerialBT.println("下降");  //下降 信号
   for(int i=0;i<2;i++){pinMode(relay[i], OUTPUT);}
       digitalWrite(relay[0], HIGH);
       digitalWrite(relay[1], LOW);
       }
void left(){SerialBT.println("右走行"); //右走行 信号
   for(int i=2;i<4;i++){pinMode(relay[i], OUTPUT);}
       digitalWrite(relay[2], LOW);
       digitalWrite(relay[3], HIGH);
       }
void lrstop(){SerialBT.println("走行停止"); //走行停止 信号
   for(int i=2;i<4;i++){pinMode(relay[i], OUTPUT);}
   for(int i=2;i<4;i++){digitalWrite(relay[i], HIGH);}
       }
void right(){SerialBT.println("左走行"); //左走行 信号
   for(int i=2;i<4;i++){pinMode(relay[i], OUTPUT);}
       digitalWrite(relay[2], HIGH);
       digitalWrite(relay[3], LOW);
       }
void downr(){SerialBT.println("0.2秒降下0.2cm");   //降下率 信号
       down(); delay(200); udstop();
       }

void help(){SerialBT.println("/n自動走行システムヘルプ"
                                "/n下降設定値は現在0.2秒"
                                "/nオートパイロットを起動するには以下のように記述してください。"
                                "/n atl15s10c"
                                "/n右から始動左へ片道15秒移動を往復10サイクル繰り返す"
                                "/n ""/n atr15s10c"
                                "/n左から始動右へ片道15秒移動を往復10サイクル繰り返す"
                                "/n頭文字atでオートモードを判断しＬもしくはＲで始動位置を伝える"
                                "/n秒数sで移動距離 サイクル数cで繰り返す数を認識します。"
                                "/n ""/n修正距離 lからrに加算修正b rからlに加算修正d"
                                "/n設定距離が変化するので処理中は速度を変更しないで下さい"
                                "/n入力は半角英数字です");
                                }

       
void loop() {    // ↓メイン処理
  //ArduinoOTA.handle();
     
  //BTデータ取得
  if (SerialBT.available()) {
    String receiveData = SerialBT.readStringUntil(';');
    val_ipt=receiveData.toInt();
    myTime = millis()/1000;
     
  //リレー入力処理
    if (val_ipt == 93){emj();} //93が入力されたら緊急停止
        //RL駆動
      else if (val_ipt == 11){up();} //11が入力されたら上昇処理
      else if (val_ipt == 10){udstop();} //10が入力されたら上下停止処理
      else if (val_ipt == 12){down();} //12が入力されたら下降処理
      else if (val_ipt == 21){left();} //21が入力されたら左移動処理
      else if (val_ipt == 20){lrstop();} //20が入力されたら左右停止処理
      else if (val_ipt == 22){right();} //22が入力されたら右移動処理
        
        //下降タイマー
      else if (val_ipt == 30){SerialBT.println("0.05秒降下");
       down(); delay(50);   udstop();
    } else if (val_ipt == 31){SerialBT.println("0.1秒降下");
       down(); delay(100);  udstop(); 
    } else if (val_ipt == 32){SerialBT.println("0.2秒降下0.2cm");
       down(); delay(200);  udstop(); 
    } else if (val_ipt == 33){SerialBT.println("0.3秒降下0.5cm");
       down(); delay(300);  udstop(); 
    } else if (val_ipt == 34){SerialBT.println("0.4秒降下0.5cm");
       down(); delay(400);  udstop();
    } else if (val_ipt == 35){SerialBT.println("0.5秒降下0.6cm");
       down(); delay(500);  udstop();
    } else if (val_ipt == 36){SerialBT.println("0.6秒降下0.8cm");
       down(); delay(600);  udstop();
    } else if (val_ipt == 37){SerialBT.println("0.7秒降下0.8cm");
       down(); delay(700);  udstop();
    } else if (val_ipt == 38){SerialBT.println("0.8秒降下0.8cm");
       down(); delay(800);  udstop();
    } else if (val_ipt == 39){SerialBT.println("0.9秒降下");
       down(); delay(900);  udstop();
    } else if (val_ipt == 40){SerialBT.println("1秒降下");
       down(); delay(1000); udstop();
    } else if (val_ipt == 41){SerialBT.println("1.5秒降下");
       down(); delay(1500); udstop();
    } else if (val_ipt == 42){SerialBT.println("2秒降下");
       down(); delay(2000); udstop();
    } else
        if (receiveData.startsWith("help")){help();
    } else 
      
      
      
      //繰り返し処理左から
      
      if (receiveData.startsWith("atl")){

       int bxx = receiveData.indexOf("l");
       int exx = receiveData.indexOf("s");
       String sst2 = receiveData.substring(bxx+1,exx);
       
       int endidx = receiveData.indexOf("c");
       String rikao2 = receiveData.substring(exx+1,endidx);
       int mxx = receiveData.indexOf("b");
       String sst4 = receiveData.substring(endidx+1,mxx);
       int mmx = receiveData.indexOf("d");
       String sst5 = receiveData.substring(mxx+1,mmx);
       
       sst3=sst2.toInt();
       stt4=sst4.toInt();
       stt5=sst5.toInt();
       rikao=rikao2.toInt();
       
       for(int i =0;i<rikao;i++){

        int i2 =i+1;
        int kkt =sst3*2*(rikao-i2);

        if (SerialBT.available()) {
        break;
      }
      
       left();
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst3*1000);
       SerialBT.println("修正" + String(stt5) + "秒/10 移動");
       delay(stt5*100);
       lrstop(); delay(200); downr(); delay(200);
       
        if (SerialBT.available()) {
        break;
      } 
       SerialBT.println(" \n折返します");
       
       right();
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst3*1000);
       SerialBT.println("修正" + String(stt4) + "秒/10 移動");
       delay(stt4*100);
       lrstop(); delay(200); downr(); delay(200);
       
       
       SerialBT.println("\n片道" + String(sst3) + "秒往復の" + String(i2) + "/" + String(rikao) + "回目です"
                        "\nあと" + String(kkt) + "秒です"
                        "\n片下げ0.5cmの場合" + String(i2*2) + "/" + String(rikao*2) + "cmです"
                        "\n速度を変えると距離が変化しますご注意下さい"
                        "\nコマンド" + String(receiveData) + "実行中…\n");
                        
      } 
       
    } else 
     
      
      //繰り返し処理右から
      
      
      
      if (receiveData.startsWith("atr")){

       int bxx = receiveData.indexOf("r");
       int exx = receiveData.indexOf("s");
       String sst2 = receiveData.substring(bxx+1,exx);

       int endidx = receiveData.indexOf("c");
       String rikao2 = receiveData.substring(exx+1,endidx);
       int mxx = receiveData.indexOf("b");
       String sst4 = receiveData.substring(endidx+1,mxx);
       int mmx = receiveData.indexOf("d");
       String sst5 = receiveData.substring(mxx+1,mmx);    
       
       sst3=sst2.toInt();
       stt4=sst4.toInt();
       stt5=sst5.toInt();
       rikao=rikao2.toInt();
       
       for(int i =0;i<rikao;i++){

        int i2 =i+1;
        int kkt =sst3*2*(rikao-i2);

        if (SerialBT.available()) {
        break;
      }
       right();
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst3*1000);
       SerialBT.println("修正" + String(stt4) + "秒/10 移動");
       delay(stt4*100);
       lrstop(); delay(200); downr(); delay(200);

      if (SerialBT.available()) {
        break;
      }
       SerialBT.println(" \n折返します");
       
       left();
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst3*1000);
       SerialBT.println("修正" + String(stt5) + "秒/10 移動");
       delay(stt5*100);
       lrstop(); delay(200); downr(); delay(200);
       
         
       SerialBT.println("\n片道" + String(sst3) + "秒往復の" + String(i2) + "/" + String(rikao) + "回目です"
                        "\nあと" + String(kkt) + "秒です"
                        "\n片下げ0.5cmの場合" + String(i2*2) + "/" + String(rikao*2) + "cmです"
                        "\n速度を変えると距離が変化しますご注意下さい"
                        "\nコマンド" + String(receiveData) + "実行中…\n");
                        
      } 

       
    } else {SerialBT.println("入力は半角英数字です範囲外または無効です\nコマンドの連続送信に注意");}
    
   SerialBT.println("\nコマンド" + String(receiveData) + "処理が終了しました"
                    "\nシステム起動から" + String(myTime) + "秒経過中…"); 
  }
}
