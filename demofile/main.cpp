#include <Log/include/Log.h>
#include <Log/include/LogPlatform.h>
#include <Container/include/HashMap.h>
#include <Container/include/HashSet.h>
#include <Container/include/DynamicArray.h>
#include <Container/include/StaticArray.h>

#include <Reflection.h>

#include <vector>

static bool s_failed = false;

static void Check(const bool condition, const char* message)
{
	if (!condition)
	{
		LOGERROR() << "[Failed] " << message;
		s_failed = true;
	}
}

class IObject
{
	GENERATE(IObject);

	public :
		IObject() : m_Value(-1) {}
		virtual ~IObject() = default;

	public :
		virtual void Hello(const int value)
		{
			LOGINFO() << "Member IObject::Hello " << value;
		};

	public :
		PROPERTY(m_Value);
		int m_Value;

		PROPERTY(m_dArray);
		wtr::DynamicArray<int> m_dArray;

		PROPERTY(m_sArray);
		wtr::StaticArray<int, 10> m_sArray;

		PROPERTY(m_set);
		wtr::HashSet<int> m_set;

		PROPERTY(m_map);
		wtr::HashMap<int, int> m_map;

		PROPERTY(m_vector);
		std::vector<int> m_vector;

		// PROPERTY(m_RefValue);
		// int& m_RefValue = m_Value;

		// The Reference member variable is not supported in the reflection system.
		// The Reference type cannot be properly handled for offset calculation and memory management.
		// Hence, it is commented out to avoid potential issues.

		// This code occurs compilation error C2338: Reflection::PROPERTY : The property cannot be a reference type.
};

class ObjectA : public IObject
{
	GENERATE(ObjectA);

	public :
		ObjectA() : m_Value(1), m_Other(10)	{}
		virtual ~ObjectA() = default;

	public :
		virtual void Hello(const int value)
		{
			LOGINFO() << "Member ObjectA::Hello " << value;
		};

	public :
		PROPERTY(m_Value);
		int m_Value;

		PROPERTY(m_Other);
		int m_Other;
};

class ObjectB : public ObjectA
{
	GENERATE(ObjectB);

	public :
		ObjectB() : m_Value(2) {};

	public :
		static inline int s_callCount = 0;

		METHOD(Hello);
		void Hello(const int value) final
		{
			s_callCount++;
			LOGINFO() << "Member ObjectB::Hello " << value;
		};

		METHOD(ConstHello);
		void ConstHello(const int value1, const float value2) const 
		{
			s_callCount++;
			LOGINFO() << "Member Const Hello " << value1 << " " << value2;
		};

		METHOD(StaticHello);
		static void StaticHello(const float value1) 
		{
			s_callCount++;
			LOGINFO() << "Static Hello " << value1;
		};

		PROPERTY(m_Value);
		int m_Value;
};

class ObjectHolder
{
	GENERATE(ObjectHolder);

public:
	ObjectHolder(): m_MyObject(nullptr)	{}

public:
	PROPERTY(m_MyObject);
	ObjectA* m_MyObject;
};

namespace Test
{
	void Print(const Reflection::PropertyInfo* propertyInfo)
	{
		if (propertyInfo == nullptr)
		{
			LOGERROR() << "The property info is invalid";
			return;
		}

		if (propertyInfo->GetPropertyType() != propertyInfo->GetPropertyType()->GetPureType())
		{
			LOGINFO() << "  Property "
				<< " Type : " << propertyInfo->GetPropertyType()->GetTypeName()
				<< " / Pure Type : " << propertyInfo->GetPropertyType()->GetPureType()->GetTypeName()
				<< " / Name : " << propertyInfo->GetPropertyName();
		}
		else
		{
			LOGINFO() << "  Property "
				<< " Type : " << propertyInfo->GetPropertyType()->GetTypeName()
				<< " / Name : " << propertyInfo->GetPropertyName();
		}

		auto arrayInfo = Reflection::Cast<const Reflection::ArrayPropertyInfo*>(propertyInfo);
		if (nullptr != arrayInfo)
		{
			LOGINFO() << "   Value "
				<< " Type : " << arrayInfo->GetValueType()->GetTypeName();
		}

		auto setInfo = Reflection::Cast<const Reflection::SetPropertyInfo*>(propertyInfo);
		if (nullptr != setInfo)
		{
			LOGINFO() << "   Value "
				<< " Type : " << setInfo->GetValueType()->GetTypeName()
				<< " / Key Type : " << setInfo->GetKeyType()->GetTypeName();
		}

		auto mapInfo = Reflection::Cast<const Reflection::MapPropertyInfo*>(propertyInfo);
		if (nullptr != mapInfo)
		{
			LOGINFO() << "   Value "
				<< " Type : " << mapInfo->GetValueType()->GetTypeName()
				<< " / Key Type : " << mapInfo->GetKeyType()->GetTypeName()
				<< " / Mapped Type : " << mapInfo->GetMappedType()->GetTypeName();
		}
	}

