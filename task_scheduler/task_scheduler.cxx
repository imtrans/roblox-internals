#include "task_scheduler.hxx"

auto t_job::get_address( ) const -> std::uintptr_t
{
	return address;
}

auto t_job::get_name( ) const -> std::string
{
	const auto name = reinterpret_cast< std::string* >( address + offsets::sched::job_name );
	if ( name && name->length( ) > 0 )
		return name->c_str( );

	return "";
}

auto t_task_scheduler::get_address( ) -> std::uintptr_t
{
	return *reinterpret_cast< std::uintptr_t* >( offsets::sched::raw );
}

auto t_task_scheduler::find_all_jobs( ) -> std::unordered_map< std::string, std::unique_ptr< t_job > >
{
	std::unordered_map< std::string, std::unique_ptr< t_job > > jobs;

	const auto scheduler = get_address( );
	const auto begin	 = *reinterpret_cast< std::uintptr_t* >( scheduler + offsets::sched::job_start );
	const auto end		 = *reinterpret_cast< std::uintptr_t* >( scheduler + offsets::sched::job_end );

	if ( !begin || !end || end <= begin )
		return jobs;

	for ( auto it = begin; it < end; it += 16 )
	{
		const auto job = *reinterpret_cast< std::uintptr_t* >( it );
		if ( !job )
			continue;

		const auto name = reinterpret_cast< std::string* >( job + offsets::sched::job_name );
		if ( name && !name->empty( ) )
			jobs[ name->c_str( ) ] = std::make_unique< t_job >( job );
	}

	return jobs;
}

auto t_task_scheduler::find_job( const std::string& name ) -> std::unique_ptr< t_job >
{
	auto all_jobs = find_all_jobs( );
	if ( const auto it = all_jobs.find( name ); it != all_jobs.end( ) )
		return std::move( it->second );

	return nullptr;
}
