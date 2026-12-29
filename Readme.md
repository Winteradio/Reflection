# Reflection

A C++ library for inspecting types, reading and writing fields, and calling methods at runtime.

| | |
|---|---|
| **Period** | 2023 – 2026 |
| **Tech** | C++17, CMake |
| **Result** | One iterator traverses arrays, sets and maps without a heap allocation. |
| **Details** | [Portfolio page](https://winteradio.github.io/en/reflection.html) |

## Design

### Registration

- `GENERATE`, `PROPERTY`, and `METHOD` fill `TypeInfo`, `PropertyInfo`, and `MethodInfo` during static initialization
- No separate code generator is needed

### Names and Inheritance

- A member name includes its declaring type, as in `Player::m_hp`, so equal names in different classes do not collide
- Each type has at most one parent, so `Cast` follows the parent chain without `dynamic_cast`

### Type Checks

- `Set` leaves the field unchanged on a type mismatch
- `Get` returns `nullptr` on a type mismatch
- `Invoke` rejects an instance unrelated to the owner of the method

### Container Access

- One iterator interface covers arrays, sets, and maps
- A 64-byte inline buffer holds the real iterator, so there is no heap allocation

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

- Requires CMake 3.20 or later
- Tested on Windows (MSVC) and Linux (GCC 13, Clang 18)
- The first configure downloads googletest

```sh
git clone https://github.com/Winteradio/Reflection.git
cd Reflection
git submodule update --init
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release
```

Do not use `--recursive`. The build only uses the submodules at the top level.

The tests are in `demofile` and build as `Demo`.

| Option | Effect |
|---|---|
| `-DCMAKE_BUILD_TYPE=Release` | Release build on Linux |
| `-DREFLECTION_DEMO_FILE=OFF` | Skip the tests and the googletest download |
| `-DLIBRARY_TYPE=STATIC` | Build a static library (default: `SHARED`) |

## Limits

### Members

- Look up members by the qualified name, such as `GetProperty("Player::m_hp")`
- `METHOD` cannot register overloads
- `PROPERTY` cannot register reference members

### Types

- Each DLL has its own `TypeInfo` object, so compare types with `IsSame` or `==` on the objects, not by pointer
- Types in an anonymous namespace match only within their own source file
- Members of a class template are registered once an object of that instantiation is created in the code

## Related

| Repository | Relation |
|---|---|
| [MemoryPool](https://github.com/Winteradio/MemoryPool) | Traces pointers through the registered properties during garbage collection |
| [ECS](https://github.com/Winteradio/ECS-with-Scene-and-Node), [Game-Engine](https://github.com/Winteradio/Game-Engine) | Use the type information |

## License

MIT
