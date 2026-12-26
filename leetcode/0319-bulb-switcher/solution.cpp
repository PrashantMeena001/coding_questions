class Solution {
public:
    int bulbSwitch(int n) {
        // i ended up to the solution just by pattern recognition but then derived the mathematical reasoning behind it 
        
        // for any number c = a * b , i have a and b both as factors  , thus we can conlude that factors comes in pair for a number but in the of squares i have c = a * a (self containing pair)

        // thus only square numbers have odd number of factors (all factor pairs + self containing pair)

        // for any number d we can write the factors as (k,d/k) :)
        return pow(n,0.5);
    }
};
