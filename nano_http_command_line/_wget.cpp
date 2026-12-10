// Refactor by camilo on 2024-05-27 10:59 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "http.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "acme/platform/node.h"
//#include <stdio.h>
//#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <time.h>
//#include <memory.h>
//
//char * as_string(const_char_pointer pszFilename);
//
//
//char * get_line(char * str, char * & next);
//char * get_command_output(const_char_pointer pszCommand);
//
//
//char * start_temporary_file_name();
//void end_temporary_file_name(char * ptmpname);
//char * end_temporary_file_name_as_string(char * ptmpname);

namespace command_line
{


   namespace nano
   {


      namespace http
      {


         bool http::_wget_check_url_ok(const ::url::url & url, ::property_set & set)
         {

            ::string strCommand;

            ::string strUserAgent = set["in_headers"]["user-agent"];

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            ::string strUrl(url.as_string());

            strCommand.formatf("wget --spider -S -U \"%s\" \"%s\"", strUserAgent.c_str(), strUrl.c_str());

            print_line(strCommand);

            //debug() << strCommand;

            ::string strOutput;

            ::string strError;

            auto timeStart = ::time::now();

            auto iExitCode = node()->get_posix_shell_command_output(strOutput, strError, strCommand);

            ::f64 dElapsed = timeStart.elapsed().floating_second();

            ::string strOut;

            strOut += strOutput;

            strOut += "\n";

            strOut += strError;

            ::string_array_base stra;

            stra.add_lines(strOut);

            bool bOk = false;

            ::i32 iHttpStatusCode = 0;

            ::filesize iContentLength = -1;

            for (auto &newline: stra)
            {

               ::string str(newline);

               str.trim();

               if (str.begins_eat("HTTP/"))
               {

                  ::string strHttpVersion = str.get_word(" ");

                  if (strHttpVersion.is_empty())
                  {

                     continue;

                  }

                  ::string strStatus = str.get_word(" ");

                  if (strStatus.is_empty())
                  {

                     continue;

                  }

                  iHttpStatusCode = ::atoi(strStatus.c_str());

                  if (iHttpStatusCode == 200 && iExitCode == 0)
                  {

                     bOk = true;

                  }

               }
               else if (str.case_insensitive_begins_eat("content-length:"))
               {

                  str.trim();

                  char * pszEnd = nullptr;

                  long long llSize = ::strtoll(str.c_str(), &pszEnd, 10);

                  if (pszEnd != str.c_str() && llSize > 0)
                  {

                     iContentLength = (::filesize)llSize;

                  }

               }

            }

            set["http_status_code"] = iHttpStatusCode;

            if (bOk)
            {

               ::string strSummary;

               if (iContentLength > 0)
               {

                  strSummary.formatf("HTTP 200 OK (%s, %.2fs)", _format_byte_size(iContentLength).c_str(), dElapsed);

               }
               else
               {

                  strSummary.formatf("HTTP 200 OK (%.2fs)", dElapsed);

               }

               _report_download_status(set, strSummary);

            }
            else
            {

               warning() << "wget check_url_ok failed (exit=" << iExitCode << ", http=" << iHttpStatusCode
                  << ", " << dElapsed << "s) for " << strUrl;

            }

            return bOk;

         }


         ::url::url http::_wget_get_effective_url(const ::url::url & url, ::property_set & set)
         {

            ::string strCommand;

            ::string strUrl(url.as_string());

            strCommand.formatf("wget --spider %s", strUrl.c_str());

            ::string strOutput;

            ::string strError;

            auto iExitCode= node()->get_command_output(strOutput, strError, strCommand);

            if (strError.is_empty()) {

               return strUrl;

            }

            ::string_array_base stra;

            stra.add_lines(strError);

            for (auto &newline: stra) {

//auto pszNewLine = get_line(scopedstr, psz);

               if (newline.is_empty()) {

                  break;

               }

               newline.trim();

               if (newline.case_insensitive_begins_eat("location:"))
               {

                  newline.trim();

                  if(newline.has_character())
                  {

                     strUrl = newline;

                  }

               }

            }

            strUrl.ends_eat(" [following]");

            if (strUrl.is_empty())
            {

               strUrl = url.as_string();

               return strUrl;

            }

            return strUrl;

         }


