class Cashier {
private:
    int n;
    int discount;
    int customerCount = 0;
    int price[201] = {0};

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        for (int i = 0; i < (int)products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        
        long long subtotal = 0;
        for (int j = 0; j < (int)product.size(); j++) {
            subtotal += 1LL * amount[j] * price[product[j]];
        }
        
        if (customerCount % n == 0) {
            return subtotal * ((100.0 - discount) / 100.0);
        }
        
        return (double)subtotal;
    }
};