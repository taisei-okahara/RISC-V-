#include <stdio.h>
#include <riscv.h>

void inst_memory_run(InstMemory *im, Word addr, Word *inst)
{
  /* Exercise 6-3 */
  int ad, offset;
  ad = word_get_value(addr);
  offset = (ad - INST_MEM_START) /4; // 配列の何番目に入れるか計算
  word_set_value(inst,im->mem[offset]); // 読みだし
}

void inst_memory_set_inst(InstMemory *im, int addr, int inst)
{
  /* Exercise 6-3 */
  int offset;
  offset = (addr - INST_MEM_START) /4; // 配列の何番目に入れるか計算
  im->mem[offset] = inst; // 書き込み
}

void data_memory_run(DataMemory *dm, Signal mem_write, Signal mem_read, Word addr, Word wdata, Word *rdata)
{
  /* Exercise 6-3 */
  int val, offset;
  val = word_get_value(addr);
  offset = (val - DATA_MEM_START) / 4;

  if (mem_read) {
    /* ... */
    word_set_value(rdata,dm->mem[offset]); // 読みだし
  }
  else if (mem_write) {
    /* ... */
    int data;
    data = word_get_value(wdata); // Int型へ変換
    dm->mem[offset] = data; // 書き込み
  }
}

void test_inst_memory()
{
  Word addr, inst;
  InstMemory im;

  word_set_value(&addr, 0x00400000);
  inst_memory_set_inst(&im, 0x00400000, 0x005303b3);
  inst_memory_run(&im, addr, &inst);

  printf("InstMemory[0x%08x] = %x\n", word_get_value(addr), word_get_value(inst));

  /* Exercise 6-3 */
  int last_addr = 0x00400000 + (1023 * 4); 
  word_set_value(&addr, last_addr);
  inst_memory_set_inst(&im, last_addr, 0x99999999);
  inst_memory_run(&im, addr, &inst);
  printf("InstMemory[0x%08x] = %x\n", word_get_value(addr), word_get_value(inst));
}

void test_data_memory()
{
  DataMemory dm;
  Signal mem_write, mem_read;
  Word addr, wdata, rdata;

  word_set_value(&rdata, 0);
  mem_write = true;
  mem_read = false;

  word_set_value(&addr, 0x10010004);
  word_set_value(&wdata, 100);
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);

  word_set_value(&addr, 0x10010008);
  word_set_value(&wdata, 200);
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);

  printf("rdata : %d\n", word_get_value(rdata));

  mem_write = false;
  mem_read = true;
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);
  printf("rdata : %d\n", word_get_value(rdata));

  word_set_value(&addr, 0x10010004);
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);
  printf("rdata : %d\n", word_get_value(rdata));

  /* Exercise 6-3 */
  // 上書き
  mem_write = true;
  mem_read = false;

  word_set_value(&addr, 0x10010004);
  word_set_value(&wdata, 999);
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);

  mem_write = false;
  mem_read = true;
  data_memory_run(&dm, mem_write, mem_read, addr, wdata, &rdata);
  printf("Overwrite check: %d\n", word_get_value(rdata));
}


