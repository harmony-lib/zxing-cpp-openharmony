cp ./adapter_openharmony.patch ../../../../../../
cd ../../../../../../
patch -p1 < adapter_openharmony.patch
rm -rf adapter_openharmony.patch