#pragma once

#include "../util/sqrtValue.hpp"

#include<algorithm>

#include<variant>
#include<vector>


#if VersionCCP_20
    #define SORT(vec) std::ranges::sort(vec)
#else
    #define SORT(vec) std::sort(vec.begin(), vec.end())
#endif

//Шаблон для разбиение отрезка на равноудалённые точки
//Название с matplotplusplus
#if VersionCCP_20 
template<numberRConcept NumberType>
#else
template<typename NumberType>
#endif
std::vector<NumberType> linspace(NumberType start, NumberType end, size_t n) {
    std::vector<NumberType> ret(n);
    if(n == 0) return ret;

    NumberType step = (end - start) / n;
    for(size_t i = 0; i < n; ++i)
        ret[i] = start + step * static_cast<NumberType>(i);

    return ret;
}

//Шаблон transform_this
template<typename Container, typename Func>
#if VersionCCP_20
requires numberRConcept<std::ranges::range_value_t<Container>> &&
funcNumberRC<std::ranges::range_value_t<Container>, Func> &&
std::ranges::input_range<Container> && std::ranges::output_range<Container, std::ranges::range_value_t<Container>>
#endif
void transform_this(Container& vec, Func f){
    std::transform(vec.begin(), vec.end(), vec.begin(), f);
}



//Шаблон для нахождения нуля в окрестности точки
//Приближённая производная
#if VersionCCP_20
template<numberRConcept NumberType, typename Func>
requires funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename Func>
#endif
sqrtValue<NumberType> findNullN_func(
        NumberType pointX,
        Func f,
        const NumberType eps,
        unsigned maxCountIter
){
    unsigned i = 0;
    NumberType pointF  = f(pointX); 
    NumberType pointFp = (f(pointX + eps) - pointF) / eps;

    while(std::abs(pointF) > eps){
        if(--maxCountIter == 0) return std::nullopt;
    
        if(pointFp != 0){
            pointX = pointX - pointF / pointFp;   
        }else{
            pointX = pointX + eps;
        }

        pointF  = f(pointX);
        pointFp = (f(pointX + eps) - pointF) / eps;
    }

    return pointX;
}


//Шаблон для нахождения нуля в окрестности точки
//С производной
#if VersionCCP_20
template<numberRConcept NumberType, typename Func, typename Funcp>
requires funcNumberRC<NumberType, Func> && funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename Func, typename Funcp>
#endif
sqrtValue<NumberType> findNullN_func(
        NumberType pointX,
        Func f,
        Funcp fp,
        const NumberType eps,
        unsigned maxCountIter
){
    NumberType pointF  = f(pointX); 
    NumberType pointFp = fp(pointX);

    while(std::abs(pointF) > eps){
        if(--maxCountIter == 0) return std::nullopt;
    
        if(pointFp != 0){
            pointX = pointX - pointF / pointFp;   
        }else{
            pointX = pointX + eps;
        }

        pointF  = f(pointX);
        pointFp = fp(pointX);
    }
    return pointX;
}


//Шаблон для нахождения нуля на интервалах
//Приближённая производная
#if VersionCCP_20
template<numberRConcept NumberType, vecPointsC VecPoints, typename Func>
requires funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename VecPoints, typename Func>
#endif
std::vector<sqrtValue<NumberType>> findsNullN_func(
    const VecPoints& vec,
    Func f,
    const NumberType eps,
    const unsigned maxCountIterIter
){
    std::vector<sqrtValue<NumberType>> ret;
    if(vec.empty()) return ret;
    
    auto iterFirst = vec.begin();
    auto iterSecond = iterFirst;
    
    sqrtValue<NumberType> result;

    while(++iterSecond != vec.end()){
        result = findNullN_func(
                (*iterSecond + *iterFirst) / 2,
                f,
                eps,
                maxCountIterIter
                );

        if(!result.has_value()){
            ret.insert(ret.end(),sqrtValue<NumberType>());
        }else{
            if(*result < *iterFirst || *result > *iterSecond){
                ret.insert(ret.end(),sqrtValue<NumberType>(*result, ValueNotRange()));
            }else{
                ret.insert(ret.end(),
                        { *result }
                );
            }
        }
        ++iterFirst;
    }

    return ret;
}

