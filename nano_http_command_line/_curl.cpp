// Refactor by camilo on 2024-05-27 10:47 <3ThomasBorregaardSorensen!!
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
//char * get_line(char * str, char * & next);
//char * get_command_output(const_char_pointer pszCommand);

//#include "apex/networking/http/_user_agent.h"

//#define  + m_strUserAgent +  "curl/nano_http_command_line"


namespace command_line
{


   namespace nano
   {


      namespace http
      {


         bool http::_curl_check_url_ok(const ::url::url & url, ::property_set & set)
         {

            ::string strCommand;

            ::string strUserAgent = set["in_headers"]["user-agent"];

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            ::string strUrl(url.as_string());

            strCommand = "curl -A \""  + strUserAgent +  "\" --http1.1 --connect-timeout 10 --retry 3 --retry-delay 1 --retry-connrefused --silent --show-error -I \"" + strUrl + "\"";

            auto timeStart = ::time::now();

            ::string strOutput;

            ::string strError;

            auto iExitCode = node()->get_command_output(strOutput, strError, strCommand);

            ::f64 dElapsed = timeStart.elapsed().floating_second();

            if(strOutput.is_empty())
            {

               strError.trim();

               warning() << "curl check_url_ok failed (exit=" << iExitCode << ", " << dElapsed << "s) for " << strUrl
                  << (strError.has_character() ? (": " + strError) : ::string());

               return false;

            }

            debugf("command_line::http::curl check : %s", strOutput.c_str());

            ::string_array_base stra;

            stra.add_lines(strOutput);

            ::i32 iHttpStatusCode = 0;

            ::filesize iContentLength = -1;

            ::string strCacheStatus;

            for (auto &newline: stra) {

               ::string strTrimmed(newline);

               strTrimmed.trim();

               if (strTrimmed.is_empty())
               {

                  continue;

               }

               if(strTrimmed.begins("HTTP/"))
               {

                  auto pszSpace = strchr(strTrimmed.c_str() + 4, ' ');

                  if(!pszSpace)
                  {

                     continue;

                  }

                  auto nonSpace = strspn(pszSpace + 1, " \t");

                  auto pszNonSpace = pszSpace + 1 + nonSpace;

                  ::string strStatus = pszNonSpace;

                  strStatus.trim();

                  iHttpStatusCode = ::atoi(strStatus.c_str());

               }
               else if (strTrimmed.case_insensitive_begins_eat("content-length:"))
               {

                  strTrimmed.trim();

                  char * pszEnd = nullptr;

                  long long llSize = ::strtoll(strTrimmed.c_str(), &pszEnd, 10);

                  if (pszEnd != strTrimmed.c_str() && llSize > 0)
                  {

                     iContentLength = (::filesize)llSize;

                  }

               }
               else if (strTrimmed.case_insensitive_begins_eat("cf-cache-status:"))
               {

                  strTrimmed.trim();

                  strCacheStatus = strTrimmed;

               }

            }

            set["http_status_code"] = iHttpStatusCode;

            if (iHttpStatusCode == 200)
            {

               ::string strSummary;

               ::string strCacheSuffix = strCacheStatus.has_character() ? (", cache=" + strCacheStatus) : ::string();

               ::string strCachePrefix = strCacheStatus.has_character() ? ("cache=" + strCacheStatus + ", ") : ::string();

               if (iContentLength > 0)
               {

                  strSummary.formatf(
                     "HTTP 200 OK (%s%s, %.2fs)",
                     _format_byte_size(iContentLength).c_str(),
                     strCacheSuffix.c_str(),
                     dElapsed);

               }
               else
               {

                  strSummary.formatf(
                     "HTTP 200 OK (%s%.2fs)",
                     strCachePrefix.c_str(),
                     dElapsed);

               }

               _report_download_status(set, strSummary);

               return true;

            }

            ::string strFail;

            strError.trim();

            ::string strErrorSuffix = strError.has_character() ? (": " + strError) : ::string();

            strFail.formatf(
               "curl check_url_ok returned HTTP %d (exit=%d, %.2fs)%s",
               iHttpStatusCode,
               iExitCode,
               dElapsed,
               strErrorSuffix.c_str());

            warning() << strFail;

            return false;

         }


