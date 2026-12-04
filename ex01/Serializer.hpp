#ifndef SERIALIZER_HPP
# define SERIALIZER_HPP

# include <stdint.h> // Wichtig für C++98 (<cstdint> gibt es erst ab C++11)
# include "Data.hpp"

class Serializer {
	private:
		Serializer();
		Serializer(const Serializer& src);
		Serializer& operator=(const Serializer& rhs);
		~Serializer();

	public:
		static uintptr_t	serialize(Data* ptr);
		static Data*		deserialize(uintptr_t raw);
};

#endif
