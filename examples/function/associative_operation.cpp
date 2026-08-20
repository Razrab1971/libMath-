#include "../../function/associative.hpp"
#include "../../quaternion/Quaternion.hpp"


#include <iostream>
// #include <thread>
#include <chrono>



#if VersionCCP_20
    #define COUTTIMES(time1) std::cout << "  time:" << time1 << std::endl
#else
    #define COUTTIMES(time1) std::cout << "  time:" << time1.count() << "ns" << std::endl
#endif


int main(){

    using value_t = double;
    Quaternion<value_t> q{0.1, 0.2, 0.4, 0.6};
    q /= q.norm(); // Нормирование
    

    auto printQ = [](
            std::ostream& ost,
            const Quaternion<value_t>& q
    ){
        ost
            << q.scalar() << " + " << q.i() << "i + "
            << q.j() << "j + " << q.k() << "k";
    }; // Вывод в консоль
    auto multy = [](const Quaternion<value_t>& rhc, const Quaternion<value_t>& lhc){return rhc * lhc;};// Операция умножения   
    auto inver = [](const Quaternion<value_t>& obj){return obj.inver();}; // Операция ^(-1)


    //Пример со сложением q+q+q+q;
    // Три операции сложения !
    auto res = repeat_associative_operation(
            q,
            std::plus<Quaternion<value_t>>(),
            3
    );

    printQ(std::cout, res); std::cout << std::endl << std::endl;

    //Примеры с возведением в степень
    // В положительную и отрицательную, в нулевую
    const unsigned int st = (1 << 20);

    auto start = std::chrono::steady_clock::now();
    res = repeat_associative_univer_pow(
        q, // Начальный элемент
        multy, // Умножение
        inver, // Возведение в -1
        st // Степень
    );
    
    auto time1 = std::chrono::steady_clock::now() - start;
    printQ(std::cout, res);
    COUTTIMES(time1);

    res = 1;

    start = std::chrono::steady_clock::now();
    for(int i = 0; i < st; ++i){ // Альтернативный вариант
        res *= q;
    }
    
    auto time2 = std::chrono::steady_clock::now() - start;
    printQ(std::cout, res);
    COUTTIMES(time2);
    std::cout << "bosty=" << (time2 / time1) << std::endl << std::endl; // Замер скорости

    res = repeat_associative_univer_pow(
        q, //Начальный элемент
        multy, // Умножение
        inver, // Возведение в -1
        -32768 // Степень
    );

    printQ(std::cout, res); std::cout << std::endl;

    res = repeat_associative_univer_pow(
        q, //Начальный элемент
        multy, // Умножение
        inver, // Возведение в -1
        0 // Степень
    );

    printQ(std::cout, res); std::cout << std::endl;

    return 0;
}
