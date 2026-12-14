#include <roo/runtime.h>
#include <roo-package/manifest.h>

extern "C" int roo_android_sdk_smoke()
{
  Roo::Runtime runtime;
  (void)Roo::Package::default_local_repository_root();
  return runtime.eval("(+ 1 2)")->i32();
}
