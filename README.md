# internals

It's yo femboy iso back wit a new ting ya know on god, 
we're just gonna show very basic abstractions for roblox's windows client which can be applied to other clients (macOS for example) if you port it correctly.

**Note**: These aren't supposed to be examples you can paste directly but as learning material you can use, you should always design your own classes, structures, etc from scratch w/o yadda shi


# Task Scheduler

Roblox's task scheduler is quite simple and contains 2 primary elements which you can take advantage of. These are both the task scheduler itself and its jobs.

Think of the task scheduler as a base to access your game's rendering, script engine, etc., and jobs would be each of these individual structures which you can use at your will.

---

### Members

We will assume you have turned the task scheduler into a singleton called `task_scheduler` rather than directly using the class `t_task_scheduler`.

#### t_job::get_address
Returns the raw memory address of the specific job, useful when you need to pass the job as an address or for more specific shi.

```cpp
// t_job::get_address( ) const -> std::uintptr_t
auto very_cool_address = job->get_address( );
```

#### t_job::get_name
Reads the name of the job from memory using a offset (`offsets::sched::job_name`)

```cpp
// t_job::get_name( ) const -> std::string
auto very_cool_name = job->get_name( ); // i.e. RenderJob
```

- **Safety**: The function itself has safety boundaries (validates the pointer properly)

#### t_task_scheduler::find_all_jobs
The client stores its task scheduler jobs as an array of pointers which we will iterate from `job_start` to `job_end`.

```cpp
// t_task_scheduler::find_all_jobs( ) -> std::unordered_map< std::string, std::unique_ptr< t_job > >
auto jobs = task_scheduler.find_all_jobs( );
```

- **Return Value**: A `std::unordered_map` where the key is the job's name (std::string) and the value is a `std::unique_ptr` of a allocated `t_job`.

- **Safety**: The function itself has safety boundaries (validates the pointer properly)

#### t_task_scheduler::find_job
A wrapper of `find_all_jobs` which will find the specific job you're looking for practically scrapping a few loc to achieve the same goal.

```cpp
// t_task_scheduler::find_job( const std::string& name ) -> std::unique_ptr< t_job >
auto whjs = task_scheduler.find_job( "WaitingHybridScriptsJob" );
if ( !whjs->get_address( ) )
    return 1; // example ret
```
