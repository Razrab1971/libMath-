#include "../../quaternion/Quaternion.hpp"

#include <iostream>
#include <iomanip>

int main(){
    using value_t = double;

    Quaternion<value_t> q1;
    constexpr Quaternion<value_t> q2{0.1, 0.2, 0.4, 0.6};
    value_t val = 3.1;
    constexpr std::complex<value_t> comp_val{0.1, 9};

    q1 += q2; q1 + q2;
    q1 -= q2; q1 - q2;
    q1 *= q2; q1 * q2;
    
    q1 += val; q1 + val; val + q1;
    q1 -= val; q1 - val; val - q1;
    q1 *= val; q1 * val; val * q1;
    q1 /= val; q1 / val; 

    q1 += comp_val; q1 + comp_val; comp_val + q1;
    q1 -= comp_val; q1 - comp_val; comp_val - q1;
    q1 *= comp_val; q1 * comp_val; comp_val * q1;


    q1.norm(); q1.norm2();
    q1.conj(); 

    q2.inver();
    try{
        q1.inver_exception();
    }catch(const std::exception& exp){
        std::cerr << "catch exception: " << exp.what() << std::endl;
    }

    constexpr auto arr = q2.get_array();
    
    q1.get_vector();
    q1.set_array({0.1, 0.2, 0.4, 0.5});
    q1.set_vector({0, 2.1, 3, 3});

    q1.scalar();
    q1.i();q1.j();q1.k();
    q1[0] = 2.0;

    constexpr Quaternion<value_t> axis{0.0, 0.0, 0.0, 1.0};
    constexpr value_t pi = 3.14159265358979323846;
    constexpr value_t angle = pi / 2.0;

    q1 = Quaternion<value_t>::from_axis_angle(axis, angle);
    Quaternion<value_t>::from_normal_axis_angle(axis, angle);
    constexpr Quaternion<value_t> v{0.0, 1.0, 0.0, 0.0};

    Quaternion<value_t> res_normal = Quaternion<value_t>::rotate_normal_q(q1, v);

    constexpr Quaternion<value_t> non_normalized_q{2.0, 0.0, 0.0, 2.0};
    constexpr Quaternion<value_t> res_non_normal = Quaternion<value_t>::rotate_q(non_normalized_q, v);


    return 0;
}
