from pathlib import Path
import subprocess as sp,shutil
w=Path('work')
r=Path('C:/rrxx/rrxx-recomp')
sdk=r/'build/sdk'
d=r/'build/dev-release-opt'
dest=d/'skyfloor'
dest.mkdir(exist_ok=True)
for f in ['rrxx.toml','rexruntime.dll']:shutil.copy2(d/'moveset'/f,dest/f)
new=d/'skyfloorbuild'
shutil.copytree(d/'movesetbuild',new,dirs_exist_ok=True)
f=new/'f6cam.h'
s=f.read_text()
key='bool active=update(obj,p,read(368),read(372));'
assert s.count(key)==1
f.write_text(s.replace(key,key+"""
 using TileFn=void(*)(unsigned);
 static auto floorFn=(TileFn)GetProcAddress(GetModuleHandleW(L"rexgpu-xenos.dll"),"SetUnderSkyFloor");
 if(floorFn)floorFn(active && p[13]>-11.8f);
"""))
s=(sdk/'edgefix.cpp').read_text(encoding='utf8')
s=s.replace('static std::atomic<unsigned> frontPosts{};', '''static std::atomic<unsigned> underSkyFloor{};
extern "C" __declspec(dllexport) void SetUnderSkyFloor(unsigned on){underSkyFloor.store(on);}
static std::atomic<unsigned> frontPosts{};''')
s=s.replace('bool splitPosts=false;', '''bool splitPosts=false;
    if((index_count==2535 || index_count==319) && primitive_processing_result.host_draw_vertex_count==index_count){
      const auto* q=memory_->TranslatePhysical(primitive_processing_result.guest_index_base);
      if(q){
        unsigned h=2166136261u;
        for(unsigned i=0;i<index_count*2;i++)h=(h^q[i])*16777619u;
        bool below=underSkyFloor.load()!=0;
        bool tile=h==(index_count==2535?0x5995564bu:0x2b18fa17u);
        if(tile && below)splitPosts=true;
        static auto file=std::fopen("../../logs/skyfloor.tsv","w");
        static unsigned seen[4]={};
        auto& n=seen[(index_count==319)*2+below];
        if(file && (n++<6||n%300==0)){std::fprintf(file,"%u %x %d %d\\n",index_count,h,below,splitPosts);std::fflush(file);}
      }
    }''')
(sdk/'skyfloor.cpp').write_text(s,encoding='utf8')
src=r/'third_party/rexglue-sdk/src/graphics/d3d12/command_processor.cpp'
recipe=(w/'cuehide.py').read_text().split('commands=sp.check_output')[1].split("for f in ['rexruntime.dll'")[0]
exec("commands=sp.check_output"+recipe.replace('cuehide','skyfloor'))
s=(d/'movesetbuild.ninja').read_text().replace('movesetbuild','skyfloorbuild').replace('moveset/rrxx-moveset.exe','skyfloor/rrxx-skyfloor.exe')
(d/'skyfloor.ninja').write_text(s)
sp.run(['ninja','-C',str(d),'-f','skyfloor.ninja','skyfloor/rrxx-skyfloor.exe','-j5'],check=True)
out=Path('outputs')
(out/'RRXX-JP-skyfloor.cmd').write_text((out/'RRXX-JP-moveset.cmd').read_text().replace('moveset','skyfloor'))
