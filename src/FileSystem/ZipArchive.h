/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#pragma once

#include "minizip/unzip.h"

#include "IArchive.h"
#include <string>
#include <vector>

/**
 * A zip compressed, single-file archive.
 */
class CZipArchive : public IArchive
{
public:
	explicit CZipArchive(const std::string& archiveName);
	virtual ~CZipArchive();

	virtual unsigned int NumFiles() const override;
	virtual void FileInfo(unsigned int fid, std::string& name, int& size, int& mode) const override;
	bool GetFile(unsigned int fid, std::vector<unsigned char>& buffer) override;

protected:
	unzFile zip;

	struct FileData {
		unz_file_pos fp;
		int size;
		std::string origName;
		int mode;
	};
	std::vector<FileData> fileData;
};