         void http::_wget(::nano::http::get * pnanohttpget)
         {

            auto strUserAgent = pnanohttpget->m_strUserAgent;

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            auto strUrl = pnanohttpget->url().as_string();

            ::string strCommand;

            strCommand.format("wget -q -S -O - --user-agent=\"{}\" \"{}\"", strUserAgent, strUrl);

            ::memory memoryOutput;

            ::memory memoryError;

            print_line(strCommand);

            auto timeStart = ::time::now();

            int iExitCode = node()->get_command_output_memory(
               memoryOutput,
               memoryError,
               strCommand);

            ::f64 dElapsed = timeStart.elapsed().floating_second();

            if (iExitCode != 0)
            {

               warning() << "wget request failed (exit=" << iExitCode << ", " << dElapsed << "s) for " << strUrl;

            }
            else
            {

               information() << "wget request completed (" << _format_byte_size((::filesize)memoryOutput.size())
                  << " in " << dElapsed << "s) for " << strUrl;

            }

            ::string strOutHeaders;

            strOutHeaders = memoryError.as_utf8();

            print_line("OutHeaders:");

            print_line(strOutHeaders);

            pnanohttpget->get_memory_response()->assign(memoryOutput);

            string_array_base straOutHeaders;

            straOutHeaders.add_lines(strOutHeaders, true);

            straOutHeaders.trim();

            pnanohttpget->property_set().parse_network_headers(straOutHeaders);

         }


