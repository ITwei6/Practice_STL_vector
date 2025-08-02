#include <iostream>
#include<assert.h>
/*vector模拟的是一个可变长数组，里面可以存储各种类型，所以需要使用模板*/
/*vector里面存储的是三个指向一段空间的指针start指向该空间的其实位置，end指向该空间的最后一个有效数据的后面位置
end_stroage指向的是该空间的最终容量的后面位置*/
#include <vector>
#include <string>
template<class T>//在类定义之前使用
class Vector
{
public:typedef T* iterator;//迭代器类似于指针，只不过名字需要叫做iterator
private:
	iterator _start;//指向存储T类型数据空间的起始位置
	iterator _finish;//指向存储T类型数据空间的最后一个有效数据的后一位
	iterator _endstorage;//指向存储T类型数据空间的容量最后一位
public:
	/*最常用的是无参构造,只需要将指针都置为空即可*/
	Vector() :_start(nullptr),
		_finish(nullptr),
		_endstorage(nullptr)
	{
	}

	/*拷贝构造，用一个已经存在对象来构造新对象，跟string类似，先为新对象申请开辟和v对象一样大的空间
	然后将数据拷贝进去，最后确保新对象的字段要一致*/
	Vector(const Vector<T>& v)
	{
		//首先申请一块跟v对象一样大的空间
		_start = new T[v.capacity()];
		//然后将v对象中的数据都拷贝过去,这里是一个隐藏的深度拷贝
		for (int i = 0; i < v.capacity; i++)
		{
			_start[i] = v._start[i];//利用自定义类型的赋值重载函数进行深度拷贝
		}
		//memcpy(_start, v._start, sizeof(T) * v.size());
		//最后保证新对象的字段要一致
		_finish = _start + v.size();
		_endstorage = _start + v.capacity();
	}
	/*赋值运算符重新，就是两个已存在的对象之间进行赋值v1=v
	本质就是v1对象要重新开辟一块和v对象一样大的空间和数据，然后原来v1对象的空间释放掉
	可以跟string类型，先创建一个temp对象空间，然后将v对象数据拷贝进去，然后释放原有空间，将新空间交给
	v1对象管理
	不过这里有更好的办法，那就是v1不就是想要一块跟v对象一样的空间和数据么，那么直接让v1管理v对象的形参
	空间数据，而v对象的形参则管理v1原本的空间数据，当函数结束，形参就释放掉，那么原本v1对象的空间就释放掉了
	*/
	void Swap(Vector<T>& v)
	{
		std::swap(_start, v._start);
		std::swap(_finish, v._finish);
		std::swap(_endstorage, v._endstorage);
	}
	Vector<T>& operator=(Vector<T> v)//这里不能传引用
	{
		Swap(v);//将v1对象管理形参v对象的空间，形参v对象管理v1对象的空间，当形参释放掉时，源对象空间就释放
		return *this;
	}
	size_t size()const//将this指针转换为const Vector<int>
	{
		return _finish - _start;//空间中的有效数据大小为end-start
	}
	size_t capacity()const//将this指针转换为const Vector<int>
	{
		return _endstorage - _start;//空间中的有效容量大小为endstorage-start
	}
	/*遍历访问：下标[]访问，迭代器访问*/
	Vector<T>& operator[](size_t pos)
	{
		//首先确保访问的位置是合法的
		assert(pos < size());
		return _start[pos];
	}
	iterator begin()
	{
		return _start;
	}
	iterator end()
	{
		return _finish;
	}
	/*在插入数据之前可能要进行扩容*/
	void reserve(size_t n)
	{
		if (n > capacity())//要预存的大小比实际容量大就要扩容
		{
			size_t sz = size();//这里先保存一个原先对象空间的数据的大小，因为后面原先空间释放掉后，重新
			//获取的大小就不是原先对象的大小了
			//首先开辟一个大小为n的临时空间对象
			T* temp = new T[n];
			//将原来对象中的数据都拷贝到新空间中
			for (int i = 0; i < sz; i++)
			{
				temp[i] = _start[i];//利用自定义类型中的赋值重载函数进行深度拷贝;
			}
			//memcpy(temp, _start, sizeof(T) * size());
			//将原先的空间释放掉
			if (_start)
			{
				delete[]_start;
			}
			//然后将新空间交给该对象重新关联
			_start = temp;
			//将对象的字段大小都重新设置
			_finish = _start + sz;//有效数据的位置
			_endstorage = _start + n;//新容量的位置
		}
	}
	/*插入数据，尾插push_back，insert*/
	void push_back(const T& val)
	{
		//插入之前判断容量是否达到临界值，再插入一个数据就需要扩容了
		if (_finish == _endstorage)
		{
			//如果对象是一个空对象，当开始插入时大小和容量都为0，这个时候就直接扩容4个空间即可，其他情况扩容2倍
			reserve(capacity() == 0 ? 4 : 2 * capacity());
		}
		//扩容完后，就可以在后面直接插入数据,并将大小增加一个
		*_finish = val;
		_finish++;
	}
	//从某个位置pos插入一个数据val，这里位置是根据地址来判断
	iterator insert(iterator pos, const T& val)
	{
		//首先确保插入的位置是合法位置
		assert(pos >= _start && pos <= _finish);
		//再判断插入时容量是否到达临界值
		if (_finish == _endstorage)
		{
			size_t len = pos - _start;//pos地址距离start地址多长,用来在新空间找到pos位置
			reserve(capacity() == 0 ? 4 : 2 * capacity());//扩容
			/*要注意扩容后，pos地址空间就已经被释放掉了，就是一个野指针了，没有用了
			需要重新恢复pos位置，在新空间中重新找到到pos位置*/
			pos = _start + len;//在新空间重新找到迭代器pos位置
		}
		//然后就是从后往前挪动数据
		iterator end = _finish - 1;//最后一个数据的地址,finish是指向最后一个元素的后一个位置
		while (end >= pos)
		{
			*(end + 1) = *end;
			end--;
		}
		//挪动完后将数据插入到pos位置
		*pos = val;
		_finish++;//将大小增加一个
		return pos;//返回插入的地址，用来给外部访问新空间的pos位置插入的数据
	}
	/*删除一个数据erase，从某个位置删除一个数据,返回的是删除位置后一个元素地址*/
	iterator erase(iterator pos)
	{
		//首先确保删除的位置是合法位置
		assert(pos >= _start && pos <= _finish && _start);
		//然后从pos+1位置往前挪动数据，一直挪动到最后
		iterator end = pos + 1;
		while (end <= _finish)
		{
			*(end - 1) = *end;
			end++;
		}
		//挪动完数据就说明将数据删除掉了，将对应的大小减一
		_finish--;
		return pos;
	}
	void pop_back()
	{
		erase(--end());
	}
	//修改对象的大小,申请空间并初始化
	void resize(size_t n, const T& val = T())
	{
		//给定的值默认给个缺省值，默认会调用对应的构造函数int()是0，A()就调用A的默认构造
		if (n < size())
		{
			//如果重新设置的大小小于原先的大小，则需要将原先的大小改成小的，但容量不变
			_finish = _start + n;
		}
		else
		{
			//如果重新设置的大小大于原先的大小，则可能需要扩容
			reserve(n);//如果n<capacity则不会扩容，如果n>capacity则会扩容
			//扩容完后就需要对多出的空间进行初始化填值
			while (_finish < _start + n)
			{
				*(_finish) = val;
				_finish++;
			}
		}
	}
	void Print()
	{
		std::cout << "Size:" << size() << std::endl;
		std::cout << "Capacity:" << capacity() << std::endl;
		for (int i = 0; i < size(); i++)
		{
			std::cout << _start[i] << std::endl;
		}
	}

};

