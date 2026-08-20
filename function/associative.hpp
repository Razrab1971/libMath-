#pragma once



#if VersionCCP_20

#include<concepts>

//Концепты для бинарной операции
template<typename BinOpertion, typename T>
concept binarOp = requires(T a, BinOpertion op){
    { op(a, a) } -> std::convertible_to<T>;
};

//Концепты для унарной операции
template<typename UnaOperation, typename T>
concept unaOperation = requires(T a, UnaOperation op){
    { op(a) } -> std::convertible_to<T>;
};

#endif




// Шаблон с ассоциативной операцией
// Выполняет операцию count-раз
template<typename T, typename BinOpertion, bool veryHeavyOp = false>
#if VersionCCP_20
requires binarOp<BinOpertion, T>
#endif
constexpr T repeat_associative_operation(const T& begin, BinOpertion op, unsigned int count){
    T result = begin;
    T cur = result;
    
    if constexpr (veryHeavyOp){
        if (count < 4){
            while(count != 0){
                result = op(result, cur);  
                --count;
            }

        }else{
            if(count % 2)
                result = op(result, cur);
            while((count >>= 1) != 0){
                cur = op(cur, cur);
                if(count % 2)
                    result = op(result, cur);
            }

        }

    }else{
        while(count != 0){
            if(count % 2)
                result = op(result, cur);
            cur = op(cur, cur);
            count >>= 1;
        }

    }

    return result;
}


// Шаблон ассоциатиной операциями
// Выполняет над элементом операцию, схожую с возведением в степень действительного числа
// op1 - возведение в степень
// op2 - возведение в -1 степень
template<typename T, typename BinOpertion, typename UnarMinusOperation, bool veryHeavyOp = false>
#if VersionCCP_20
requires binarOp<BinOpertion, T> && unaOperation<UnarMinusOperation, T>
#endif
constexpr T repeat_associative_univer_pow(const T& begin, BinOpertion op1, UnarMinusOperation op2, int count){
    if(count < 0) return op2( repeat_associative_operation<T, BinOpertion, veryHeavyOp>(begin, op1, static_cast<unsigned int>( -count - 1)));
    else if(count > 0) return repeat_associative_operation<T, BinOpertion, veryHeavyOp>(begin, op1, static_cast<unsigned int>(--count     ));
    return op1(begin, op2(begin));
}
