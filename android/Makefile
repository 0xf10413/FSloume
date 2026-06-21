all: apk

apk:
	-TERM=dumb gradle assembleDebug

apk-install: apk
	-adb install -r ./app/build/outputs/apk/debug/app-debug.apk

clean:
	-rm .gradle -rf

mrproper: clean
	-rm build -rf
	-rm app/build -rf
