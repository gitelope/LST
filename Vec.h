#ifndef VEC_H
#define VEC_H

#include <iostream>
#include <cmath>

template <int N, class T> class Vec;
typedef Vec<2,float>	Vec2f;
typedef Vec<2,double>	Vec2d;
typedef Vec<2,int>		Vec2i;
typedef Vec<3,float>	Vec3f;
typedef Vec<3,double>	Vec3d;
typedef Vec<3,int>		Vec3i;
typedef Vec<4,float>	Vec4f;
typedef Vec<4,double>	Vec4d;
typedef Vec<4,int>		Vec4i;
typedef Vec<5,float>	Vec5f;
typedef Vec<5,double>	Vec5d;
typedef Vec<5,int>		Vec5i;
typedef Vec<6,float>	Vec6f;
typedef Vec<6,double>	Vec6d;
typedef Vec<6,int>		Vec6i;
typedef Vec<7,float>	Vec7f;
typedef Vec<7,double>	Vec7d;
typedef Vec<7,int>		Vec7i;


template <int N, class T>
class Vec{
	//inspired by al_Vec.hpp from Allocore
public:
	
	//typedef T value_type; //do i need this?
	
	Vec(){ Set(0); }
	
	//initialize values to that of another Vec
	template <class T2>
	Vec(const Vec<N,T2>& v){ Set(v); }
	
	//initialize values to those of an array
	template <class T2>
	Vec(const T2 * v){ Set(v); } 
	
	Vec(const T& v){ 
		Set(v); 
	}
	Vec(const T& v1, const T& v2){ 
		Set(v1,v2); 
	}
	Vec(const T& v1, const T& v2, const T& v3){ 
		Set(v1,v2,v3); 
	}
	Vec(const T& v1, const T& v2, const T& v3, const T& v4){ 
		Set(v1,v2,v3,v4); 
	}
	Vec(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5){ 
		Set(v1,v2,v3,v4,v5); 
	}
	Vec(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5, const T& v6){ 
		Set(v1,v2,v3,v4,v5,v6); 
	}
	Vec(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5, const T& v6, const T& v7){ 
		Set(v1,v2,v3,v4,v5,v6,v7); 
	}
	
	
	
	template <class T2>
	void Set(const Vec<N,T2>& v){
		for(int i=0;i<N;i++) components[i] = T(v.at(i)); 
		//I assume this is not called when T2 is the same as T
	}
	
	template <class T2>
	void Set(const T2 * v){
		for(int i=0;i<N;i++) components[i] = T(v[i]);
	}
	
	void Set(const T& v){
		for(int i=0;i<N;i++) components[i] = v;
	}
	void Set(const T& v1, const T& v2){ 
		Set(v1,v2,0,0,0,0,0); 
	}
	void Set(const T& v1, const T& v2, const T& v3){
		Set(v1,v2,v3,0,0,0,0);
	}
	void Set(const T& v1, const T& v2, const T& v3, const T& v4){
		Set(v1,v2,v3,v4,0,0,0);
	}
	void Set(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5){
		Set(v1,v2,v3,v4,v5,0,0);
	}
	void Set(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5, const T& v6){
		Set(v1,v2,v3,v4,v5,v6,0);
	}
	/*
	 void Set(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5, const T& v6, const T& v7){
	 Set(v1,v2,v3,v4,v5,v6,v7);
	 }
	 */
	void Set(const T& v1, const T& v2, const T& v3, const T& v4, const T& v5, const T& v6, const T& v7){		
		switch(N){
			default:(*this).set(6,v7); 
			case 6: (*this).set(5,v6);
			case 5: (*this).set(4,v5);
			case 4: (*this).set(3,v4);
			case 3: (*this).set(2,v3);
			case 2: (*this).set(1,v2);
			case 1: (*this).set(0,v1);
		}
		//return *this;
	}
	
	Vec& operator =(const Vec& v){ Set(v); return *this; }
	
	void Add(const Vec& v){
		for(int i=0;i<N;i++) components[i] += v.at(i);
	}
	void Subtract(const Vec& v){
		for(int i=0;i<N;i++) components[i] -= v.at(i);
	}
	void Multiply(const T& scalar){
		for(int i=0;i<N;i++) components[i] *= scalar;
	}
	void Divide(const T& scalar){
		for(int i=0;i<N;i++) components[i] /= scalar;
	}
	void Normalize(){
		T length = this->magnitude();
		for(int i=0;i<N;i++) components[i] /= length;
	}
	void Dot(const Vec& v){
		for(int i=0;i<N;i++) components[i] *= v.at(i);
	}
	
	
	Vec sum(const Vec& y) const{
		Vec x = Vec(*this);
		x.Add(y);
		return x;
	}
	Vec difference(const Vec& y) const{
		Vec x = Vec(*this);
		x.Subtract(y);
		return x;
	}
	Vec product(const T& scalar) const{
		Vec x = Vec(*this);
		x.Multiply(scalar);
		return x;
	}
	Vec quotient(const T& scalar) const{
		Vec x = Vec(*this);
		x.Divide(scalar);
		return x;
	}
	Vec normalize(){
		Vec x = Vec(*this);
		x.Normalize();
		return x;
	}
	
	T magSquared() const { return dot(*this); }
	
	T dot(const Vec& v) const {
		T result = this->at(0) * v.at(0);
		for(int i=1; i < N; i++){result += this->at(i) * v.at(i);}
		return result;
	}
	
	
	static int size(){ return N; }
	
	//getter
	const T& at(int i) const { return components[i]; }
	void set(int i, const T& v){
		components[i] = v;
	}
	
	// set element at index with no bounds checking
	//T& operator[](int i){ return components[i];}
	
	// get element at index with no bounds checking
	//const T& operator[](int i) const { return components[i]; }
	
	T magnitude() const { 
		return std::sqrt(dot(*this)); 
	}
	
	void Print(){
		for(int i=0; i < this->size(); i++){
			std::cout << this->at(i) << " ";
		}
		std::cout << std::endl;
	}
	
private:
	T components[N];
};

#endif




