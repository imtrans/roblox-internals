#pragma once

#include <Windows.h>

#include <unordered_map>
#include <string>
#include <chrono>
#include <thread>

#define aslr( x )  reinterpret_cast< std::uintptr_t >( GetModuleHandle( nullptr ) ) + x

using namespace std::chrono_literals;

// updated for version: 9377ee10133e4be3
namespace offsets::ts::sched {
		inline const std::uintptr_t raw = aslr( 0x7bfe988 );

		inline constexpr std::uintptr_t job_name  = 0x18;
		inline constexpr std::uintptr_t job_start = 0xc8;
		inline constexpr std::uintptr_t job_end	  = 0xd0;
}

struct t_job
{
	const std::uintptr_t address = 0;

	explicit t_job( const std::uintptr_t _address )
		: address( _address )
	{
	}

	auto get_address( ) const -> std::uintptr_t;
	auto get_name( ) const -> std::string;
};

class t_task_scheduler
{
	const std::uintptr_t address = 0;

public:
	auto get_address( ) -> std::uintptr_t;

	auto find_all_jobs( ) -> std::unordered_map< std::string, std::unique_ptr< t_job > >;
	auto find_job( const std::string& name ) -> std::unique_ptr< t_job >;
};
