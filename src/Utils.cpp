#include "Utils.h"
#include <cctype>
#include <functional>

namespace Reflection
{
	namespace Utils
	{
#if defined(_WIN32)
		const std::string GetName(const std::string& rawClassName)
		{
			std::string className;
			
			static const std::string first = "<";
			static const std::string last = ">(void)";
			static const std::string strClass = "class ";
			static const std::string strStruct = "struct ";
			
			const size_t firstPos = rawClassName.find(first);
			const size_t lastPos = rawClassName.rfind(last);
			
			if (firstPos == std::string::npos || lastPos == std::string::npos)
			{
				return "";
			}
			
			className = rawClassName.substr(firstPos + first.size(), lastPos - firstPos - first.size());
			
			for (const std::string& keyword : { strClass, strStruct })
			{
				size_t pos = className.find(keyword);
				while (pos != std::string::npos)
				{
					// Keep names that only end with the keyword, like Subclass.
					const bool isWhole = 0 == pos || (!std::isalnum(static_cast<unsigned char>(className[pos - 1])) && '_' != className[pos - 1]);
					if (isWhole)
					{
						className.erase(pos, keyword.length());
					}
					else
					{
						pos += keyword.length();
					}

					pos = className.find(keyword, pos);
				}
			}

			return className;
		}
#else
		const std::string GetName(const std::string& rawClassName)
		{
			std::string className;
			
#if defined(__clang__)
			static const std::string first = "[T = ";
#else
			static const std::string first = "[with T = ";
#endif
			static const std::string last = "]";
			
			const size_t firstPos = rawClassName.find(first);
			const size_t lastPos = rawClassName.rfind(last);
			
			if (firstPos == std::string::npos || lastPos == std::string::npos)
			{
				return "";
			}
			
			className = rawClassName.substr(firstPos + first.size(), lastPos - firstPos - first.size());
			
			return className;
		}
#endif

		size_t GetHash(const std::string& signature, const void* address)
		{
			// Anonymous namespace types in different files share a signature, so only their address is unique.
			if (signature.find("anonymous") != std::string::npos)
			{
				return reinterpret_cast<size_t>(address);
			}

			return std::hash<std::string>()(signature);
		}
	}
}