	void Print(const Reflection::MethodInfo* methodInfo)
	{
		if (methodInfo == nullptr)
		{
			LOGERROR() << "The method info is invalid";
			return;
		}

		LOGINFO() << "  Method "
					<< " Type : " << methodInfo->GetMethodType()->GetTypeName()
					<< " / Name : " << methodInfo->GetMethodName();
	}

	void Print(const Reflection::TypeInfo* typeInfo)
	{
		if (typeInfo == nullptr)
		{
			LOGERROR() << "The typeinfo is invalid";
			return;
		}

		if (typeInfo->GetSuperType() == nullptr)
		{
			LOGINFO() << "Type : " << typeInfo->GetTypeName()
						<< " / Super : none";
		}
		else
		{
			LOGINFO() << "Type : " << typeInfo->GetTypeName()
						<< " / Super : " << typeInfo->GetSuperType()->GetTypeName();
		}

		for (const auto& propertyPair : typeInfo->GetProperties())
		{
			Print(propertyPair.second);
		}

		for (const auto& methodPair : typeInfo->GetMethods())
		{
			Print(methodPair.second);
		}
	}

	void ChangeInstanceProperty()
	{
		IObject instance;

		const Reflection::PropertyInfo* propertyInfo = IObject::GetStaticTypeInfo()->GetProperty("IObject::m_Value");
		Check(nullptr != propertyInfo, "Find IObject::m_Value");
		if (propertyInfo != nullptr)
		{
			int* value = propertyInfo->Get<int>(instance);
			Check(nullptr != value && -1 == *value, "Get the default value");
			if (value != nullptr)
			{
				LOGINFO() << "IObject Value : " << *value;
			}

			propertyInfo->Set(instance, 2);
			Check(2 == instance.m_Value, "Set the value");

			LOGINFO() << "IObject Changed Value : " << instance.m_Value;
		}
	}

	void ChangeConstantInstanceProperty()
	{
		const IObject constInstance;

		const Reflection::PropertyInfo* propertyInfo = IObject::GetStaticTypeInfo()->GetProperty("IObject::m_Value");
		Check(nullptr != propertyInfo, "Find IObject::m_Value");
		if (propertyInfo != nullptr)
		{
			const int* value = propertyInfo->Get<int>(constInstance);
			Check(nullptr != value && -1 == *value, "Get the value from the const instance");
			if (value != nullptr)
			{
				LOGINFO() << "const IObject Value : " << *value;
			}
		}
	}

	void ChangePointerProperty()
	{
		ObjectHolder holder;

		const Reflection::PropertyInfo* propertyInfo = ObjectHolder::GetStaticTypeInfo()->GetProperty("ObjectHolder::m_MyObject");
		Check(nullptr != propertyInfo, "Find ObjectHolder::m_MyObject");
		if (propertyInfo != nullptr)
		{
			LOGINFO() << "ObjectHolder change value(nullptr) to the Object B*";
			ObjectB objectB;
			propertyInfo->Set(holder, &objectB);
			Check(&objectB == holder.m_MyObject, "Set the ObjectB pointer");
			if (nullptr == holder.m_MyObject)
			{
				return;
			}
			holder.m_MyObject->Hello(456);

			LOGINFO() << "ObjectHolder change value(ObjectB*) to the Object A*";
			ObjectA objectA;
			propertyInfo->Set(holder, &objectA);
			Check(&objectA == holder.m_MyObject, "Set the ObjectA pointer");
			if (nullptr == holder.m_MyObject)
			{
				return;
			}
			holder.m_MyObject->Hello(234);

			LOGINFO() << "ObjectHolder get value(ObjectA*) as the IObject*";
			ObjectA* pointerA = propertyInfo->Get<ObjectA*>(holder);
			Check(&objectA == pointerA, "Get the ObjectA pointer");
			if (pointerA != nullptr)
			{
				pointerA->Hello(123);
			}
		}
	}

