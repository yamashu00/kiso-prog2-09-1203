#include <stdio.h>
#include <math.h>

int main(void)
{
    char takasa[] = "R[YWRR_ RR[YWTT_ TT\134[YVV_ \134^^\134Y[[_ RR[YWRR_ RR[YWTT_ TT\134[Y^^^^`^\134YWW_ [[[[_ [[[[_ [^WWY[[_ \134\134\134\134\134\134[[[^^\134YWW"; // 音の高さ
    char nagasa[] = "4444424 44444424 44\06444428 \06444\0644428 44444424 44444424 44\06444444444\0644424 4428@ 4428@ 44488424 \064\064\064\062\06@\06444444\064422"; // 音の長さ
    for (int i = 0; takasa[i]; i++){
        if (takasa[i] == ' ') continue; // 空白を無視
        int t = 1; // 音の開始
        double x = pow(1.05946309435931, takasa[i]-52);
        for (int n = 10000/(nagasa[i]-'0'); n-->0; t++) {
            if (takasa[i] == '_') {
                printf(" "); // 休符(無音のまま時間経過)
            } else {
                char y = t * x;
                printf("%c", y); // 音を鳴らす
            }
        }
    }
}