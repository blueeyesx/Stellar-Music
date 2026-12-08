#ifndef MUSICLIBRARYSCANNER_H
#define MUSICLIBRARYSCANNER_H
#include <e32base.h>
#include <f32file.h>
class CMusicLibraryScanner:public CBase{public:static CMusicLibraryScanner* NewL();~CMusicLibraryScanner();void ScanL();TInt FileCount() const;private:CMusicLibraryScanner();void ConstructL();void ScanDriveL(TChar aDrive);void ScanDirectoryL(const TDesC& aPath);RFs iFs;TInt iFileCount;};
#endif
