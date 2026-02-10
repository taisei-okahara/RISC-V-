#include <stdio.h>
#include <riscv.h>

void register_run(Register *reg, Signal wctl, Word wdata, Word *rdata)
{
  /* Exercise 6-2 */
  word_set_value(rdata, reg->val); // 読みだし: rdataにreg->valをセット

  if (wctl == 1){reg->val = word_get_value(wdata);} // 書き込み: wctlがtrueならば書き込み
}

void register_set_value(Register *reg, int val) 
{
  reg->val = val;
}

int register_get_value(Register *reg)
{
  return reg->val;
}

void decoder5(Signal a[5], Word *b)
{
  int i, val;
  val = 0;
  for (i = 0; i < 5; ++i) {
    if (a[i]) {
      val += (1 << i);
    }
  }
  /* Exercise 6-2 */
  word_set_value(b, 1 << val); // 入力された番号のbitをON
}

void mux32(Word ins[32], Signal ctls[5], Word *out)
{
  /* Exercise 6-2 */
  int i, val;
  val = 0;
  for (i = 0; i < 5; ++i) {
    if (ctls[i]) {
      val += (1 << i);
    }
  }
  *out = ins[val];
}

void register_file_run(RegisterFile *rf, Signal Register_write, Signal read1[5], Signal read2[5], Signal write1[5], Word wdata, Word *rdata1, Word *rdata2)
{
  /* Exercise 6-2 */
  Word deco;
  decoder5(write1, &deco); // 書き込み先をデコード
  
  Word regout[32];
  int i;
  i = 0;
  // 32個のレジスタをループ
  for (i = 0; i < 32; ++i) {
    Signal wctl = false;
    if ((Register_write == true)&&(deco.bit[i])&&(i != 0)){ wctl = true;} // wctlの決定
    register_run(&(rf->r[i]),wctl,wdata,&regout[i]); // レジスタの実行
  }
  // 読みだすデータの選択
  mux32(regout,read1,rdata1);
  mux32(regout,read2,rdata2);
}

void test_register_file()
{
  Signal register_write;
  Signal read1[5] = {true, false, false, false, false};
  Signal read2[5] = {true, false, false, false, false};
  Signal write1[5] = {true, false, false, false, false};
  Word wdata, rdata1, rdata2;
  RegisterFile rf;

  register_write = true;
  word_set_value(&wdata, 100);

  register_file_run(&rf, register_write, read1, read2, write1, wdata, &rdata1, &rdata2);

  printf("old data of rdata1: %d\n", word_get_value(rdata1));
  register_file_run(&rf, register_write, read1, read2, write1, wdata, &rdata1, &rdata2);
  printf("new data of rdata1: %d\n", word_get_value(rdata1));

  /* Exercise 6-2 */
  // Add testcase
  // 0番レジスタに書き込もうとしてみる
  read1[0] = false;
  read2[0] = false;
  write1[0] = false;

  register_write = true;
  word_set_value(&wdata, 50);

  register_file_run(&rf, register_write, read1, read2, write1, wdata, &rdata1, &rdata2);

  printf("old data of rdata1: %d\n", word_get_value(rdata1));
  register_file_run(&rf, register_write, read1, read2, write1, wdata, &rdata1, &rdata2);
  printf("new data of rdata1: %d\n", word_get_value(rdata1));

}
