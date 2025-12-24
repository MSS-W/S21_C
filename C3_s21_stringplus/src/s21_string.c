#include "s21_string.h"

// 1. Функция для поиска первого вхождения символа c в первых n байтах строки
// str
void* s21_memchr(const void* str, int c, s21_size_t n) {
  unsigned char* ptr = (unsigned char*)str;
  short k = 0;
  s21_size_t i = 0;
  for (; i < n; i++) {
    if (*(ptr + i) == c) {
      k = 1;
      break;
    }
  }
  return k ? ptr + i : S21_NULL;
}

// 2. Функция для сравнения первых n байтов строк str1 и str2
int s21_memcmp(const void* str1, const void* str2, s21_size_t n) {
  short k = 0;
  unsigned char* ptr1 = (unsigned char*)str1;
  unsigned char* ptr2 = (unsigned char*)str2;
  s21_size_t i = 0;
  for (; i < n; i++) {
    if (*(ptr1 + i) != *(ptr2 + i)) {
      k = 1;
      break;
    }
  }
  return k ? *(ptr1 + i) - *(ptr2 + i) : 0;
}

// 3. Функция для копирования n символов из src в dest
void* s21_memcpy(void* dest, const void* src, s21_size_t n) {
  unsigned char* ptr_dest = (unsigned char*)dest;
  unsigned char* ptr_src = (unsigned char*)src;
  for (s21_size_t i = 0; i < n; i++) {
    *(ptr_dest + i) = *(ptr_src + i);
  }
  return (void*)dest;
}

// 4. Функция для заполнения первых n байтов строки str символом c
void* s21_memset(void* str, int c, s21_size_t n) {
  unsigned char* ptr = (unsigned char*)str;
  for (s21_size_t i = 0; i < n; i++) {
    *(ptr + i) = c;
  }
  return (void*)str;
}

// 5. Функция для добавления строки src в конец строки dest, длиной до n
// символов
char* s21_strncat(char* dest, const char* src, s21_size_t n) {
  char* dest_end = dest;
  for (; *dest_end != '\0'; dest_end++);
  for (; n-- > 0 && *src != '\0'; *dest_end++ = *src++);
  *dest_end = '\0';
  return dest;
}

// 6. Функция для поиска первого вхождения символа c в строке str
char* s21_strchr(const char* str, int c) {
  const char* ptr = str;
  char fc = (char)c;
  for (; *ptr != '\0'; ptr++) {
    if (*ptr == fc) {
      return (char*)ptr;
    }
  }
  if (fc == '\0') {
    return (char*)ptr;
  }
  return S21_NULL;
}

// 7. Функция для сравнения не более первых n байтов строк str1 и str2
int s21_strncmp(const char* str1, const char* str2, s21_size_t n) {
  if (n == 0) {
    return 0;
  }
  int res = 0;
  for (; n > 0 && res == 0; n--, str1++, str2++) {
    if (*str1 != *str2) {
      res = (unsigned char)*str1 - (unsigned char)*str2;
      break;
    }
    if (*str1 == '\0' || *str2 == '\0') {
      res = (unsigned char)*str1 - (unsigned char)*str2;
      break;
    }
  }
  return res;
}

// 8. Функция для копирования до n символов из строки src в dest
char* s21_strncpy(char* dest, const char* src, s21_size_t n) {
  char* dest_ptr = dest;
  s21_size_t i = 0;
  for (; i < n && src[i] != '\0'; i++) {
    dest_ptr[i] = src[i];
  }
  for (; i < n; i++) {
    dest_ptr[i] = '\0';
  }
  return dest;
}

// 9. Функция для вычисления длины начального сегмента str1, который не содержит
// символов из str2
s21_size_t s21_strcspn(const char* str1, const char* str2) {
  s21_size_t i = 0;
  int flag = 0;
  for (; str1[i] != '\0' && !flag; i++) {
    for (s21_size_t j = 0; str2[j] != '\0'; j++) {
      if (str1[i] == str2[j]) {
        flag = 1;
        break;
      }
    }
  }
  return flag ? i - 1 : i;
}

#ifdef __linux__
const char* linux_error_messages[] = {
    "Success",
    "Operation not permitted",
    "No such file or directory",
    "No such process",
    "Interrupted system call",
    "Input/output error",
    "No such device or address",
    "Argument list too long",
    "Exec format error",
    "Bad file descriptor",
};

#elif __APPLE__
const char* mac_error_messages[] = {
    "Undefined error: 0",        "Operation is not permitted",
    "No such file or directory", "No such process",
    "Interrupted system call",   "Input/output error",
    "Device not configured",     "Argument list too long",
    "Exec format error",         "Bad file descriptor",
};
#else
#error "Unsupported OS"
#endif

// 10. Функция для получения строки с сообщением об ошибке по номеру errnum
char* s21_strerror(int errnum) {
  char* res = "Unknown error";
#ifdef __linux__
  if (errnum >= 0 && errnum <= 9) res = (char*)linux_error_messages[errnum];
#elif defined(__APPLE__)
  if (errnum >= 0 && errnum <= 9) res = (char*)mac_error_messages[errnum];
#endif
  return res;
}

// 11. Функция для вычисления длины строки str
s21_size_t s21_strlen(const char* str) {
  s21_size_t len;
  for (len = 0; str[len] != '\0'; len++);
  return len;
}

// 12. Функция для поиска первого символа в строке str1, который соответствует
// любому символу из str2
char* s21_strpbrk(const char* str1, const char* str2) {
  char* res = S21_NULL;
  if (str1 && str2) {
    for (; *str1 != '\0' && res == S21_NULL; str1++) {
      for (const char* s2 = str2; *s2 != '\0'; s2++) {
        if (*str1 == *s2) {
          res = (char*)str1;
          break;
        }
      }
    }
  }
  return res;
}

// 13. Функция для поиска последнего вхождения символа c в строке str
char* s21_strrchr(const char* str, int c) {
  const char* last = S21_NULL;
  unsigned char fc = (unsigned char)c;
  for (; *str != '\0'; str++) {
    if (*str == fc) {
      last = str;
    }
  }
  return fc == '\0' ? (char*)str : (char*)last;
}

// 14. Функция для поиска первого вхождения строки needle в строке haystack
char* s21_strstr(const char* haystack, const char* needle) {
  char* res = S21_NULL;
  if (haystack && needle) {
    if (*needle == '\0') {
      res = (char*)haystack;
    } else {
      for (; *haystack != '\0' && res == S21_NULL; haystack++) {
        const char* h = haystack;
        const char* n = needle;
        for (; *n != '\0' && *h == *n; h++, n++);
        if (*n == '\0') {
          res = (char*)haystack;
        }
      }
    }
  }
  return res;
}

// 15. Функция для разбиения строки str на токены, разделенные delim
char* s21_strtok(char* str, const char* delim) {
  static char* current = S21_NULL;
  char* res = S21_NULL;
  if (str != S21_NULL) {
    current = str;
  }
  if (current != S21_NULL) {
    for (; *current != '\0' && s21_strchr(delim, *current) != S21_NULL;
         current++);
    if (*current != '\0') {
      res = current;
      for (; *current != '\0' && s21_strchr(delim, *current) == S21_NULL;
           current++);
      if (*current != '\0') {
        *current = '\0';
        current++;
      }
    }
  }
  return res;
}