#pragma once
#include <cmath>
#include <cassert>
#include <iostream>

template<int n> struct vec {
	double data[n] = { 0 };
	double& operator[](int i) { 
		assert(i >= 0 && i < n); 
		return data[i];
	}
};

template<int n> vec<n> operator+( vec<n>& lhs,  vec<n>& rhs) {
    vec<n> ret = lhs;
    for (int i = n-1; i >= 0; i--)
        ret[i] += rhs[i];
    return ret;
};

template<int n> vec<n> operator-( vec<n>& lhs,  vec<n>& rhs) {
    vec<n> ret = lhs;
    for (int i = n-1; i >= 0; i--)
        ret[i] -= rhs[i];
    return ret;
};

template<int n> vec<n> operator*( vec<n>& lhs,  double& rhs) {
    vec<n> ret = lhs;
    for (int i = n-1; i >= 0; i--) 
        ret[i] *= rhs;
    return ret;
};

template<int n> vec<n> operator*( double& lhs,  vec<n>& rhs) {
    return rhs * lhs;
};

template<int n> double operator*( vec<n>& lhs,  vec<n>& rhs) {
    double ret = 0;
    for (int i = n-1; i >= 0; i--)
        ret += lhs[i] * rhs[i];
    return ret;
};

template<int n> vec<n> operator/( vec<n>& lhs,  double& rhs) {
    vec<n> ret = lhs;
    for (int i = n-1; i >= 0; i--)
        ret[i] /= rhs;
    return ret;
};

template<int n> std::ostream& operator<<(std::ostream& out, vec<n>& v) {
    for (int i = 0; i < n; i++) out << v[i] << " ";
    return out;
}

template<> struct vec<2> {
    double x = 0, y = 0;
    double& operator[](int i) {
        if (i == 0) return x;
        return y;
    }
};

typedef vec<2> vec2;

template<> struct vec<3> {
	double x = 0, y = 0, z = 0;
	double& operator[](int i) {
		if (i == 0) return x;
		else if (i == 1) return y;
		return z;
	}
};

typedef vec<3> vec3;

template<int nrows, int ncols> struct mat {
    vec<ncols> rows[nrows] = { {} };

    vec<ncols>& operator[] (const int idx) { return rows[idx]; }
};

template<int nrows, int ncols> vec<ncols> operator*( vec<nrows>& lhs,  mat<nrows, ncols>& rhs) {
    return (mat<1, nrows>{{lhs}}*rhs)[0];
};

template<int nrows, int ncols> vec<nrows> operator*( mat<nrows, ncols>& lhs,  vec<ncols>& rhs) {
    vec<nrows> ret;
    for (int i = nrows-1; i >= 0; i--) 
        ret[i] = lhs[i] * rhs;
    return ret;
};

template<int nrows, int ncols>mat<nrows, ncols> operator*( mat<nrows, ncols>& lhs,  double& val) {
    mat<nrows, ncols> result;
    for (int i = nrows-1; i >= 0; i--)
        result[i] = lhs[i] * val;
        return result;
};

template<int nrows, int ncols>mat<nrows, ncols> operator/( mat<nrows, ncols>& lhs,  double& val) {
    mat<nrows, ncols> result;
    for (int i = nrows-1; i >= 0; i--)
        result[i] = lhs[i] / val;
    return result;
};

template<int nrows, int ncols>mat<nrows, ncols> operator+( mat<nrows, ncols>& lhs,  mat<nrows, ncols>& rhs) {
    mat<nrows, ncols> result;
    for (int i = nrows-1; i >= 0; i--)
        for (int j = ncols-1; j >= 0; j--)
            result[i][j] = lhs[i][j] + rhs[i][j];
            return result;
};

template<int nrows, int ncols>mat<nrows, ncols> operator-( mat<nrows, ncols>& lhs,  mat<nrows, ncols>& rhs) {
    mat<nrows, ncols> result;
    for (int i = nrows-1; i >= 0; i--)
        for (int j = ncols-1; j >= 0; j--)
            result[i][j] = lhs[i][j] - rhs[i][j];
            return result;
};

template<int R1, int C1, int C2>mat<R1, C2> operator*(mat<R1, C1>& lhs, mat<C1, C2>& rhs) {
    mat<R1, C2> result;
    for (int i = R1-1; i>=0; i--)
        for (int j = C2-1; j>=0; j--)
            for (int k = C1-1; k >= 0; k--)
                result[i][j] += lhs[i][k] * rhs[k][j];
    return result;
}

template<int nrows, int ncols> std::ostream& operator<<(std::ostream& out,  mat<nrows, ncols>& m) {
    for (int i = 0; i < nrows; i++) out << m[i] << std::endl;
    return out;
};