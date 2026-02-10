#include <stdio.h>
#include <riscv.h>

void full_adder(Signal in1, Signal in2, Signal carry_in, Signal *out1, Signal *carry_out)
{
  /* Exercise 5-2 */
  // Sum = A XOR B XOR Cin、Cout= A・B + (A XOR B)・Cin　を再現している
  Signal a;
  Signal b;
  Signal c;
  xor_circuit(in1, in2, &a); // A XOR B
  xor_circuit(a, carry_in, out1); // 最終的なSum
  and_gate(in1, in2, &b); // A・B
  and_gate(a, carry_in, &c); // (A XOR B)・Cin
  or_gate(b, c, carry_out); // 最終的なCarryout
}

void rca(Word in1, Word in2, Signal carry_in, Word *out1, Signal *carry_out)
{
  /* Exercise 5-3 */
  int count; // カウンタ
  Signal carry_mid ;
  carry_mid = carry_in;
  // 1bit全加算器を32個つなげた
  for (count=0; count<=31; ++count){
    full_adder(in1.bit[count], in2.bit[count], carry_mid, &out1-> bit[count], &carry_mid);
  }
  *carry_out = carry_mid;
}

void test_full_adder()
{
  /* Exercise 5-2 */
  // a,b,c それぞれ0または1の時、つまり8通りを考えている
  Signal a, b, c, out, carryout;
  for (a = 0; a <= 1; ++a) {
    for (b = 0; b <= 1; ++b) {
      for (c = 0; c <= 1; ++c){
      full_adder(a, b, c, &out, &carryout);
      printf("FA(%d, %d, %d) => Sum = %d, Carryout = %d\n", a, b, c, out, carryout);
      }
    }
  }
}

void test_rca(int val1, int val2)
{
  /* Exercise 5-3 */
  // val1とval2をWord型に変換し、計算
  int a; 
  Word w, w2, out1;
  Signal carry_out;
  word_set_value(&w,val1);
  word_set_value(&w2,val2);
  rca(w, w2, 0, &out1, &carry_out);
  // 計算結果をint型に変換しaに保存
  a = word_get_value(out1);
  printf("RCA(%d, %d) => Sum = %d, Carryout = %d\n", val1, val2, a, carry_out);
}

