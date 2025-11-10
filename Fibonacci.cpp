#include<iostream>
#include<vector>

using namespace std ;

int fibRec(int n){
    if(n < 0){
        return -1 ;
    }
    if(n==0 || n==1){
        return n ;
    }
    else{
        return fibRec(n-1)+fibRec(n-2);
    }
}

int fibIter(int n){
    if(n<0){
        return -1;
    }
    if(n==1 || n==0) return n ;
    
        int a=0 , b=1 , c ;
        for(int i=2 ; i<=n ; i++){
            c = a+b ; 
            a= b ; 
            b=c; 
        }
        return b ;
    
}

int main(){
    cout << "Enter Fibonacci Terms : " ; 
    int n ; 
    cin >> n ;

    int res = fibRec(n);
    cout << "Result Recursive : " << res ;

    int res1 = fibIter(n);
    cout << "Result is : " << res1 ;
}