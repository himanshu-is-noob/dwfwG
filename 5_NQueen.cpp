#include<iostream>
#include<vector>

using namespace std ;

#define N 8 
int board[N][N] ;

bool isSafe(int row ,int col){
    for(int i=0 ; i<col ; i++){
        if(board[row][i]) return false;
    }
    for(int i=row , j=col ; i>=0 && j>=0 ; i-- , j--){
        if(board[i][j])return false ;
    }
    for(int i=row , j=col ; i<N && j>=0 ; i++ , j-- ){
        if(board[i][j])return false;
    }
    return true ;
}

bool Solve(int col){
    if(col >= N) return true ;
    for(int i=0 ; i<N ; i++){
        if(isSafe(i,col)){
            board[i][col] = 1 ;
            if(Solve(col+1)) return true;
            board[i][col] = 0;
        }
    }
    return false ;
}

int main(){

    for(int i=0 ; i<N ;i++){
        for(int j=0 ; j<N ; j++){
            board[i][j] = 0 ;
        }
    }

    board[0][0] = 1 ;

    if(Solve(1)){
        for(int i=0 ; i<N ; i++){
            for(int j=0 ;j<N ; j++){
                cout << board[i][j] <<" " ;
            }
            cout << endl ;
        }
    }
    else{
        cout << "Solutions doesnt exist !" << endl ;
    }
}