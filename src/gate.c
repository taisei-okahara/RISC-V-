#include <stdio.h>
#include <riscv.h>

void and_gate(Signal in1, Signal in2, Signal *out1)
{
  *out1 = in1 && in2;
}

void or_gate(Signal in1, Signal in2, Signal *out1)
{
  /* Exercise 5-1: logical OR in C is || */
}

void not_gate(Signal in1, Signal *out1)
{
  *out1 = !in1;
}

void nand_circuit(Signal in1, Signal in2, Signal *out1)
{
  Signal inner;
  and_gate(in1, in2, &inner);
  not_gate(inner, out1);
}

void xor_circuit(Signal in1, Signal in2, Signal *out1)
{
  /* Exercise 5-1: Use only and_gate, or_gate, and not_gate */
}

void andn_gate(Signal in1[], int n, Signal *out1)
{
  int i;
  Signal s = true;
  for (i = 0; i < n; ++i) {
    if (in1[i] == false) {
      s = false;
    }
  }
  *out1 = s;
}

void orn_gate(Signal in1[], int n, Signal *out1)
{
  int i;
  Signal s = false;
  for (i = 0; i < n; ++i) {
    if (in1[i] == true) {
      s = true;
    }
  }
  *out1 = s;
}

void test_gate()
{
  Signal a, b, out;

  /* AND Gate Test*/
  for (a = 0; a <= 1; ++a) {
    for (b = 0; b <= 1; ++b) {
      and_gate(a, b, &out);
      printf("AND(%d, %d) => %d\n", a, b, out);
    }
  }

  // Exercise 5-1
  /* OR Gate Test */

  /* NOT Gate Test*/
  for (a = 0; a <= 1; ++a) {
    not_gate(a, &out);
    printf("NOT(%d) => %d\n", a, out);
  }

  /* NAND Circuit Test*/
  for (a = 0; a <= 1; ++a) {
    for (b = 0; b <= 1; ++b) {
      nand_circuit(a, b, &out);
      printf("NAND(%d, %d) => %d\n", a, b, out);
    }
  }

  // Exercise 5-1
  /* XOR Circuit Test */

}