	void GetPropertyVirtualFunction()
	{
		ObjectB objectB;
		ObjectHolder holder;
		holder.m_MyObject = &objectB;

		const Reflection::PropertyInfo* propertyInfo = ObjectHolder::GetStaticTypeInfo()->GetProperty("ObjectHolder::m_MyObject");
		Check(nullptr != propertyInfo, "Find ObjectHolder::m_MyObject");
		if (propertyInfo != nullptr)
		{
			ObjectA* parentType = propertyInfo->Get<ObjectA*>(holder);
			Check(&objectB == parentType, "Get the pointer as the declared type");
			if (parentType != nullptr)
			{
				LOGINFO() << "ObjectHolder Get ObjectA Value : " << parentType->m_Value;
				parentType->Hello(123);
			}

			// Get checks the declared type (ObjectA*), so asking for a child type returns nullptr.
			ObjectB* childType = propertyInfo->Get<ObjectB*>(holder);
			Check(nullptr == childType, "Refuse the pointer as a child type");
			if (childType != nullptr)
			{
				LOGINFO() << "ObjectHolder Get ObjectB Value : " << childType->m_Value;
				childType->Hello(123);
			}
		}
	}

	void Print()
	{
		LOGINFO() << "[ Print Type Info ]";

		for (const auto& typePair : Reflection::TypeManager::GetHandle().GetTypeMap())
		{
			Print(typePair.second);
		}

		LOGINFO() << " ";
	}

	void Property()
	{
		LOGINFO() << "[ Test Property ]";
		
		ChangeInstanceProperty();
		ChangeConstantInstanceProperty();
		ChangePointerProperty();
		GetPropertyVirtualFunction();

		LOGINFO() << " ";
	}

	void Cast()
	{
		LOGINFO() << "[ Test Type Casting ]";

		IObject* objectA = new ObjectA;
		IObject* objectB = new ObjectB;

		ObjectB* wrongB = Reflection::Cast<ObjectB*>(objectA);
		Check(nullptr == wrongB, "Refuse to cast ObjectA to ObjectB");
		if (nullptr == wrongB)
		{
			LOGINFO() << "Failed to cast the ObjectA(ObjectA) to ObjectB";
		}

		ObjectB* castB = Reflection::Cast<ObjectB*>(objectB);
		Check(nullptr != castB && 2 == castB->m_Value, "Cast IObject to ObjectB");
		if (nullptr != castB)
		{
			LOGINFO() << "Succeed to cast the IObject(ObjectB) to the ObjectB : " << castB->m_Value;
		}

		ObjectA* castA = Reflection::Cast<ObjectA*>(objectB);
		Check(nullptr != castA && 1 == castA->m_Value, "Cast IObject to ObjectA");
		if (nullptr != castA)
		{
			LOGINFO() << "Succeed to cast the ObjectB(ObjectB) to the ObjectA : " << castA->m_Value;
		}

		/**
		 * Compile Error
		int value = 100;
		IObject* castInt = Reflection::Cast<IObject*>(&value);
		if (nullptr == castInt)
		{
			LOGINFO() << "Failed to cast the int(100) to IObject*";
		}
		*/

		LOGINFO() << " ";
	}

