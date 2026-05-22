#include <iostream>
#include <vector>
#include <algorithm>

struct Is_Prime{

    public:

        std::vector<int> primes;
    
        Is_Prime(){
            
            this->primes.push_back(2);
        }

        bool is_prime(int n){
            
            if(n <= 1) return false;
            
            if(n <= this->primes.at(this->primes.size() - 1)){  
                auto it = std::find(this->primes.begin(), this->primes.end(), n);
                if(it != this->primes.end()){
                    return true;
                }else{
                    return false;
                }
            }

            this->add_primes(n);

            for(auto p: this->primes){
                if(n % p == 0){
                    return false;
                }else if(n < p*p){
                    return true;
                }
            }
            return true;
        }

    private:

        void next_prime(){
            
            bool breaked;
            int n = this->primes.at(this->primes.size() - 1) + 1;
            
            while(true){
                
                breaked = false;
                for(auto p: this->primes){
                    if(n % p == 0){
                        n++;
                        breaked = true;
                        break;
                    }else if(n < p*p){
                        this->primes.push_back(n);
                        return;
                    }
                }
                if(!breaked){
                    this->primes.push_back(n);
                }
            }
        }

        void add_primes(int n){
            
            while(n > this->primes.at(this->primes.size() - 1) * this->primes.at(this->primes.size() - 1)){
                this->next_prime();
            }
        }
};

int main(void){

    struct Is_Prime inst;
    auto is_prime = [&inst](int n){
        return inst.is_prime(n);
    };

    for(int i = 0; i < 123456789; i++){
        if (is_prime(i)) {
            std::cout << i << ", ";
        }
    }
    std::cout << std::endl;

    return 0;
}
