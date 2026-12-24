template <typename T, typename U>

U add(T x, U y){
    U total = x+y;
    return total;
}

int main(){
    int a = add(10, 20);
    float b = add(20, 10.4f);

    return 0;
}