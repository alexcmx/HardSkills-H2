/* The existing linker script does not provide constructor arrays. This C-only
 * firmware has no constructors, but the official device startup calls this. */
void __libc_init_array(void)
{
}