//Шаблон для нахождения нуля на интервалах
//С производной
#if VersionCCP_20
template<numberRConcept NumberType, vecPointsC VecPoints, typename Func, typename Funcp>
requires funcNumberRC<NumberType, Func> && funcNumberRC<NumberType, Funcp>
#else
template<typename NumberType, typename VecPoints, typename Func, typename Funcp>
#endif
std::vector<sqrtValue<NumberType>> findsNullN_func(
    const VecPoints& vec,
    Func f,
    Funcp fp,
    const NumberType eps,
    const unsigned maxCountIterIter
){
    std::vector<sqrtValue<NumberType>> ret;
    if(vec.empty()) return ret;
    
    auto iterFirst = vec.begin();
    auto iterSecond = iterFirst;
    
    sqrtValue<NumberType> result;

    while(++iterSecond != vec.end()){
        result = findNullN_func(
                (*iterSecond + *iterFirst) / 2,
                f,
                fp,
                eps,
                maxCountIterIter
                );

        if(!result.has_value()){
            ret.insert(ret.end(),sqrtValue<NumberType>());
        }else{
            if(*result < *iterFirst || *result > *iterSecond){
                ret.insert(ret.end(),sqrtValue<NumberType>(*result, ValueNotRange()));
            }else{
                ret.insert(ret.end(),
                        { *result }
                );
            }
        }
        ++iterFirst;
    }

    return ret;
}




//Шаблон для удаление дубликатов из контейнера по условию eps
#if VersionCCP_20
template<std::ranges::forward_range Container, numberRConcept NumberType>
#else

// Нейрослоп для C++17 
template<typename T, typename = void>
struct has_abs_direct : std::false_type {};

template<typename T>
struct has_abs_direct<T, std::void_t<decltype(std::abs(std::declval<T>() - std::declval<T>()))>>
    : std::true_type {};

template<typename T>
inline constexpr bool has_abs_direct_v = has_abs_direct<T>::value;

template<typename T, typename = void>
struct has_abs_deref : std::false_type {};

template<typename T>
struct has_abs_deref<T, std::void_t<decltype(std::abs(*std::declval<T>() - *std::declval<T>()))>>
    : std::true_type {};

template<typename T>
inline constexpr bool has_abs_deref_v = has_abs_deref<T>::value;

template<typename T, typename = void>
struct has_value_method : std::false_type {};

template<typename T>
struct has_value_method<T, std::void_t<decltype(std::declval<T>().has_value())>>
    : std::true_type {};

template<typename T>
inline constexpr bool has_value_method_v = has_value_method<T>::value;

template<typename T, typename = void>
struct has_get_method : std::false_type {};

template<typename T>
struct has_get_method<T, std::void_t<decltype(std::declval<T>().get_value_not_optional_valid())>>
    : std::true_type {};

template<typename T>
inline constexpr bool has_get_method_v = has_get_method<T>::value;

template<typename Cont, typename T, typename = void>
struct can_insert_value : std::false_type {};

template<typename Cont, typename T>
struct can_insert_value<Cont, T, std::void_t<decltype(std::declval<Cont>().insert(std::declval<T>()))>>
    : std::true_type {};

template<typename Cont, typename T>
inline constexpr bool can_insert_value_v = can_insert_value<Cont, T>::value;

template<typename Cont, typename T, typename = void>
struct can_push_back : std::false_type {};

template<typename Cont, typename T>
struct can_push_back<Cont, T, std::void_t<decltype(std::declval<Cont>().push_back(std::declval<T>()))>>
    : std::true_type {};

template<typename Cont, typename T>
inline constexpr bool can_push_back_v = can_push_back<Cont, T>::value;

template<typename Cont, typename T, typename = void>
struct can_insert_iter : std::false_type {};

template<typename Cont, typename T>
struct can_insert_iter<Cont, T, std::void_t<decltype(std::declval<Cont>().insert(std::declval<typename Cont::iterator>(), std::declval<T>()))>>
    : std::true_type {};

template<typename Cont, typename T>
inline constexpr bool can_insert_iter_v = can_insert_iter<Cont, T>::value;

