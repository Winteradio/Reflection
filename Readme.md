# Reflection

A C++ library for inspecting types, reading and writing fields, and calling methods at runtime.

| | |
|---|---|
| **Period** | 2023 – 2026 |
| **Tech** | C++17, CMake |
| **Result** | One iterator traverses arrays, sets and maps without a heap allocation. |
| **Details** | [Portfolio page](https://winteradio.github.io/en/reflection.html) |

## Design

- **Registration.** `GENERATE`, `PROPERTY` and `METHOD` populate `TypeInfo`, `PropertyInfo` and `MethodInfo` during static initialization. This lets code discover members at runtime without a separate generator, a feature C++17 lacks.
- **Member names.** Each stored name includes the declaring type, as in `Player::m_hp`, to distinguish fields with the same name in different classes.
- **Inheritance.** Each type has at most one parent, so `Cast` can check the parent chain without `dynamic_cast`.
- **Type checks.** On a type mismatch, `Set` leaves the field unchanged and `Get` returns `nullptr`. `Invoke` rejects an instance unrelated to the method's owner.
- **Container access.** A 64-byte inline buffer holds the underlying iterator so callers can traverse different container types through one interface.

## Example

```cpp
#include <cassert>
#include <iostream>
#include <Reflection/include/Reflection.h>

class Player
{
	GENERATE(Player);
public :
	PROPERTY(m_hp);
	int m_hp = 100;

	METHOD(Heal);
	int Heal(int amount)
	{
		return m_hp += amount;
	}
};

int main()
{
	Player player;
	for (const auto& [name, prop] : player.GetTypeInfo()->GetProperties())
	{
		std::cout << name << '\n';
		prop->Set(player, 50);
	}

	for (const auto& [name, method] : player.GetTypeInfo()->GetMethods())
	{
		std::cout << method->Invoke<int>(player, 25) << '\n'; // 75
	}
}
```

## Build

Tested on Windows with MSVC in Release mode. Use CMake 3.20 or later.

```sh
git clone --recursive https://github.com/Winteradio/Reflection.git
cd Reflection
cmake -S . -B build
cmake --build build --config Release
```

The default build produces a shared library and `build/Release/Demo.exe`. Add `-DLIBRARY_TYPE=STATIC` to the configure command for a static library.

## Limits

- Look up members by their qualified name, such as `GetProperty("Player::m_hp")`.
- Each DLL has its own `TypeInfo` object in a shared build. Compare types with `IsSame` or `==` on the objects, not by pointer.
- Types in an anonymous namespace match only within the source file that defines them.
- `METHOD` cannot register overloads. `PROPERTY` cannot register reference members.
- Members of class templates are registered once an object of that instantiation is created in the code. This is tested on MSVC only ([#25](https://github.com/Winteradio/Reflection/issues/25)).

## Related

[MemoryPool](https://github.com/Winteradio/MemoryPool) uses registered properties to trace pointers during garbage collection.

## License

MIT
