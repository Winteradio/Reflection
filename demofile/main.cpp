#include <gtest/gtest.h>

#include <Log/include/Log.h>
#include <Container/include/HashMap.h>
#include <Container/include/HashSet.h>
#include <Container/include/DynamicArray.h>
#include <Container/include/StaticArray.h>

#include <Reflection.h>

#include <vector>

class LogEnvironment : public ::testing::Environment
{
	public :
		void SetUp() override
		{
			Log::Init(1024, Log::Enum::eMode_Print, Log::Enum::eLevel_Time | Log::Enum::eLevel_Type);
		}
};

static ::testing::Environment* const s_logEnvironment = ::testing::AddGlobalTestEnvironment(new LogEnvironment);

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

static void Print(const Reflection::PropertyInfo* propertyInfo)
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

static void Print(const Reflection::MethodInfo* methodInfo)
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

static void Print(const Reflection::TypeInfo* typeInfo)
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

TEST(TypeInfo, Registration)
{
	for (const auto& typePair : Reflection::TypeManager::GetHandle().GetTypeMap())
	{
		Print(typePair.second);
	}

	for (const Reflection::TypeInfo* typeInfo : { IObject::GetStaticTypeInfo(), ObjectA::GetStaticTypeInfo(), ObjectB::GetStaticTypeInfo(), ObjectHolder::GetStaticTypeInfo() })
	{
		const auto& typeMap = Reflection::TypeManager::GetHandle().GetTypeMap();
		const auto itr = typeMap.find(typeInfo->GetTypeHash());
		ASSERT_NE(itr, typeMap.end()) << typeInfo->GetTypeName();
		EXPECT_EQ(itr->second, typeInfo);
	}

	EXPECT_EQ(IObject::GetStaticTypeInfo()->GetSuperType(), nullptr);
	EXPECT_EQ(ObjectA::GetStaticTypeInfo()->GetSuperType(), IObject::GetStaticTypeInfo());
	EXPECT_EQ(ObjectB::GetStaticTypeInfo()->GetSuperType(), ObjectA::GetStaticTypeInfo());

	for (const char* name : { "IObject::m_Value", "IObject::m_dArray", "IObject::m_sArray", "IObject::m_set", "IObject::m_map", "IObject::m_vector" })
	{
		EXPECT_NE(IObject::GetStaticTypeInfo()->GetProperty(name), nullptr) << name;
	}

	// The properties of the parents are registered in the child too
	for (const char* name : { "IObject::m_Value", "ObjectA::m_Value", "ObjectA::m_Other", "ObjectB::m_Value" })
	{
		EXPECT_NE(ObjectB::GetStaticTypeInfo()->GetProperty(name), nullptr) << name;
	}

	for (const char* name : { "ObjectB::Hello", "ObjectB::ConstHello", "ObjectB::StaticHello" })
	{
		EXPECT_NE(ObjectB::GetStaticTypeInfo()->GetMethod(name), nullptr) << name;
	}

	EXPECT_NE(ObjectHolder::GetStaticTypeInfo()->GetProperty("ObjectHolder::m_MyObject"), nullptr);
}

TEST(TypeInfo, Cast)
{
	ObjectA instanceA;
	ObjectB instanceB;
	IObject* objectA = &instanceA;
	IObject* objectB = &instanceB;

	EXPECT_EQ(Reflection::Cast<ObjectB*>(objectA), nullptr);

	ObjectB* castB = Reflection::Cast<ObjectB*>(objectB);
	ASSERT_NE(castB, nullptr);
	EXPECT_EQ(castB->m_Value, 2);

	ObjectA* castA = Reflection::Cast<ObjectA*>(objectB);
	ASSERT_NE(castA, nullptr);
	EXPECT_EQ(castA->m_Value, 1);

	/**
	 * Compile Error
	int value = 100;
	IObject* castInt = Reflection::Cast<IObject*>(&value);
	*/
}

TEST(Property, ChangeInstance)
{
	IObject instance;

	const Reflection::PropertyInfo* propertyInfo = IObject::GetStaticTypeInfo()->GetProperty("IObject::m_Value");
	ASSERT_NE(propertyInfo, nullptr);

	const int* value = propertyInfo->Get<int>(instance);
	ASSERT_NE(value, nullptr);
	EXPECT_EQ(*value, -1);

	propertyInfo->Set(instance, 2);
	EXPECT_EQ(instance.m_Value, 2);
}

TEST(Property, GetFromConstInstance)
{
	const IObject constInstance;

	const Reflection::PropertyInfo* propertyInfo = IObject::GetStaticTypeInfo()->GetProperty("IObject::m_Value");
	ASSERT_NE(propertyInfo, nullptr);

	const int* value = propertyInfo->Get<int>(constInstance);
	ASSERT_NE(value, nullptr);
	EXPECT_EQ(*value, -1);
}

