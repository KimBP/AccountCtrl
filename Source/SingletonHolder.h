/*
 * SingletonHolder.h
 *
 *  Created on: Jul 26, 2012
 *      Author: kbp
 *
 *      This template constitutes a wrapper around a 'real' class
 *      (client class) that's supposed to be used as singleton.
 *
 *      Requirements to the client class
 *      * The class must declare SingletonHolder as friend
 *      * The class must provide a private Create function taken an argument of
 *        specified ArgType. The return value must be a pointer to the client class
 *      * The class must protect constructor etc. like a singleton normally has to do
 */

#ifndef SINGLETONHOLDER_H_
#define SINGLETONHOLDER_H_


/*
 * class T: class to make to a singleton
 * Type of argument to Instance
 *
 */
template <class T,  typename ArgType>
class SingletonHolder : public T
{
public:
	static T& Instance(ArgType param) {
		if (!pInstance)
		{
			pInstance =  T::Create (param);
		}
		return *pInstance;
	}
	static T& Instance() {
		if (!pInstance)
		{
			pInstance = T::Create();
		}
		return *pInstance;
	}

	static void Destroy() {
		if (pInstance) {
			T::Destroy(pInstance);
		}
		pInstance = 0;
	}

private:
	static T* pInstance;
	SingletonHolder() {};
	virtual ~SingletonHolder();
	SingletonHolder(const SingletonHolder<T,ArgType>&);
	SingletonHolder<T,ArgType>& operator=(const SingletonHolder<T,ArgType>&);
};

template<class T, typename A>
T* SingletonHolder<T,A>::pInstance = 0;


struct EmptyType {};


#endif /* SINGLETONHOLDER_H_ */
