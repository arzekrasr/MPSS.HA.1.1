#!/bin/bash

# =================================================================================================
#   Detect Where the convex3 main root
# =================================================================================================
VIDetectConvex3Folder()
{
   local mDirLevel=12
   local mFound=0
   local mTempPath
   local mSzTargetRootDir="NOT_FOUND"
   local mConvex3Folder
   #local mThisPath=$(pwd)

   while [ $mDirLevel -gt 0 ]; do
      cd ..
      mTempPath=$(pwd)  

      mConvex3Folder=$mTempPath/convex
      if [[ -d $mConvex3Folder  && -e $mConvex3Folder/CONVEX_ROOT_SIG12345.txt ]]; then
         mSzTargetRootDir=$mConvex3Folder
         mDirLevel=0
         mFound=1
      else
         let "mDirLevel-=1"
      fi
   done
   
   echo ${mSzTargetRootDir}
}

m_szConvex3Dir=$(VIDetectConvex3Folder)
export CONVEX3_BUILD_ENV_ROOT_DIR=$m_szConvex3Dir


# =================================================================================================
#   Call the global build_driver.sh
# =================================================================================================
$m_szConvex3Dir/build/build_driver_global.sh $@

