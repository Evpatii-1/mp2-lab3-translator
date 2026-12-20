// ННГУ, ИИТММ, Курс "Методы программирования-2", ООП
// Лабораторная работа 3: транслятор арифметических выражений
#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include <algorithm>
using namespace std;

const int MAX_VECTOR_SIZE = 100000000;

// ============ 1. Vector<T> ============
template <typename T>
class Vector
{
protected:
    size_t sz;
    T* pMem;
public:
    Vector(size_t size = 0) : sz(size)
    {
        if (sz > MAX_VECTOR_SIZE) throw out_of_range("Vector size too large");
        pMem = (sz == 0) ? nullptr : new T[sz]();
    }
    Vector(const Vector& v) : sz(v.sz)
    {
        pMem = (sz == 0) ? nullptr : new T[sz];
        std::copy(v.pMem, v.pMem + sz, pMem);
    }
    Vector(Vector&& v) noexcept : sz(v.sz), pMem(v.pMem)
    {
        v.sz = 0; v.pMem = nullptr;
    }
    ~Vector() { delete[] pMem; }

    Vector& operator=(const Vector& v)
    {
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz;
        pMem = (sz == 0) ? nullptr : new T[sz];
        std::copy(v.pMem, v.pMem + sz, pMem);
        return *this;
    }
    Vector& operator=(Vector&& v) noexcept
    {
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz; pMem = v.pMem;
        v.sz = 0; v.pMem = nullptr;
        return *this;
    }

    size_t size() const noexcept { return sz; }
    bool empty() const noexcept { return sz == 0; }

    T& operator[](size_t i) { return pMem[i]; }
    const T& operator[](size_t i) const { return pMem[i]; }
    T& at(size_t i)
    {
        if (i >= sz) throw out_of_range("Index out of range");
        return pMem[i];
    }
    const T& at(size_t i) const
    {
        if (i >= sz) throw out_of_range("Index out of range");
        return pMem[i];
    }

    bool operator==(const Vector& v) const noexcept
    {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; i++) if (!(pMem[i] == v.pMem[i])) return false;
        return true;
    }
    bool operator!=(const Vector& v) const noexcept { return !(*this == v); }

    void push_back(const T& val)
    {
        T* np = new T[sz + 1];
        std::copy(pMem, pMem + sz, np);
        np[sz] = val;
        delete[] pMem; pMem = np; sz++;
    }
    void pop_back()
    {
        if (sz == 0) throw out_of_range("pop_back on empty vector");
        T* np = (sz > 1) ? new T[sz - 1] : nullptr;
        if (sz > 1) std::copy(pMem, pMem + sz - 1, np);
        delete[] pMem; pMem = np; sz--;
    }
    T& back()
    {
        if (sz == 0) throw out_of_range("back on empty vector");
        return pMem[sz - 1];
    }
    const T& back() const
    {
        if (sz == 0) throw out_of_range("back on empty vector");
        return pMem[sz - 1];
    }

    friend ostream& operator<<(ostream& o, const Vector& v)
    {
        for (size_t i = 0; i < v.sz; i++) o << v.pMem[i] << ' ';
        return o;
    }
};

// ============ 2. Stack<T> (композиция: один Vector) ============
template <typename T>
class Stack
{
    Vector<T> v;
public:
    void push(const T& val) { v.push_back(val); }
    T pop()
    {
        if (v.empty()) throw out_of_range("pop from empty stack");
        T val = v.back();
        v.pop_back();
        return val;
    }
    const T& top() const
    {
        if (v.empty()) throw out_of_range("top of empty stack");
        return v.back();
    }
    bool empty() const noexcept { return v.empty(); }
    size_t size() const noexcept { return v.size(); }
};

// ============ 3. Queue<T> (композиция: ДВА стека) ============
template <typename T>
class Queue
{
    Stack<T> inStack, outStack;
public:
    void enqueue(const T& val) { inStack.push(val); }
    T dequeue()
    {
        if (outStack.empty())
        {
            if (inStack.empty()) throw out_of_range("dequeue from empty queue");
            while (!inStack.empty()) outStack.push(inStack.pop());
        }
        return outStack.pop();
    }
    const T& front()
    {
        if (outStack.empty())
        {
            if (inStack.empty()) throw out_of_range("front of empty queue");
            while (!inStack.empty()) outStack.push(inStack.pop());
        }
        return outStack.top();
    }
    bool empty() const noexcept { return inStack.empty() && outStack.empty(); }
    size_t size() const noexcept { return inStack.size() + outStack.size(); }
};

// ============ 4. Translator (shunting-yard Дейкстры) ============
class Translator
{
    static int prec(char op)
    {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }
    static bool isOp(char c) { return c=='+'||c=='-'||c=='*'||c=='/'; }
    static bool isOperand(char c) { return isalnum((unsigned char)c); }

public:
    static Queue<string> Translate(const string& expr)
    {
        Queue<string> out;
        Stack<char> ops;
        for (size_t i = 0; i < expr.size(); i++)
        {
            char c = expr[i];
            if (c == ' ') continue;
            if (isOperand(c))
            {
                out.enqueue(string(1, c));
            }
            else if (c == '(')
            {
                ops.push(c);
            }
            else if (c == ')')
            {
                while (!ops.empty() && ops.top() != '(')
                    out.enqueue(string(1, ops.pop()));
                if (ops.empty()) throw invalid_argument("Mismatched parentheses");
                ops.pop();
            }
            else if (isOp(c))
            {
                while (!ops.empty() && ops.top() != '(' && prec(ops.top()) >= prec(c))
                    out.enqueue(string(1, ops.pop()));
                ops.push(c);
            }
            else throw invalid_argument("Unknown symbol");
        }
        while (!ops.empty())
        {
            char t = ops.pop();
            if (t == '(') throw invalid_argument("Mismatched parentheses");
            out.enqueue(string(1, t));
        }
        return out;
    }

    static string ToRPN(const string& expr)
    {
        Queue<string> q = Translate(expr);
        string res;
        while (!q.empty()) { res += q.dequeue() + ' '; }
        if (!res.empty()) res.pop_back();
        return res;
    }

    static int Evaluate(const string& expr, const map<char,int>& vars = {})
    {
        Queue<string> rpn = Translate(expr);
        Stack<int> st;
        while (!rpn.empty())
        {
            string tok = rpn.dequeue();
            char c = tok[0];
            if (isOperand(c))
            {
                if (isdigit((unsigned char)c)) st.push(c - '0');
                else
                {
                    auto it = vars.find(c);
                    if (it == vars.end()) throw invalid_argument("Undefined variable");
                    st.push(it->second);
                }
            }
            else
            {
                if (st.size() < 2) throw invalid_argument("Invalid expression");
                int b = st.pop();
                int a = st.pop();
                if (c == '+') st.push(a + b);
                else if (c == '-') st.push(a - b);
                else if (c == '*') st.push(a * b);
                else if (c == '/') { if (b == 0) throw invalid_argument("Division by zero"); st.push(a / b); }
            }
        }
        if (st.size() != 1) throw invalid_argument("Invalid expression");
        return st.pop();
    }
};
#endif
