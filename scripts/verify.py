from pathlib import Path
import subprocess,tempfile
ROOT=Path(__file__).resolve().parents[1]
SOURCES=sorted(ROOT.glob('*.cpp'))
with tempfile.TemporaryDirectory() as folder:
    app=Path(folder)/'relief.exe'
    build=subprocess.run(['g++','-std=c++11','-Wall','-Wextra']+[str(p) for p in SOURCES]+['-o',str(app)],capture_output=True,text=True,timeout=60)
    print('Compile original application: g++ -std=c++11 -Wall -Wextra *.cpp -o <temp>/relief.exe')
    print('Compiler exit:',build.returncode)
    if build.returncode:raise RuntimeError(build.stderr)
    main=subprocess.run([str(app)],input='5\n',capture_output=True,text=True,timeout=10)
    assert main.returncode==0 and '[SYSTEM OFFLINE]' in main.stdout
    print('Real main menu startup + choice 5 shutdown: passed (exit 0)')
    sources=[p for p in SOURCES if p.name!='main.cpp']
    demo=Path(folder)/'demo.exe'
    subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-I',str(ROOT),str(ROOT/'scripts/demo.cpp')]+[str(p) for p in sources]+['-o',str(demo)],capture_output=True,text=True,timeout=60,check=True)
    result=subprocess.run([str(demo)],capture_output=True,text=True,timeout=10,check=True)
    print(result.stdout,end='')
