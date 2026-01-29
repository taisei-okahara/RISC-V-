#include <stdio.h>
#include <riscv.h>

void riscv_run(RISCV *riscv, int inst_num)
{
  Word next_addr, cur_addr;
  Word inst;
  Word wdata, rdata1, rdata2;
  Signal register_write, alu_op1, ops[3];
  int i;
  for (i = 0; i < inst_num; ++i) {
    /* Exercise 7-1 */
    /* ... */

    // calc next addr and set it to PC
    Signal add_op[3] = {false, true, false};
    Word four;
    word_set_value(&four, 4);
    alu32(add_op, cur_addr, four, &next_addr);
    register_run(&(riscv->pc), true, next_addr, &cur_addr);

    printf("$t0 = %x\n", register_get_value(riscv->rf.r + 5));
  }
}

void riscv_init(RISCV *riscv, int inst[], int inst_num)
{
  int i;
  register_set_value(&(riscv->pc), INST_MEM_START);
  register_set_value((riscv->rf.r + 6), 0x100);
  register_set_value((riscv->rf.r + 7), 0x300);
  for (i = 0; i < inst_num; ++i) {
    inst_memory_set_inst(&(riscv->im), INST_MEM_START + 4 * i, inst[i]);
  }
}

void test_riscv()
{
  RISCV riscv;
  int inst[] = {
    0x007302b3, // add t0, t1, t2
    0x407302b3, // sub t0, t1, t2
    0x007372b3, // and t0, t1, t2
    0x007362b3  // or  t0, t1, t2
  };
  riscv_init(&riscv, inst, 4);
  riscv_run(&riscv, 4);
}