         ::url::url http::_curl_get_effective_url(const ::url::url & url, ::property_set & set)
         {

            ::string strUserAgent = set["in_headers"]["user-agent"];

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            ::string strSourceUrl = url.as_string();

            ::string strCommand;

            //strCommand.format("curl -A \"{}\" --http1.1 -Ls -o /dev/null -w %{{url_effective}} \"{}\"", strUserAgent, strSourceUrl);

            strCommand.format("curl -A \"{}\" --http1.1 --connect-timeout 10 --retry 3 --retry-delay 1 --retry-connrefused -ILs -o /dev/null -w %{{url_effective}} \"{}\"", strUserAgent, strSourceUrl);

            print_line(strCommand);

            ::string strOutput;

            ::string strError;

            auto iExitCode = node()->get_posix_shell_command_output(strOutput, strError, strCommand);

            ::string strOut;

            strOut += strOutput;

            strOut += "\n";

            strOut += strError;

            print_line(strOut);

            if (iExitCode != 0)
            {

               throw ::exception(error_failed);

            }

            auto strEffectiveUrl = strOutput;

            print_line("Source URL : " + strSourceUrl);

            print_line("Effective URL : " + strEffectiveUrl);

            return strEffectiveUrl;

         }



         void http::_curl(::nano::http::get * pnanohttpget)
         {

            auto strUserAgent = pnanohttpget->m_strUserAgent;

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            auto strUrl = pnanohttpget->url().as_string();

            ::string strCommand;

            strCommand.format("curl -s -S -i -A \"{}\" --http1.0 --connect-timeout 10 --retry 3 --retry-delay 1 --retry-connrefused \"{}\"", strUserAgent, strUrl);

            auto timeStart = ::time::now();

            ::memory memoryOutput;

            ::memory memoryError;

            int iExitCode = node()->get_command_output_memory(
               memoryOutput,
               memoryError,
               strCommand);

            ::f64 dElapsed = timeStart.elapsed().floating_second();

            if (iExitCode != 0)
            {

               ::string strErr = memoryError.as_utf8();

               strErr.trim();

               warning() << "curl request failed (exit=" << iExitCode << ", " << dElapsed << "s) for " << strUrl
                  << (strErr.has_character() ? (": " + strErr) : ::string());

            }
            else
            {

               information() << "curl request completed (" << _format_byte_size((::filesize)memoryOutput.size())
                  << " in " << dElapsed << "s) for " << strUrl;

            }

            unsigned char * pData = memoryOutput.data();

            unsigned char * pBeginBody = nullptr;

            auto pEndHeaders = memoryOutput.find("\r\n\r\n");

            if(pEndHeaders)
            {

               pBeginBody = pEndHeaders + 4;

            }
            else
            {

               pEndHeaders = memoryOutput.find("\n\n");

               if (pEndHeaders)
               {

                  pBeginBody = pEndHeaders + 2;

               }

            }

            ::string strOutHeaders;

            if(pEndHeaders)
            {

               strOutHeaders.assign((const char *) pData, pEndHeaders - pData);

               memoryOutput.assign(pBeginBody, memoryOutput.end() - pBeginBody);

            }

            pnanohttpget->get_memory_response()->assign(memoryOutput);

            pnanohttpget->property_set().parse_network_headers(strOutHeaders);

         }


