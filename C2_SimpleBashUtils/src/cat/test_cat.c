#include "../common/tests.c"

int main() {
  FILE *file = fopen("test.txt", "w");
  fprintf(file, "123\n123\n\n\n1\t2\t3\t\n");
  fclose(file);

  test("Test print", "cat test.txt", "./s21_cat test.txt");
  test("Test b flag", "cat -b test.txt", "./s21_cat -b test.txt");
  test("Test e flag", "cat -e test.txt", "./s21_cat -E test.txt");
  test("Test n flag", "cat -n test.txt", "./s21_cat -n test.txt");
  test("Test s flag", "cat -s test.txt", "./s21_cat -s test.txt");
  test("Test t flag", "cat -t test.txt", "./s21_cat -t test.txt");

  return 0;
}