template<typename Container, typename NumberType>
#endif
void del_dublicate(Container& cont, NumberType eps){
    Container cont_temp = std::move(cont);
    cont.clear();

    bool add;
    for(auto& value: cont_temp){
        add = true;
       
#if VersionCCP_20
        if constexpr (requires { std::abs(value - value) < eps;}){
            for(const auto& val: cont){
                if(std::abs(value - val) < eps){ add = false; break; }
            }
        }else if  constexpr (requires { std::abs(*value - *value) < eps;}){
            if constexpr (requires { value.has_value(); value.get_value_not_optional_valid();}){
                if(value.has_value()){
                    for(const auto& val: cont){
                        if(val.has_value() && std::abs(value.get_value_not_optional_valid() - val.get_value_not_optional_valid()) < eps){ add = false; break; }
                    }
                }
            }else{
                for(const auto& val: cont){
                    if(std::abs(*value - *val) < eps){ add = false; break; }
                }
            }
        }


        if(add){
            if constexpr (requires { cont.insert(value); }) {
                cont.insert(std::move(value));
            } else if constexpr (requires { cont.insert(cont.end(), value); }) {
                cont.insert(cont.end(), std::move(value)); 
            }else{
                static_assert(requires { cont.insert(value); }, "Container is not supported!");
            }
        }
#else
        if constexpr (has_abs_direct_v<decltype(value)>) {
            for (const auto& val : cont) {
                if (std::abs(value - val) < eps) {
                    add = false;
                    break;
                }
            }
        }
        else if constexpr (has_abs_deref_v<decltype(value)>) {
            if constexpr (has_value_method_v<decltype(value)> && has_get_method_v<decltype(value)>) {
                if (value.has_value()) {
                    for (const auto& val : cont) {
                        if (val.has_value() && 
                                std::abs(value.get_value_not_optional_valid() - val.get_value_not_optional_valid()) < eps) {
                            add = false;
                            break;
                        }
                    }
                }
            } else {
                for (const auto& val : cont) {
                    if (std::abs(*value - *val) < eps) {
                        add = false;
                        break;
                    }
                }
            }
        }

        if (add) {
            if constexpr (can_push_back_v<decltype(cont), decltype(value)>) {
                cont.push_back(std::move(value));
            }
            else if constexpr (can_insert_iter_v<decltype(cont), decltype(value)>) {
                cont.insert(cont.end(), std::move(value));
            }
            else if constexpr (can_insert_value_v<decltype(cont), decltype(value)>) {
                cont.insert(std::move(value));
            }
            else {
                static_assert(can_push_back_v<decltype(cont), decltype(value)> || 
                        can_insert_iter_v<decltype(cont), decltype(value)> || 
                        can_insert_value_v<decltype(cont), decltype(value)>, 
                        "Container does not support push_back or insert!");
            }
        }
#endif
    }
}

