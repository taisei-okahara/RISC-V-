#include <stdio.h>
#include <riscv.h>

void riscv_run(RISCV *riscv, int inst_num)
{
  Word next_addr, cur_addr;
  Word inst;
  Word wdata, rdata1, rdata2;
  Signal register_write, alu_op1,alu_i, ops[3],mem_reg,mem_write,mem_read,branch;
  int i,oldimm,imm;
  for (i = 0; i < inst_num; ++i) {
    /* Exercise 7-1 */
    /* ... */
    // pcを動かして、実行すべき命令をcur_addrに入れる
    register_run(&(riscv->pc), false, wdata, &cur_addr);
    // cur_addrに入っているアドレスを使って、命令そのものをメモリから取り出す
    inst_memory_run(&(riscv->im),cur_addr,&inst);
    // opcodeとfunct7を取り出す
    int j,k,opcode[7],funct3[3],funct7[7],m,n;
    Signal rd[5],rs1[5],rs2[5];
    j = word_get_value(inst);
    for (k = 0; k < 7; ++k){
     opcode[k] = (j>>k)&1;
     funct7[k] = (j>>(k+25))&1;
    }
    // funct3を取り出す
    for (m = 0; m < 3; ++m){
     funct3[m] = (j>>(m+12))&1;
    }
    // レジスタ番号を取り出す
    for (n = 0; n < 5; ++n){
      rd[n] = (j>>(7+n))&1;
      rs1[n] = (j>>(15+n))&1;
      rs2[n] = (j>>(20+n))&1;
    }
    // 即値の取り出し
    // beqの時
    if (opcode[6] == 1 && opcode[5] == 1){
    int first = (j>>(31)& 1);
    int second = (j>>(7)& 1);
    int third = (j>>(25)& 0x3F);
    int fourth = (j>>(8)& 0x0F);
    oldimm = (first<<12)|(second<<11)|(third<<5)|(fourth<<1);
    // beqの時の符号拡張
    if ((oldimm>>12)&1){
      imm = 0xFFFFE000 | oldimm;
    }
    else {imm = 0x00000000 | oldimm;}
    }
    // beq以外の時
    else {
      if (opcode[5] ==1){
       int low = (j>>(7)& 0x1F);
       int high = (j>>(25)& 0x7F);
       oldimm = (high<<5)|low;
      }
      else {oldimm = (j>>(20)& 0xFFF);}

    // beq以外の符号拡張
    if ((oldimm>>11)&1){
      imm = 0xFFFFF000 | oldimm;
    }
    else {imm = 0x00000000 | oldimm;}
  }
    // Control Unitを実行
    control_unit(opcode,&register_write,&alu_op1, &alu_i,&mem_reg,&mem_write,&mem_read,&branch);
    // ALU Control Unitを実行
    alu_control_unit(funct7,funct3,alu_op1,ops,&branch);
    // Register Fileの実行
    register_file_run(&(riscv->rf),false,rs1,rs2,rd,wdata,&rdata1,&rdata2);
    // ALUで計算
    Word alu_i2;
    if (alu_i==true){
      word_set_value(&alu_i2,imm);
    }
    else {
      alu_i2 =rdata2;
    }
    alu32(ops,rdata1,alu_i2,&wdata);
    // メモリにアクセス
    Word mdata;
    data_memory_run(&(riscv->dm),mem_write,mem_read,wdata,rdata2,&mdata);
    // R形式やaddiではwdata、lwではmdataを書き込みたい
    if (mem_reg == true){
      wdata = mdata;
    }
    // 再度Register Fileの実行
    register_file_run(&(riscv->rf),register_write,rs1,rs2,rd,wdata,&rdata1,&rdata2);

    // calc next addr and set it to PC
    // wdataが0か判断
    Signal equal;
    if (word_get_value(wdata) == 0){equal = 1;}
    else {equal = 0;}

    // beq命令においてジャンプすべきか決める
    Signal beq_src;
    and_gate(branch,equal,&beq_src);

    int x;
    if (beq_src == 1){x = imm;}
    else {x = 4;}

    Signal add_op[3] = {false, true, false};
    Word four;
    word_set_value(&four, x);
    alu32(add_op, cur_addr, four, &next_addr);
    register_run(&(riscv->pc), true, next_addr, &cur_addr);

    printf("$t5 = %x\n", register_get_value(riscv->rf.r + 30));
  }
   
}

void riscv_init(RISCV *riscv, int inst[], int inst_num)
{
  int i;
  register_set_value(&(riscv->pc), INST_MEM_START);
  register_set_value((riscv->rf.r + 6), DATA_MEM_START);
  register_set_value((riscv->rf.r + 7), DATA_MEM_START + 0x100);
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
    0x007362b3, // or  t0, t1, t2
    0x06430293, // addi t0, t1, t2
    0x00532623, // sw t0, 12(t1)
    0x00000293, // addi t0, zero, 0
    0x00c32283, // lw t0, 12(t1)

    0x06430e13, // addi t3, t1, 100
    0x01ce0463, // beq t0, t3, 8
    0x0ee00f13, // addi t5, zero, 0xEE (エラー)
    0x0ff00f13  // addi t5, zero, 0xFF (成功)
  };
  riscv_init(&riscv, inst, 12);
  riscv_run(&riscv, 12);
}
