#include <Windows.h>
#include <MinHook.h>
#include <iostream>
#include <thread>

typedef void( __cdecl* CL_Move_t )( float accumulated_extra_samples, bool final_tick );
CL_Move_t o_cl_move = nullptr;

constexpr int k_commands_to_run = 10;
void __cdecl hk_cl_move( float accumulated_extra_samples, bool final_tick )
{
    if ( GetAsyncKeyState( 'C' ) )
        return;

    o_cl_move( accumulated_extra_samples, final_tick );

    if ( GetAsyncKeyState( 'V' ) )
    {
        for ( int i = 0; i < k_commands_to_run; ++i )
        {
            o_cl_move( accumulated_extra_samples, i == k_commands_to_run - 1 );
        }
    }
}

void initialize_speedhack( )
{
    auto engine = GetModuleHandleA( "engine.dll" );
    auto target = reinterpret_cast< void* >( ( uintptr_t )engine + 0xBC1E0 ); // updated for the css x64

    AllocConsole( );
    FILE* stream;
    freopen_s( &stream, "CONOUT$", "w", stdout );

    if ( MH_Initialize( ) != MH_OK )
    {
        std::cerr << "MH_Initialize failed.\n";
        return;
    }

    if ( MH_CreateHook( target, &hk_cl_move, reinterpret_cast< void** >( &o_cl_move ) ) != MH_OK )
    {
        std::cerr << "MH_CreateHook failed.\n";
        return;
    }

    if ( MH_EnableHook( target ) != MH_OK )
    {
        std::cerr << "MH_EnableHook failed.\n";
        return;
    }
    
    std::cout << "Speedhack enabled.\n";
}

BOOL APIENTRY DllMain( HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved )
{
    switch ( ul_reason_for_call )
    {
    case DLL_PROCESS_ATTACH:
        std::thread( initialize_speedhack ).detach( );
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}