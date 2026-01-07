#ifndef SORTEDARR_H
#define SORTEDARR_H



template<class T>
class sortedArr{
public:
    sortedArr(int max=1);
    ~sortedArr();
    T at(int pos);
    void insert(T value);
private:
    int size,maxSize;
    T* data;
};

template<class T>
inline sortedArr<T>::sortedArr(int max):size(0),maxSize(max)
{
    data = new T[max];
}

template<class T>
inline sortedArr<T>::~sortedArr()
{
    delete []data;
}

template<class T>
inline T sortedArr<T>::at(int pos)
{
    return data[pos];
}

template<class T>
inline void sortedArr<T>::insert(T value)
{
    data[size++]=value;
    T temp;
    for(int i=size-1;i>0;i--){
        if(data[i-1]<data[i]){
            temp = data[i];
            data[i]= data[i-1];
            data[i-1]=temp;
        }
    }
}



#endif // SORTEDARR_H