TEST(Property, ChangePointer)
{
	ObjectHolder holder;

	const Reflection::PropertyInfo* propertyInfo = ObjectHolder::GetStaticTypeInfo()->GetProperty("ObjectHolder::m_MyObject");
	ASSERT_NE(propertyInfo, nullptr);

	ObjectB objectB;
	const int callCount = ObjectB::s_callCount;
	propertyInfo->Set(holder, &objectB);
	ASSERT_EQ(holder.m_MyObject, &objectB);
	holder.m_MyObject->Hello(456);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 1);

	ObjectA objectA;
	propertyInfo->Set(holder, &objectA);
	ASSERT_EQ(holder.m_MyObject, &objectA);
	holder.m_MyObject->Hello(234);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 1);

	EXPECT_EQ(propertyInfo->Get<ObjectA*>(holder), &objectA);
}

TEST(Property, GetPointerAsDeclaredType)
{
	ObjectB objectB;
	ObjectHolder holder;
	holder.m_MyObject = &objectB;

	const Reflection::PropertyInfo* propertyInfo = ObjectHolder::GetStaticTypeInfo()->GetProperty("ObjectHolder::m_MyObject");
	ASSERT_NE(propertyInfo, nullptr);

	ObjectA* parentType = propertyInfo->Get<ObjectA*>(holder);
	ASSERT_EQ(parentType, &objectB);
	EXPECT_EQ(parentType->m_Value, 1);

	const int callCount = ObjectB::s_callCount;
	parentType->Hello(123);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 1);

	// Get checks the declared type (ObjectA*), so asking for a child type returns nullptr.
	EXPECT_EQ(propertyInfo->Get<ObjectB*>(holder), nullptr);
}

TEST(Method, Invoke)
{
	ObjectB value;

	const Reflection::TypeInfo* typeInfo = value.GetTypeInfo();
	ASSERT_NE(typeInfo, nullptr);

	const Reflection::MethodInfo* hello = typeInfo->GetMethod("ObjectB::Hello");
	const Reflection::MethodInfo* constHello = typeInfo->GetMethod("ObjectB::ConstHello");
	const Reflection::MethodInfo* staticHello = typeInfo->GetMethod("ObjectB::StaticHello");
	ASSERT_NE(hello, nullptr);
	ASSERT_NE(constHello, nullptr);
	ASSERT_NE(staticHello, nullptr);

	const int callCount = ObjectB::s_callCount;

	hello->Invoke<void>(value, 10);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 1);

	constHello->Invoke<void>(value, 10, 0.5f);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 2);

	staticHello->Invoke<void>(value, 0.5f);
	EXPECT_EQ(ObjectB::s_callCount, callCount + 3);
}

TEST(ArrayProperty, DynamicArray)
{
	IObject test;
	test.m_dArray = { 1,2,3,4,5,6,7,7,8 };

	const Reflection::TypeInfo* typeInfo = Reflection::TypeInfo::Get<IObject>();
	ASSERT_NE(typeInfo, nullptr);

	const Reflection::PropertyInfo* propertyInfo = typeInfo->GetProperty("IObject::m_dArray");
	ASSERT_NE(propertyInfo, nullptr);

	const auto* arrayPropertyInfo = Reflection::Cast<const Reflection::ArrayPropertyInfo*>(propertyInfo);
	ASSERT_NE(arrayPropertyInfo, nullptr);

	auto beginItr = arrayPropertyInfo->begin(&test.m_dArray);
	auto endItr = arrayPropertyInfo->end(&test.m_dArray);
	size_t index = 0;
	for (auto itr = beginItr; itr != endItr; itr++)
	{
		ASSERT_LT(index, test.m_dArray.Size());
		EXPECT_EQ(*static_cast<const int*>(itr.get()), test.m_dArray[index]) << "Index : " << index;
		index++;
	}
	EXPECT_EQ(index, test.m_dArray.Size());
}

TEST(ArrayProperty, Vector)
{
	IObject test;
	test.m_vector = { 1,2,3,4,5,6,7,7,8 };

	const Reflection::TypeInfo* typeInfo = Reflection::TypeInfo::Get<IObject>();
	ASSERT_NE(typeInfo, nullptr);

	const Reflection::PropertyInfo* propertyInfo = typeInfo->GetProperty("IObject::m_vector");
	ASSERT_NE(propertyInfo, nullptr);

	const auto* arrayPropertyInfo = Reflection::Cast<const Reflection::ArrayPropertyInfo*>(propertyInfo);
	ASSERT_NE(arrayPropertyInfo, nullptr);

	auto beginItr = arrayPropertyInfo->begin(&test.m_vector);
	auto endItr = arrayPropertyInfo->end(&test.m_vector);
	size_t index = 0;
	for (auto itr = beginItr; itr != endItr; itr++)
	{
		ASSERT_LT(index, test.m_vector.size());
		EXPECT_EQ(*static_cast<const int*>(itr.get()), test.m_vector[index]) << "Index : " << index;
		index++;
	}
	EXPECT_EQ(index, test.m_vector.size());
}