	void Invoke()
	{
		LOGINFO() << "[ Test Method Invoke ]";

		ObjectB value;

		const Reflection::TypeInfo* typeInfo = value.GetTypeInfo();
		Check(nullptr != typeInfo, "Find the ObjectB type");
		if (nullptr == typeInfo)
		{
			return;
		}

		const Reflection::MethodInfo* hello = typeInfo->GetMethod("ObjectB::Hello");
		const Reflection::MethodInfo* constHello = typeInfo->GetMethod("ObjectB::ConstHello");
		const Reflection::MethodInfo* staticHello = typeInfo->GetMethod("ObjectB::StaticHello");

		const int callCount = ObjectB::s_callCount;

		if (nullptr != hello)
		{
			hello->Invoke<void>(value, 10);
		}

		if (nullptr != constHello)
		{
			constHello->Invoke<void>(value, 10, 0.5f);
		}

		if (nullptr != staticHello)
		{
			staticHello->Invoke<void>(value, 0.5f);
		}

		Check(callCount + 3 == ObjectB::s_callCount, "Invoke the three methods");

		LOGINFO() << " ";
	}
};

void Container()
{
	IObject test;
	test.m_dArray = { 1,2,3,4,5,6,7,7,8 };
	test.m_vector = { 1,2,3,4,5,6,7,7,8 };

	{
		const auto* typeInfo = Reflection::TypeInfo::Get<IObject>();
		Check(nullptr != typeInfo, "Find the IObject type");
		if (nullptr == typeInfo)
		{
			return;
		}

		const auto* propertyInfo = typeInfo->GetProperty("IObject::m_dArray");
		Check(nullptr != propertyInfo, "Find the array property");
		if (nullptr == propertyInfo)
		{
			return;
		}

		const auto* arrayPropertyInfo = Reflection::Cast<const Reflection::ArrayPropertyInfo*>(propertyInfo);
		Check(nullptr != arrayPropertyInfo, "Cast to the array property");
		if (nullptr == arrayPropertyInfo)
		{
			return;
		}

		auto beginItr = arrayPropertyInfo->begin(&test.m_dArray);
		auto endItr = arrayPropertyInfo->end(&test.m_dArray);
		size_t index = 0;
		for (auto itr = beginItr; itr != endItr; itr++)
		{
			const int value = *static_cast<const int*>(itr.get());
			Check(index < test.m_dArray.Size() && test.m_dArray[index] == value, "Read the element of m_dArray");
			LOGINFO() << value;
			index++;
		}
		Check(test.m_dArray.Size() == index, "Visit every element of m_dArray");
	}

	{
		const auto* typeInfo = Reflection::TypeInfo::Get<IObject>();
		Check(nullptr != typeInfo, "Find the IObject type");
		if (nullptr == typeInfo)
		{
			return;
		}

		const auto* propertyInfo = typeInfo->GetProperty("IObject::m_vector");
		Check(nullptr != propertyInfo, "Find the array property");
		if (nullptr == propertyInfo)
		{
			return;
		}

		const auto* arrayPropertyInfo = Reflection::Cast<const Reflection::ArrayPropertyInfo*>(propertyInfo);
		Check(nullptr != arrayPropertyInfo, "Cast to the array property");
		if (nullptr == arrayPropertyInfo)
		{
			return;
		}

		auto beginItr = arrayPropertyInfo->begin(&test.m_vector);
		auto endItr = arrayPropertyInfo->end(&test.m_vector);
		size_t index = 0;
		for (auto itr = beginItr; itr != endItr; itr++)
		{
			const int value = *static_cast<const int*>(itr.get());
			Check(index < test.m_vector.size() && test.m_vector[index] == value, "Read the element of m_vector");
			LOGINFO() << value;
			index++;
		}
		Check(test.m_vector.size() == index, "Visit every element of m_vector");
	}
}

int MAIN()
{
	Log::Init(1024, Log::Enum::eMode_Print, Log::Enum::eLevel_Time | Log::Enum::eLevel_Type);
	LOGINFO() << "|| Reflection Test ||";
	LOGINFO() << " ";

	Test::Print();
	Test::Cast();
	Test::Property();
	Test::Invoke();

	Container();

	LOGINFO() << (s_failed ? "Reflection Test failed" : "Reflection Test passed");

	system("pause");

	return s_failed ? 1 : 0;
}