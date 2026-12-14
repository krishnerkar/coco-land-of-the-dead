"""Transfer a verified bundle to the distribution folder without carrying Finder metadata."""
from pathlib import Path
import filecmp,os,shutil,subprocess as sp,sys,plistlib

def verify(app,strict=False):
    sp.run(['codesign','--verify','--deep']+(['--strict'] if strict else [])+['--verbose=1',app],check=True)

def publish(src,dst):
    assert dst.name=='Mirador.app' and not dst.is_symlink()
    assert src.is_dir() and not src.is_symlink()
    verify(src,True)
    name='studio.elhilo.mirador.third'
    def bundle_id(p):
        return plistlib.loads((p/'Contents/Info.plist').read_bytes()).get('CFBundleIdentifier')
    assert bundle_id(src)==name
    backup=dst.parent/'Previous Mirador.app'
    if dst.exists():
        if bundle_id(dst)!=name or backup.exists():raise FileExistsError(dst)
        dst.rename(backup)
    entries=sorted(src.rglob('*'),key=lambda f:(f.name=='Info.plist',len(f.parts),f.name))
    assert all(not f.is_symlink() for f in entries)
    dst.mkdir()
    for item in entries:
        copy=dst/item.relative_to(src)
        if item.is_dir():copy.mkdir()
        else:
            shutil.copy(item,copy)
            assert filecmp.cmp(item,copy,shallow=False)
    verify(dst)
    print('Verified contents of',dst,'against the signed bundle.',flush=True)
    if backup.is_dir():print('Previous application retained at',backup,flush=True)
if __name__=='__main__':publish(Path(sys.argv[1]),Path(sys.argv[2]))