#include<list>
int main()
{
	/*Vector<int> v1;
	v1.push_back(1);
	v1.push_back(2);
	v1.push_back(3);
	v1.push_back(4);
	v1.push_back(5);
	Vector<int> v2(v1);
	v2.Print();
	Vector<int> v3;
	v3.push_back(10);
	v3.push_back(20);
	v3.push_back(30);
	v3.Print();
	v1 = v3;
	v1.Print();*/
	//Vector<int> v;
	//Vector<int>::iterator pos=v.insert(v.begin(), 1);
	//std::cout << *pos;
	////v.insert(v.begin()+1, 2);
	//v.Print();
	/*Vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	v.push_back(5);
	v.Print();
	v.erase(v.begin());
	v.Print();
	v.erase(v.begin());
	v.erase(v.begin());
	v.erase(v.begin());
	v.Print()*/;
	/*Vector<int> v;
	v.push_back(1);
	v.push_back(1);
	v.push_back(1);
	v.push_back(1);
	v.push_back(1);
	v.push_back(1);
	v.Print();
	v.resize(2);
	v.Print();*/
	/*std::vector<int> v;
	std::cout << v.capacity() << std::endl;
	std::string str;
	std::cout << str.capacity() << std::endl;*/
	/*Vector<std::string> v;
	v.push_back("111111");
	v.push_back("222222");
	v.push_back("333333");
	v.push_back("444444");
	v.Print();
	v.push_back("555555");
	v.Print();*/
	/*int* arr = new int[10];
	for (int i = 0; i < 10; i++)
	{
		arr[i] = i;
	*/
	std::list<int> ls = { 1,2,3,4 };
	std::list<int>::iterator it = ls.begin();
	while (it != ls.end())
	{
		std::cout << *it << std::endl;
		it++;
	}



	return 0;
}