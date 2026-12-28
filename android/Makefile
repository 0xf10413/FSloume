all: apk

apk:
	TERM=dumb gradle assembleDebug

apk-install: apk
	adb install -r ./app/build/outputs/apk/debug/app-debug.apk

apk-release:
	TERM=dumb gradle assembleRelease

apk-release-install: apk-release
	adb install -r ./app/build/outputs/apk/release/app-release.apk

clean:
	-rm .gradle -rf

mrproper: clean
	-rm build -rf
	-rm app/build -rf
