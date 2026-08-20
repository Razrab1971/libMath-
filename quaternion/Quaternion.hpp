#pragma once

#include "../util/concept.hpp"


#include <vector>
#include <array>
#include <complex>

#include <cmath>

#include <exception>



/*
    Класс для работы с кватернионами
*/
TEMPLATE_NUMBERRCONCEPT
class Quaternion{
public:
    typedef T value_t;

    constexpr explicit Quaternion() noexcept: a{}, b{}, c{}, d{} {};
    constexpr Quaternion(
            const value_t& t1,
            const value_t& t2 = value_t{},
            const value_t& t3 = value_t{},
            const value_t& t4 = value_t{}
    ) noexcept: a{t1}, b{t2}, c{t3}, d{t4}
    {} 
    constexpr Quaternion(const std::complex<value_t>& complex_num) noexcept: 
        a{complex_num.real()}, b{complex_num.imag()}, c{}, d{}
    {}

    constexpr Quaternion& operator=(const value_t& rhs){ a = rhs; b = value_t{}; c = value_t{}; d = value_t{}; return *this;}
    constexpr Quaternion& operator=(value_t&& rhs){ a = std::move(rhs); b = value_t{}; c = value_t{}; d = value_t{}; return *this;}

    constexpr Quaternion& operator=(const std::complex<value_t>& rhs) noexcept {
        a = rhs.real(); b = rhs.imag(); c = value_t{}; d = value_t{}; return *this;
    }
    constexpr Quaternion& operator=(std::complex<value_t>&& rhs) noexcept{
        a = rhs.real(); b = rhs.imag(); c = value_t{}; d = value_t{}; return *this;
    }


    constexpr Quaternion& operator+=(const Quaternion& rhs) noexcept{
        a += rhs.a; b += rhs.b; c += rhs.c; d += rhs.d; return *this;
    }
    constexpr Quaternion& operator-=(const Quaternion& rhs) noexcept{
        a -= rhs.a; b -= rhs.b; c -= rhs.c; d -= rhs.d; return *this;
    }
    constexpr Quaternion& operator*=(const Quaternion& rhs) noexcept{
        const value_t old_a = a, old_b = b, old_c = c;
        a = old_a * rhs.a - old_b * rhs.b - old_c * rhs.c - d * rhs.d;
        b = old_a * rhs.b + old_b * rhs.a + old_c * rhs.d - d * rhs.c;
        c = old_a * rhs.c + old_c * rhs.a + d * rhs.b - old_b * rhs.d;
        d = old_a * rhs.d + d * rhs.a + old_b * rhs.c - old_c * rhs.b;
        return *this;
    }

    constexpr Quaternion& operator+=(const value_t& rhs) noexcept{ a += rhs; return *this;}
    constexpr Quaternion& operator-=(const value_t& rhs) noexcept{ a -= rhs; return *this;}
    constexpr Quaternion& operator*=(const value_t& rhs) noexcept{ a *= rhs; b *= rhs; c *= rhs; d *= rhs; return *this;}
    constexpr Quaternion& operator/=(const value_t& rhs) noexcept{ a /= rhs; b /= rhs; c /= rhs; d /= rhs; return *this;}


    constexpr Quaternion operator+(const Quaternion& rhs) const noexcept{ Quaternion ret(*this); return ret += rhs;}
    constexpr Quaternion operator-(const Quaternion& rhs) const noexcept{ Quaternion ret(*this); return ret -= rhs;}
    constexpr Quaternion operator*(const Quaternion& rhs) const noexcept{ Quaternion ret(*this); return ret *= rhs;}

    constexpr Quaternion operator+(const value_t& rhs) const noexcept{ Quaternion ret(*this); return ret += rhs;}
    constexpr Quaternion operator-(const value_t& rhs) const noexcept{ Quaternion ret(*this); return ret -= rhs;}
    constexpr Quaternion operator*(const value_t& rhs) const noexcept{ Quaternion ret(*this); return ret *= rhs;}
    constexpr Quaternion operator/(const value_t& rhs) const noexcept{ Quaternion ret(*this); return ret /= rhs;}

       inline value_t norm()       const noexcept{ return std::sqrt( norm2() );            } // Определение нормы
    constexpr value_t norm2()      const noexcept{ return ( a * a + b * b + c * c + d * d);} // Квадрат нормы
    constexpr Quaternion conj()    const noexcept{ return Quaternion(a, -b, -c, -d);       } // Сопряжение 
    
    constexpr Quaternion inver() const noexcept{ return conj() / norm2(); } // Обратный кватернион
    constexpr Quaternion inver_exception() const {
        value_t val = norm2(); 
        if(val == 0) throw std::runtime_error("Division by zero!");
        return conj() / val;
    }
   
    std::vector<value_t> get_vector() const noexcept{ return std::vector<value_t>{a, b, c, d}; }
    void set_vector(const std::vector<value_t>& vec) noexcept{ a = vec[0];b = vec[1];c = vec[2];d = vec[3];}

    constexpr std::array<value_t, 4> get_array() const noexcept{ return std::array<value_t, 4>{a, b, c, d}; }
    constexpr void set_array(const std::array<value_t, 4>& arr) noexcept{ a = arr[0];b = arr[1];c = arr[2];d = arr[3];}

    // Get-методы для получения значения по компонентам
    value_t& scalar() noexcept{ return a;}
    value_t& i() noexcept{ return b;}
    value_t& j() noexcept{ return c;}
    value_t& k() noexcept{ return d;}

