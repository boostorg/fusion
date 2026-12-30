/*=============================================================================
    Copyright (c) 2014 Kohei Takahashi

    Distributed under the Boost Software License, Version 1.0. (See accompanying
    file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
==============================================================================*/

#include <boost/config.hpp>

// adapted/std_tuple.hpp only supports implementations using variadic templates
#if defined(BOOST_NO_CXX11_HDR_TUPLE) || \
    defined(BOOST_NO_CXX11_VARIADIC_TEMPLATES)
#   error "does not meet requirements"
#endif

#include <boost/detail/lightweight_test.hpp>
#include <boost/fusion/adapted/std_tuple.hpp>
#include <boost/fusion/sequence/convert.hpp>
#include <boost/fusion/sequence/intrinsic/value_at.hpp>
#include <boost/fusion/container/vector/vector.hpp>
#include <boost/fusion/container/generation/make_vector.hpp>
#include <tuple>
#include <string>
#include <type_traits>

int main()
{
    using namespace boost::fusion;
    using namespace boost;

    {
        // conversion vector to std tuple
        std::tuple<int, std::string> t = convert<std_tuple_tag>(make_vector(123, std::string("Hola!!!")));
        BOOST_TEST(std::get<0>(t) == 123);
        BOOST_TEST(std::get<1>(t) == "Hola!!!");
    }

    {
        typedef std::tuple<int, const int, int&> tuple_type;
        typedef boost::fusion::vector<int, const int, int&> vector_type;
        static_assert(std::is_same<boost::fusion::result_of::value_at_c<tuple_type, 0>::type, int>::value, "");
        static_assert(std::is_same<boost::fusion::result_of::value_at_c<const tuple_type, 0>::type,
            boost::fusion::result_of::value_at_c<const vector_type, 0>::type>::value, "");
        static_assert(std::is_same<boost::fusion::result_of::value_at_c<const tuple_type, 1>::type, const int>::value, "");
        static_assert(std::is_same<boost::fusion::result_of::value_at_c<const tuple_type, 2>::type, int&>::value, "");
    }

    return boost::report_errors();
}
