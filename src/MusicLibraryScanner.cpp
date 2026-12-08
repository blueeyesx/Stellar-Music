#include "MusicLibraryScanner.h"
CMusicLibraryScanner::CMusicLibraryScanner():iFileCount(0){}
CMusicLibraryScanner* CMusicLibraryScanner::NewL(){CMusicLibraryScanner* s=new(ELeave) CMusicLibraryScanner;CleanupStack::PushL(s);s->ConstructL();CleanupStack::Pop(s);return s;}
void CMusicLibraryScanner::ConstructL(){User::LeaveIfError(iFs.Connect());}
CMusicLibraryScanner::~CMusicLibraryScanner(){iFs.Close();}
TInt CMusicLibraryScanner::FileCount() const{return iFileCount;}
void CMusicLibraryScanner::ScanL(){iFileCount=0;ScanDriveL(TChar(67));ScanDriveL(TChar(69));ScanDriveL(TChar(70));}
void CMusicLibraryScanner::ScanDriveL(TChar d){TBuf<4> root;root.Append(d);root.Append(_L(":\\"));TEntry e;if(iFs.Entry(root,e)==KErrNone)ScanDirectoryL(root);}
void CMusicLibraryScanner::ScanDirectoryL(const TDesC& p){CDir* entries=NULL;if(iFs.GetDir(p,KEntryAttMaskSupported,ESortNone,entries)!=KErrNone)return;CleanupStack::PushL(entries);for(TInt i=0;i<entries->Count();++i){const TEntry& e=(*entries)[i];if(e.IsDir()){if(e.iName!=_L(".")&&e.iName!=_L("..")){TFileName child(p);child.Append(e.iName);child.Append(_L("\\"));TRAP_IGNORE(ScanDirectoryL(child));}}else{TParsePtrC q(e.iName);TPtrC x=q.Ext();if(x.CompareF(_L(".mp3"))==0||x.CompareF(_L(".m4a"))==0||x.CompareF(_L(".aac"))==0||x.CompareF(_L(".flac"))==0||x.CompareF(_L(".wav"))==0)++iFileCount;}}CleanupStack::PopAndDestroy(entries);}