    const value_t& scalar() const noexcept{ return a;}
    const value_t& i() const noexcept{ return b;}
    const value_t& j() const noexcept{ return c;}
    const value_t& k() const noexcept{ return d;}

    value_t& operator[](int i){
        switch(i){
            case 0: return a;
            case 1: return b;
            case 2: return c;
            case 3: return d;
            default: throw std::out_of_range("Quaternion index out of bounds");
        }
    }
    const value_t& operator[](int i) const{
        switch(i){
            case 0: return a;
            case 1: return b;
            case 2: return c;
            case 3: return d;
            default: throw std::out_of_range("Quaternion index out of bounds");
        }
    }

    constexpr bool is_Imag() const noexcept{ return a == value_t{}; } // Проверка на "мнимость"
    constexpr bool is_Real() const noexcept{ return b == value_t{} && c == value_t{} && d == value_t{}; } // Проверка на "действительность"
    
    // Описание поворота с помощью кватерниона поворота q, и чистомнимого кватерниона v;
    static constexpr Quaternion rotate_q(const Quaternion& q, const Quaternion& v) noexcept {
        const value_t q_norm2 = q.norm2();

        const value_t i_x  = q.a * q.a + q.b * q.b - q.c * q.c - q.d * q.d,
                      i_2y = 2 * ( q.b * q.c - q.a * q.d),
                      i_2z = 2 * ( q.a * q.c - q.b * q.d),
                      j_2x = 2 * ( q.a * q.d + q.b * q.c),
                      j_y  = q.a * q.a - q.b * q.b + q.c * q.c - q.d * q.d,
                      j_2z = 2 * ( q.c * q.d - q.a * q.b),
                      k_2x = 2 * ( q.b * q.d - q.a * q.c),
                      k_2y = 2 * ( q.a * q.b + q.c * q.d),
                      k_z  = q.a * q.a - q.b * q.b - q.c * q.c + q.d * q.d;

        return Quaternion(
            static_cast<value_t>(0),
            (i_x + i_2y + i_2z) / q_norm2,
            (j_2x + j_y + j_2z) / q_norm2,
            (k_2x + k_2y + k_z) / q_norm2
        );
    }

    // Описание поворота с помощью нормированного кватерниона поворота q, и чистомнимого кватерниона v;
    static constexpr Quaternion rotate_normal_q(const Quaternion& q, const Quaternion& v) noexcept {
        const value_t i_x  = q.a * q.a + q.b * q.b - q.c * q.c - q.d * q.d,
                      i_2y = 2 * ( q.b * q.c - q.a * q.d),
                      i_2z = 2 * ( q.a * q.c - q.b * q.d),
                      j_2x = 2 * ( q.a * q.d + q.b * q.c),
                      j_y  = q.a * q.a - q.b * q.b + q.c * q.c - q.d * q.d,
                      j_2z = 2 * ( q.c * q.d - q.a * q.b),
                      k_2x = 2 * ( q.b * q.d - q.a * q.c),
                      k_2y = 2 * ( q.a * q.b + q.c * q.d),
                      k_z  = q.a * q.a - q.b * q.b - q.c * q.c + q.d * q.d;

        return Quaternion(
            static_cast<value_t>(0),
            i_x + i_2y + i_2z,
            j_2x + j_y + j_2z,
            k_2x + k_2y + k_z
        );
    }
    
    // Метод создания кватерниона поворота ( из ненормированной оси )
    static constexpr Quaternion from_axis_angle(const Quaternion& axis, const value_t& angle) noexcept {
        const value_t norm = axis.b * axis.b + axis.c * axis.c + axis.d * axis.d,
            q_cos = std::cos(angle / 2),
            q_sin = std::sin(angle / 2);

        return Quaternion(
            q_cos,
            q_sin * axis.b / norm,
            q_sin * axis.c / norm,
            q_sin * axis.d / norm
        );
    }

    // Метод создания кватерниона поворота
    static constexpr Quaternion from_normal_axis_angle(const Quaternion& axis, const value_t& angle) noexcept {
        const value_t q_cos = std::cos(angle / 2),
            q_sin = std::sin(angle / 2);

        return Quaternion(
            q_cos,
            q_sin * axis.b,
            q_sin * axis.c,
            q_sin * axis.d
        );
    }


private:
    value_t a;
    value_t b;
    value_t c;
    value_t d;
};

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator+(const typename Quaternion<T>::value_t& lhs, const Quaternion<T>& rhs) noexcept {
    return rhs + lhs;
}

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator-(const typename Quaternion<T>::value_t& lhs, const Quaternion<T>& rhs) noexcept {
    return Quaternion<T>(lhs) - rhs; 
}

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator*(const typename Quaternion<T>::value_t& lhs, const Quaternion<T>& rhs) noexcept {
    return rhs * lhs; 
}

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator+(const std::complex<T>& lhs, const Quaternion<T>& rhs) noexcept {
    return rhs + Quaternion<T>(lhs);
}

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator-(const std::complex<T>& lhs, const Quaternion<T>& rhs) noexcept {
    return Quaternion<T>(lhs) - rhs;
}

TEMPLATE_NUMBERRCONCEPT
constexpr Quaternion<T> operator*(const std::complex<T>& lhs, const Quaternion<T>& rhs) noexcept {
    return Quaternion<T>(lhs) * rhs; 
}