//Шаблон для удаление дубликатов из контейнера по условию eps
//С модификацией итогового значения
#if VersionCCP_20
template<std::ranges::forward_range Container, numberRConcept NumberType, typename Clous>
#else
template<typename Container, typename NumberType, typename Clous>
#endif
void del_dublicate(Container& cont, NumberType eps, Clous cl){
    Container cont_temp = std::move(cont);
    cont.clear();

    bool add;
    decltype(cl(*cont_temp.begin())) preob;
    for(auto& value: cont_temp){
        add = true;
        preob = cl(value);
        
#if VersionCCP_20
        if constexpr (requires { std::abs(preob - preob) < eps;}){
            for(const auto& val: cont){
                if(std::abs(preob - val) < eps){ add = false; break; }
            }
        }else if  constexpr (requires { std::abs(*preob - *preob) < eps;}){
            if constexpr (requires { preob.has_value(); preob.get_value_not_optional_valid();}){
                if(preob.has_value()){
                    for(const auto& val: cont){
                        if(val.has_value() && std::abs(preob.get_value_not_optional_valid() - val.get_value_not_optional_valid()) < eps){ add = false; break; }
                    }
                }
            }else{
                for(const auto& val: cont){
                    if(std::abs(*preob - *val) < eps){ add = false; break; }
                }
            }
        }

        if(add){
            if constexpr (requires { cont.insert(value); }) {
                cont.insert(preob);
            } else if constexpr (requires { cont.insert(cont.end(), value); }) {
                cont.insert(cont.end(), preob); 
            }else{
                static_assert(requires { cont.insert(value); }, "Container is not supported!");
            }
        }
#else
        if constexpr (has_abs_direct<decltype(preob)>::value) {
            for (const auto& val : cont) {
                if (std::abs(preob - val) < eps) {
                    add = false;
                    break;
                }
            }
        } else if constexpr (has_abs_deref<decltype(preob)>::value) {
            if constexpr (has_value_method<decltype(preob)>::value && has_get_method<decltype(preob)>::value) {
                if (preob.has_value()) {
                    for (const auto& val : cont) {
                        if (val.has_value() &&
                                std::abs(preob.get_value_not_optional_valid() - val.get_value_not_optional_valid()) < eps) {
                            add = false;
                            break;
                        }
                    }
                }
            } else {
                for (const auto& val : cont) {
                    if (std::abs(*preob - *val) < eps) {
                        add = false;
                        break;
                    }
                }
            }
        }

        if (add) {
            if constexpr (can_insert_value<decltype(cont), decltype(preob)>::value) {
                cont.insert(preob);
            } else if constexpr (can_push_back<decltype(cont), decltype(preob)>::value) {
                cont.push_back(preob);
            } else if constexpr (can_insert_iter<decltype(cont), decltype(preob)>::value) {
                cont.insert(cont.end(), preob);
            } else {
                static_assert(can_insert_value<decltype(cont), decltype(preob)>::value ||
                        can_push_back<decltype(cont), decltype(preob)>::value,
                        "Container is not supported!");
            }
        }
#endif
    }
}




//Шаблон для нахождения нуля на интервалах c сортировкой 
//Приближённая производная
#if VersionCCP_20
template<numberRConcept NumberType, vecPointsC VecPoints, typename Func>
requires funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename VecPoints, typename Func>
#endif
std::vector<sqrtValue<NumberType>> findsNullNsort_func(
    VecPoints& vec,
    Func f,
    const NumberType eps,
    const unsigned maxCountIterIter
){
    SORT(vec);

    std::vector<sqrtValue<NumberType>> ret;
    if(vec.empty()) return ret;
    
    auto iterFirst = vec.begin();
    auto iterSecond = iterFirst;
    
    sqrtValue<NumberType> result;

    NumberType F1,F2;
    while(++iterSecond != vec.end()){
        F1 = f(*iterFirst);
        F2 = f(*iterSecond);
        if(F1 * F2 <= 0){
            result = findNullN_func(
                (*iterSecond + *iterFirst) / 2,
                f,
                eps,
                maxCountIterIter
            );

            if(!result.has_value()){
                ret.insert(ret.end(),sqrtValue<NumberType>(std::nullopt, ValueMissing()));
            }else{
                if(*result < *iterFirst || *result > *iterSecond){
                    ret.insert(ret.end(),sqrtValue<NumberType>(std::nullopt, ValueMissing()));
                    ret.back().set_range(std::make_pair(*iterFirst, *iterSecond));
                    // ret.insert(ret.end(),sqrtValue<NumberType>(*result, ValueNotRange()));
                }else{
                    ret.insert(ret.end(),
                        { *result }
                    );
                }
            }
        }
        ++iterFirst;
    }

    del_dublicate(ret, eps);
    // del_dublicate(ret, eps, [&vec](auto& val){ 
    //         if( val.has_value() &&
    //             (val.get_value_not_optional_valid() >= vec.front() && val.get_value_not_optional_valid() <= vec.back()) && 
    //             val.get_code_error() == 3
    //         ) val.set_exception(Succ());
    //         return val;
    // });

    return ret;
}


