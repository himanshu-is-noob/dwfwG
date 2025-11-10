#include<iostream>
#include<vector>
#include<algorithm>

using namespace std ;

class Item {
    public :
    int profit ;
    int weight ;

    Item(int p , int w){
        profit = p ;
        weight = w ;
    }
};

class FractionalKnapsack{
    public :

    static bool compare(Item a , Item b){
        double r1 = (double)a.profit / a.weight ;
        double r2 = (double)b.profit / b.weight;

        return r1 > r2 ;
    }

    double getMaxValue(int capacity , vector<Item>items){
        int n = items.size() ;

        sort(items.begin() , items.end() , compare) ;

        double maxProfit = 0;
        for(auto &item : items){
            if(item.weight <= capacity){
                maxProfit += item.profit ;
                capacity = capacity-item.weight ;
            }
            else{
                maxProfit += item.profit * ((double) capacity / item.weight);
                break ;
            }
        }

        return maxProfit ;
    }

};

int main(){
    int n , capacity ;
    cout << "Enter number of Items: " ;
    cin >> n ;

    vector<Item>items ;
    cout << "Enter Profit and Weight : " ;
    for(int i=0 ; i<n ; i++){
        int profit , weight ;
        cin >> profit >> weight ;
        items.push_back(Item(profit , weight));
    }

    cout << "Enter Capacity : " ; 
    cin >> capacity ;

    FractionalKnapsack f ;
    double maxProfit = f.getMaxValue(capacity , items);

    cout << "Max Value : " << maxProfit ;
}