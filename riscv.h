#define INST_MEM_START 0x00400000
#define DATA_MEM_START 0x10010000

typedef enum {
  false,
  true
} Signal;

typedef struct {
  Signal bit[32];
} Word;

typedef struct {
  int val;
} Register;

typedef struct {
  Register r[32];
} RegisterFile;

typedef struct {
  int mem[1024];
} InstMemory;

typedef struct {
  int mem[1024];
} DataMemory;

typedef struct {
  Register pc;
  RegisterFile rf;
  InstMemory im;
  DataMemory dm;
} RISCV;

/* Exercise 5 */
void word_set_value(Word *w, int val);
int word_get_value(Word w);

void and_gate(Signal in1, Signal in2, Signal *out1);
void or_gate(Signal in1, Signal in2, Signal *out1);
void not_gate(Signal in1, Signal *out1);
void nand_circuit(Signal in1, Signal in2, Signal *out1);
void xor_circuit(Signal in1, Signal in2, Signal *out1);

void full_adder(const Signal in1, const Signal in2, const Signal carry_in, Signal *out1, Signal *carry_out);
void rca(Word in1, Word in2, Signal carry_in, Word *out1, Signal *carry_out);

void andn_gate(Signal in1[], int n, Signal *out1);
void orn_gate(Signal in1[], int n, Signal *out1);

/* Exercise 6 */
void alu(Signal ops[], Signal a, Signal b, Signal carry_in, Signal *s, Signal *carry_out);
void alu32(Signal ops[], Word a, Word b, Word *s);

void register_run(Register *r, Signal wctl, Word wdata, Word *rdata);
void register_set_value(Register *r, int val);
int register_get_value(Register *r);
void register_file_run(RegisterFile *rf, Signal Register_write, Signal read1[5], Signal read2[5], Signal write1[5], Word wdata, Word *rdata1, Word *rdata2);

void inst_memory_run(InstMemory *im, Word addr, Word *inst);
void inst_memory_set_inst(InstMemory *im, int addr, int inst);
void data_memory_run(DataMemory *dm, Signal mem_write, Signal mem_read, Word addr, Word wdata, Word *rdata);

/* Exercise 7 */
void control_unit(Signal opcode[7], Signal *Register_write, Signal *aluop1, Signal *alu_i, Signal *mem_reg, Signal *mem_write, Signal *mem_read, Signal *branch);
void alu_control_unit(Signal funct7[7], Signal funct3[3], Signal aluop1, Signal *ops, Signal *branch);

void riscv_run(RISCV *r, int inst_num);
void riscv_init(RISCV *r, int inst[], int inst_num);


/* Test function */
void test_gate();
void test_full_adder();
void test_rca(int val1, int val2);

void test_alu();
void test_alu32(int val1, int val2);
void test_alu32_overflow(int val1, int val2);

void test_register_file();
void test_inst_memory();
void test_data_memory();

void test_riscv();