         void http::_curl_download(const ::file::path & path, const ::url::url & url, ::property_set & set)
         {

            ::string strCommand;

            ::string strUrl(url.as_string());

            ::string strUserAgent = set["in_headers"]["user-agent"];

            if (strUserAgent.is_empty())
            {

               strUserAgent = m_strUserAgentFallback;

            }

            strCommand.formatf("curl --http1.1 --connect-timeout 10 --retry 3 --retry-delay 1 --retry-connrefused -fL -D - -A \"%s\" \"%s\" -o \"%s\"", strUserAgent.c_str(), strUrl.c_str(), path.c_str());

            _report_download_status(set, "Downloading via curl: " + strUrl);

            ::memory memoryOutput;

            ::string strPendingStderr;

            ::string strErrorDetail;

            ::filesize iContentLength = -1;

            auto timeStart = ::time::now();

            auto timeLastProgress = timeStart;

            bool bReportedAny = false;

            bool bReportedComplete = false;

            auto isPercentToken = [](const ::string & strToken) -> bool
            {

               if (strToken == "--")
               {

                  return true;

               }

               if (strToken.is_empty())
               {

                  return false;

               }

               for (const char * p = strToken.begin(); p < strToken.end(); p++)
               {

                  if (*p < '0' || *p > '9')
                  {

                     return false;

                  }

               }

               return true;

            };

            auto updateContentLengthFromHeaders = [&iContentLength](const ::memory & memoryHeaders)
            {

               ::string strHeaders = memoryHeaders.as_utf8();

               ::string_array_base straHeaders;

               straHeaders.add_lines(strHeaders, false);

               for (auto & strHeaderLine : straHeaders)
               {

                  ::string strLine(strHeaderLine);

                  strLine.trim();

                  if (strLine.case_insensitive_begins_eat("content-length:"))
                  {

                     strLine.trim();

                     char * pszEnd = nullptr;

                     long long llSize = ::strtoll(strLine.c_str(), &pszEnd, 10);

                     if (pszEnd != strLine.c_str() && llSize > 0)
                     {

                        iContentLength = (::filesize)llSize;

                     }

                  }

               }

            };

            auto processStderrLine = [&](const ::scoped_string & scopedstrRawLine)
            {

               ::string strLine(scopedstrRawLine);

               strLine.trim();

               if (strLine.is_empty())
               {

                  return;

               }

               if (strLine.begins("% Total") || strLine.begins("Dload"))
               {

                  return;

               }

               ::string_array_base straTokens;

               _split_whitespace_tokens(straTokens, strLine);

               if (straTokens.size() >= 9
                  && isPercentToken(straTokens[0])
                  && isPercentToken(straTokens[2]))
               {

                  ::filesize iParsedTotal = _parse_human_size(straTokens[1]);

                  ::filesize iParsedDone = _parse_human_size(straTokens[3]);

                  if (iParsedTotal >= 0 && iParsedDone >= 0)
                  {

                     ::filesize iTotal = (iContentLength > 0) ? iContentLength : iParsedTotal;

                     ::filesize iDone = iParsedDone;

                     if (iDone == 0 && file_system()->exists(path))
                     {

                        ::filesize iFileSize = file_system()->size(path);

                        if (iFileSize > 0)
                        {

                           iDone = iFileSize;

                        }

                     }

                     if (iTotal > 0 && iDone > iTotal)
                     {

                        iDone = iTotal;

                     }

                     ::string strSpeed = straTokens.last();

                     if ((strSpeed == "0" || strSpeed == "--") && straTokens.size() > 6)
                     {

                        strSpeed = straTokens[6];

                     }

                     bool bComplete = (iTotal > 0 && iDone >= iTotal);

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
                           iTotal,
                           timeStart.elapsed().floating_second(),
                           strSpeed);

                     }

                     return;

                  }

               }

               if (strLine.begins("curl:"))
               {

                  warning() << strLine;

               }

               if (strErrorDetail.has_character())
               {

                  strErrorDetail += "\n";

               }

               strErrorDetail += strLine;

            };

            memory_dump_function memorydumpfunction = [&](enum_trace_level etracelevel, const void * p, memsize s)
            {

               if (s <= 0 || !p)
               {

                  return;

               }

               if (etracelevel == e_trace_level_information)
               {

                  memoryOutput.append(p, s);

                  updateContentLengthFromHeaders(memoryOutput);

               }
               else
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

            ::string strOutHeaders;

            strOutHeaders = memoryOutput.as_utf8();

            if (strOutHeaders.has_character())
            {

               updateContentLengthFromHeaders(memoryOutput);

               set.parse_network_headers(strOutHeaders);

               ::string strCacheStatus = set["out_headers"]["cf-cache-status"];
               ::string strCfRay = set["out_headers"]["cf-ray"];

               if (strCacheStatus.has_character() || strCfRay.has_character())
               {

                  information() << "curl response metadata: cache=" << strCacheStatus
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
                     "curl download failed (exit code %d, received %s / %s in %.1fs): %s",
                     iExitCode,
                     _format_byte_size(iFinalSize).c_str(),
                     _format_byte_size(iContentLength).c_str(),
                     dElapsed,
                     strErrorDetail.c_str());

               }
               else
               {

                  strError.formatf(
                     "curl download failed (exit code %d, received %s / %s in %.1fs).",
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
               "curl download completed: %s in %.1fs (%s)",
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