         void http::_wget_download(const ::file::path & path, const ::url::url & url, ::property_set & set )
         {

            ::string strCommand;

            ::string strUrl(url.as_string());

            auto strUserAgent = set["in_headers"]["user-agent"].as_string();

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            strCommand.formatf("wget --progress=dot:default -S --user-agent=\"%s\" \"%s\" -O \"%s\"", strUserAgent.c_str(), strUrl.c_str(), path.c_str());

            _report_download_status(set, "Downloading via wget: " + strUrl);

            ::string_array_base straOutHeaders;

            ::string strPendingStderr;

            ::string strErrorDetail;

            ::filesize iContentLength = -1;

            bool bInHeaders = false;

            auto timeStart = ::time::now();

            auto timeLastProgress = timeStart;

            bool bReportedAny = false;

            bool bReportedComplete = false;

            auto processStderrLine = [&](const ::scoped_string & scopedstrRawLine)
            {

               ::string strRaw(scopedstrRawLine);

               ::string strTrimmed(strRaw);

               strTrimmed.trim();

               if (strTrimmed.is_empty())
               {

                  bInHeaders = false;

                  return;

               }

               if (strTrimmed.begins("HTTP/"))
               {

                  straOutHeaders.clear();

                  straOutHeaders.add(strTrimmed);

                  bInHeaders = true;

                  return;

               }

               if (bInHeaders)
               {

                  if (strRaw.begins("  ") && strTrimmed.find_index(':') >= 0)
                  {

                     straOutHeaders.add(strTrimmed);

                     ::string strHeader(strTrimmed);

                     if (strHeader.case_insensitive_begins_eat("content-length:"))
                     {

                        strHeader.trim();

                        char * pszEnd = nullptr;

                        long long llSize = ::strtoll(strHeader.c_str(), &pszEnd, 10);

                        if (pszEnd != strHeader.c_str() && llSize > 0)
                        {

                           iContentLength = (::filesize)llSize;

                        }

                     }

                     return;

                  }

                  bInHeaders = false;

               }

               {

                  ::string strLength(strTrimmed);

                  if (strLength.begins_eat("Length:"))
                  {

                     strLength.trim();

                     char * pszEnd = nullptr;

                     long long llSize = ::strtoll(strLength.c_str(), &pszEnd, 10);

                     if (pszEnd != strLength.c_str() && llSize > 0 && iContentLength <= 0)
                     {

                        iContentLength = (::filesize)llSize;

                     }

                     return;

                  }

               }

               ::string_array_base straTokens;

               _split_whitespace_tokens(straTokens, strTrimmed);

               bool bIsProgressLine = false;

               if (straTokens.size() >= 2)
               {

                  ::filesize iOffsetSize = _parse_human_size(straTokens[0]);

                  if (iOffsetSize >= 0 && straTokens[1].begins("."))
                  {

                     bIsProgressLine = true;

                     ::string strSpeed;

                     for (::collection::index i = 2; i < straTokens.size(); i++)
                     {

                        if (straTokens[i].ends("%") && i + 1 < straTokens.size())
                        {

                           strSpeed = straTokens[i + 1];

                           break;

                        }

                     }

                     ::filesize iDone = file_system()->exists(path) ? file_system()->size(path) : iOffsetSize;

                     if (iDone < iOffsetSize)
                     {

                        iDone = iOffsetSize;

                     }

                     if (iContentLength > 0 && iDone > iContentLength)
                     {

                        iDone = iContentLength;

                     }

                     bool bComplete = (iContentLength > 0 && iDone >= iContentLength);

                     bool bShouldReport = false;

                     if (bComplete && !bReportedComplete)
                     {

                        bShouldReport = true;

                     }
                     else if (!bReportedAny && (iDone > 0 || timeLastProgress.elapsed() >= 1_s))
                     {

                        bShouldReport = true;

                     }
                     else if (bReportedAny && timeLastProgress.elapsed() >= 1_s)
                     {

                        bShouldReport = true;

                     }

                     if (bShouldReport)
                     {

                        timeLastProgress = ::time::now();

                        bReportedAny = true;

                        if (bComplete)
                        {

                           bReportedComplete = true;

                        }

                        _report_download_progress(
                           set,
                           iDone,
                           iContentLength,
                           timeStart.elapsed().floating_second(),
                           strSpeed);

                     }

                  }

               }

               if (!bIsProgressLine)
               {

                  if (strTrimmed.contains("ERROR ")
                     || strTrimmed.contains("failed:")
                     || strTrimmed.begins("Unable to ")
                     || strTrimmed.begins("Giving up."))
                  {

                     warning() << strTrimmed;

                     if (strErrorDetail.has_character())
                     {

                        strErrorDetail += "\n";

                     }

                     strErrorDetail += strTrimmed;

                  }

               }

            };

            memory_dump_function memorydumpfunction = [&](enum_trace_level etracelevel, const void * p, memsize s)
            {

               if (s <= 0 || !p)
               {

                  return;

               }

               if (etracelevel != e_trace_level_information)
               {

                  const char * psz = (const char *)p;

                  memsize iLineStart = 0;

                  for (memsize i = 0; i < s; i++)
                  {

                     if (psz[i] == '\r' || psz[i] == '\n')
                     {

                        if (i > iLineStart)
                        {

                           strPendingStderr += ::string(psz + iLineStart, i - iLineStart);

                        }

                        if (strPendingStderr.has_character())
                        {

                           processStderrLine(strPendingStderr);

                           strPendingStderr.empty();

                        }

                        iLineStart = i + 1;

                     }

                  }

                  if (s > iLineStart)
                  {

                     strPendingStderr += ::string(psz + iLineStart, s - iLineStart);

                  }

               }

            };

            memorydumpfunction.set_timeout(2_hour);

            int iExitCode = node()->command_memory(strCommand, false, memorydumpfunction);

            if (strPendingStderr.has_character())
            {

               processStderrLine(strPendingStderr);

               strPendingStderr.empty();

            }

            if (straOutHeaders.has_element())
            {

               set.parse_network_headers(straOutHeaders);

               ::string strCacheStatus = set["out_headers"]["cf-cache-status"];
               ::string strCfRay = set["out_headers"]["cf-ray"];

               if (strCacheStatus.has_character() || strCfRay.has_character())
               {

                  information() << "wget response metadata: cache=" << strCacheStatus
                     << ", cf-ray=" << strCfRay
                     << ", content-length=" << _format_byte_size(iContentLength);

               }

            }

            ::f64 dElapsed = timeStart.elapsed().floating_second();

            ::filesize iFinalSize = file_system()->exists(path) ? file_system()->size(path) : 0;

            if (iExitCode != 0)
            {

               strErrorDetail.trim();

               ::string strError;

               if (strErrorDetail.has_character())
               {

                  strError.formatf(
                     "wget download failed (exit code %d, received %s / %s in %.1fs): %s",
                     iExitCode,
                     _format_byte_size(iFinalSize).c_str(),
                     _format_byte_size(iContentLength).c_str(),
                     dElapsed,
                     strErrorDetail.c_str());

               }
               else
               {

                  strError.formatf(
                     "wget download failed (exit code %d, received %s / %s in %.1fs).",
                     iExitCode,
                     _format_byte_size(iFinalSize).c_str(),
                     _format_byte_size(iContentLength).c_str(),
                     dElapsed);

               }

               error() << strError;

               throw ::exception(error_failed, strError);

            }

            if (iFinalSize > 0 && !bReportedComplete)
            {

               ::filesize iTotalFinal = (iContentLength > 0) ? iContentLength : iFinalSize;

               _report_download_progress(set, iFinalSize, iTotalFinal, dElapsed);

            }

            ::string strSpeed = (dElapsed > 0.05 && iFinalSize > 0)
               ? (_format_byte_size((::filesize)((double)iFinalSize / dElapsed)) + "/s")
               : ::string("0 B/s");

            ::string strDone;

            strDone.formatf(
               "wget download completed: %s in %.1fs (%s)",
               _format_byte_size(iFinalSize).c_str(),
               dElapsed,
               strSpeed.c_str());

            information() << strDone;

            ::transfer_progress_function transferProgress = set["transfer_progress_function"];

            if (!transferProgress)
            {

               _report_download_status(set, strDone);

            }

         }


      } // namespace http


   } // namespace nano


} // namespace command_line

