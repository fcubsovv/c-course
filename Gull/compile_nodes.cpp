#include <cstdio>
char str[512] = "22+(2-2)*2/4+30*(5-1)$";
char * s = str;

int GetN();
int GetSum();
int GetProd();
int GetG();
//V(E) парсер парсера



int GetN () {//какой то распознаватель чисел из строки
    int x = 0;
    int true_num = 0;
    while (*s >= '0' && *s <= '9') {
        true_num = 1;
        x = 10*x + (*s - '0');
        s++;
    }
    if (true_num == 0) return 0;
    printf("read %d\n", x);
    return x;
}

int GetSum () {//Prod['+'Prod]*
    int x = GetProd();
    printf("get prod in sum %d\n", x);
    while(*s == '+' || *s == '-') {
        if (*s == '+') {
            s++;
            int y = GetProd();
            x = x+y;
            printf("add %d\n", x);
        } else if (*s == '-') {
            s++;
            int y = GetProd();
            x = x-y;
            printf("minus %d\n", x);
        } else {
            puts("error");
        }
    }
    return x;
}


int GetExpr() {//N | '('S ')'
    int x = 0;
    if (*s == '(') {
        s++;
        x = GetSum();
        if (*s == ')') s++;
        return x;
    }

    x = GetN();
    if (x != 0) return x;

    return -123123;
}


int GetProd () {//N['*/'N]*
    int x = GetExpr();
    while(*s == '*' || *s == '/') {
        if (*s == '*') {
            s++;
            int y = GetExpr();
            x = x*y;
            printf("prod %d\n", x);
        } else {
            s++;
            int y = GetExpr();
            x = x/y;
        }
    }

    return x;
}




int GetG   () {//Sum$
    int x = GetSum();
    if (*s == '$'){
        printf("answer %d", x);
        return x;
    }
    return 0;
}




int main() {
    GetG();
    return 0;

}
