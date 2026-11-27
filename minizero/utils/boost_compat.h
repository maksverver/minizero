// This file contains backwards-compatible definitions for features that were
// removed from the latest version of Boost (1.92.0 as of writing).

#pragma once

#include <boost/version.hpp>
#include <boost/asio.hpp>
#include <utility>

// deadline_timer is deprecated; the header still exists but was removed from
// boost/asio.hpp in Boost 1.89
#include <boost/asio/deadline_timer.hpp>

#define BOOST_VERSION_1_87 108700

#if BOOST_VERSION >= BOOST_VERSION_1_87

#include <boost/asio/io_context.hpp>

namespace boost::asio {

// io_service was removed in Asio 1.33.0 / Boost 1.87
// (before that, it was a typedef of io_context)
struct io_service : public boost::asio::io_context {
    // inherit base class constructors
    using boost::asio::io_context::io_context;

    // executor_work_guard was introduced in Asio 1.12.0 / Boost 1.66
    // io_service::work was removed in Asio 1.33.0 / Boost 1.87
    struct work : public boost::asio::executor_work_guard<boost::asio::io_context::executor_type> {
        explicit work(boost::asio::io_context& io)
            : boost::asio::executor_work_guard<boost::asio::io_context::executor_type>(io.get_executor()) {}
    };
};

}  // namespace boost::asio

#else  // BOOST_VERSION < BOOST_VERSION_1_87

#include <boost/asio/io_service.hpp>

#endif

namespace boost_compat {

// asio::dispatch() was introduced in Boost 1.66.
// strand::dispatch() was removed in Asio 1.33.0 / Boost 1.87
template <typename Strand, typename Handler>
void dispatch(Strand& strand, Handler&& handler)
{
#if BOOST_VERSION >= BOOST_VERSION_1_87
    boost::asio::dispatch(strand, std::forward<Handler>(handler));
#else
    strand.dispatch(std::forward<Handler>(handler));
#endif
}

}  //namespace boost_compat
