using System;
using System.Runtime.InteropServices;

namespace User_Interface
{
    internal static class NativeMethods
    {
        [DllImport("Graphing-Calculator.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern double Calculate([MarshalAs(UnmanagedType.LPStr)] string expression, double x);
    }
}
