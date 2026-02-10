#include <riscv.h>

void control_unit(Signal opcode[7], Signal *register_write, Signal *aluop1,Signal *alu_i,Signal *mem_reg, Signal *mem_write,Signal *mem_read, Signal *branch)
{
  /* Exercise 7-1 */
  Signal a[7],b[7],c[7],d[7],e[7];
  Signal out,outi,outlw,outsw,outbeq;
  // R形式
  // 演算命令「0110011」に基づき、opcode2,3,6を反転
  not_gate(opcode[2],&a[2]);
  not_gate(opcode[3],&a[3]);
  not_gate(opcode[6],&a[6]);
  a[0] = opcode[0];
  a[1] = opcode[1];
  a[4] = opcode[4];
  a[5] = opcode[5];
  andn_gate(a,7,&out); // AND-N　Gateに通す

  // I形式
  not_gate(opcode[2],&b[2]);
  not_gate(opcode[3],&b[3]);
  not_gate(opcode[5],&b[5]);
  not_gate(opcode[6],&b[6]);
  b[0] = opcode[0];
  b[1] = opcode[1];
  b[4] = opcode[4];
  andn_gate(b,7,&outi);
  
  // lw
  not_gate(opcode[2],&c[2]);
  not_gate(opcode[3],&c[3]);
  not_gate(opcode[4],&c[4]);
  not_gate(opcode[5],&c[5]);
  not_gate(opcode[6],&c[6]);
  c[0] = opcode[0];
  c[1] = opcode[1];
  andn_gate(c,7,&outlw);

  // sw
  not_gate(opcode[2],&d[2]);
  not_gate(opcode[3],&d[3]);
  not_gate(opcode[4],&d[4]);
  not_gate(opcode[6],&d[6]);
  d[0] = opcode[0];
  d[1] = opcode[1];
  d[5] = opcode[5];
  andn_gate(d,7,&outsw);

  // beq
  not_gate(opcode[2],&e[2]);
  not_gate(opcode[3],&e[3]);
  not_gate(opcode[4],&e[4]);
  e[0] = opcode[0];
  e[1] = opcode[1];
  e[5] = opcode[5];
  e[6] = opcode[6];
  andn_gate(e,7,&outbeq);
  // 出力Pathに値を渡す
  Signal temp,temp2;
  // レジスタに書き込むかどうか
  or_gate(out,outi,&temp);
  or_gate(temp,outlw,register_write);
  
  // 即値を使うかどうか
  *aluop1 = out;
   or_gate(outi,outlw,&temp2);
   or_gate(temp2,outsw,alu_i);

   *mem_reg = outlw;
   *mem_write = outsw;
   *mem_read = outlw;
   *branch = outbeq;
}

void alu_control_unit(Signal funct7[7], Signal funct3[3], Signal aluop1, Signal *ops, Signal *branch)
{
  /* Exercise 7-1 */
  // 演習のスライド17ページの回路を実装した
  // beqにも対応できるよう、branchがtrueの時でも引き算にするようにした
  Signal a,b,c;
  not_gate(funct3[0],&a);
  and_gate(a,funct3[1],&b);
  and_gate(b,funct3[2],&ops[0]);
  not_gate(funct3[2],&ops[1]);
  and_gate(funct7[5],aluop1,&c);
  or_gate(c,*branch,&ops[2]);
}