//Шаблон для нахождения нуля на интервалах c сортировкой 
//С производной
#if VersionCCP_20
template<numberRConcept NumberType, vecPointsC VecPoints, typename Func, typename Funcp>
requires funcNumberRC<NumberType, Func> && funcNumberRC<NumberType, Funcp>
#else
template<typename NumberType, typename VecPoints, typename Func, typename Funcp>
#endif
std::vector<sqrtValue<NumberType>> findsNullNsort_func(
    VecPoints& vec,
    Func f,
    Funcp fp,
    const NumberType eps,
    const unsigned maxCountIterIter
){
    SORT(vec);

    std::vector<sqrtValue<NumberType>> ret;
    if(vec.empty()) return ret;
    
    auto iterFirst = vec.begin();
    auto iterSecond = iterFirst;
    
    sqrtValue<NumberType> result;

    NumberType F1,F2;
    while(++iterSecond != vec.end()){
        F1 = f(*iterFirst);
        F2 = f(*iterSecond);
        if(F1 * F2 <= 0){
            result = findNullN_func(
                (*iterSecond + *iterFirst) / 2,
                f,
                fp,
                eps,
                maxCountIterIter
            );

            if(!result.has_value()){
                ret.insert(ret.end(),sqrtValue<NumberType>(std::nullopt, ValueMissing()));
            }else{
                if(*result < *iterFirst || *result > *iterSecond){
                    ret.insert(ret.end(),sqrtValue<NumberType>(std::nullopt, ValueMissing()));
                    ret.back().set_range(std::make_pair(*iterFirst, *iterSecond));
                    // ret.insert(ret.end(),sqrtValue<NumberType>(*result, ValueNotRange()));
                }else{
                    ret.insert(ret.end(),
                        { *result }
                    );
                }
            }
        }
        ++iterFirst;
    }

    del_dublicate(ret, eps);
    // del_dublicate(ret, eps, [&vec](auto& val){ 
    //         if( val.has_value() &&
    //             (val.get_value_not_optional_valid() >= vec.front() && val.get_value_not_optional_valid() <= vec.back()) && 
    //             val.get_code_error() == 3
    //         ) val.set_exception(Succ());
    //         return val;
    // });

    return ret;
}



//Шаблон для нахождения нуля на интервалах метод деления пополам
#if VersionCCP_20
template<numberRConcept NumberType, typename Func>
requires funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename Func>
#endif
sqrtValue<NumberType> findNullL_func(
        NumberType rhs, NumberType lhs,
        Func f,
        const NumberType eps,
        unsigned maxCountIter
){
    int r_sign{(std::signbit(f(rhs)) << 1) - 1};
    int l_sign;

    sqrtValue<NumberType> values;

    NumberType point;
    NumberType pointF;

    do{
        l_sign = (std::signbit(f(lhs)) << 1) - 1;
        if(r_sign * l_sign < 0){

            point  = (rhs + lhs) / 2;
            pointF = f(point);


            if(std::abs(pointF) < eps){
                return sqrtValue<NumberType>(point);
            }else{
                if(r_sign * ((std::signbit(pointF) << 1) - 1) < 0){
                    lhs = point; continue;
                }else{
                    rhs = point; continue;
                }
            }
        }else{
            values = sqrtValue<NumberType>();
            values.set_range({rhs, lhs});
            return values;
        }
    }while(--maxCountIter > 0);

    values = sqrtValue<NumberType>(std::nullopt, ValueMissing());
    values.set_range({rhs, lhs});

    return values;
}


//Шаблон для нахождения нуля на интервалах метод деления пополам
#if VersionCCP_20
template<numberRConcept NumberType,vecPointsC VecPoints, typename Func>
requires funcNumberRC<NumberType, Func>
#else
template<typename NumberType, typename VecPoints, typename Func>
#endif
std::vector<sqrtValue<NumberType>> findsNullLsort_func(
        VecPoints& vec,
        Func f,
        const NumberType eps,
        const unsigned maxCountIter
){
    SORT(vec);
    std::vector<sqrtValue<NumberType>> ret;
    
    auto iterFisrt = vec.begin();
    auto iterSecond = iterFisrt;

    sqrtValue<NumberType> value;

    while(++iterSecond != vec.end()){
        value = findNullL_func(
            *iterFisrt, *iterSecond,
            f, eps, maxCountIter
        );
        if(value.get_code_error() != 1)
            ret.insert(ret.end(),value);
        ++iterFisrt;
    }
    return ret;
}
